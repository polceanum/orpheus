///create 125 (5x5x5) dynamic object
#define ARRAY_SIZE_X 5
#define ARRAY_SIZE_Y 5
#define ARRAY_SIZE_Z 5

//maximum number of objects (and allow user to shoot additional boxes)
#define MAX_PROXIES (ARRAY_SIZE_X*ARRAY_SIZE_Y*ARRAY_SIZE_Z + 1024)

///scaling of the objects (0.1 = 20 centimeter boxes )
#define SCALING 1.
#define START_POS_X -5
#define START_POS_Y -5
#define START_POS_Z -3

#include "Models/Physics/bulletSimulation.h"
#include "GlutStuff.h"
///btBulletDynamicsCommon.h is the main Bullet include file, contains most common include files.
#include "btBulletDynamicsCommon.h"
//#include "Serialization/smartWorldImporter.h"

#include "ValueSpecifications/valueSpecification.h"
#include "Metamodel/mentalImage.h"

#include <stdio.h> //printf debugging
#include "GLDebugDrawer.h"
#include "LinearMath/btAabbUtil2.h"

#include "Tools/base64.h"
#include <iostream>

#include <boost/date_time/posix_time/posix_time.hpp>

#include <boost/uuid/uuid_io.hpp>

#include <boost/thread/thread.hpp>

namespace orpheus
{
namespace models
{

//static GLDebugDrawer gDebugDraw;

///The MyOverlapCallback is used to show how to collect object that overlap with a given bounding box defined by aabbMin and aabbMax. 
///See m_dynamicsWorld->getBroadphase()->aabbTest.
struct MyOverlapCallback: public btBroadphaseAabbCallback
{
	btVector3 m_queryAabbMin;
	btVector3 m_queryAabbMax;
	
	int m_numOverlap;
	MyOverlapCallback(const btVector3& aabbMin, const btVector3& aabbMax ) : m_queryAabbMin(aabbMin),m_queryAabbMax(aabbMax),m_numOverlap(0)	{}
	virtual bool	process(const btBroadphaseProxy* proxy)
	{
		btVector3 proxyAabbMin,proxyAabbMax;
		btCollisionObject* colObj0 = (btCollisionObject*)proxy->m_clientObject;
		colObj0->getCollisionShape()->getAabb(colObj0->getWorldTransform(),proxyAabbMin,proxyAabbMax);
		if (TestAabbAgainstAabb2(proxyAabbMin,proxyAabbMax,m_queryAabbMin,m_queryAabbMax))
		{
			m_numOverlap++;
		}
		return true;
	}
};

//----------------------------------------------------------------------------------------------------------------------------------------//
//public:

BulletSimulation::BulletSimulation()
{
	_simSpeedMultiplier = 1.0f;
	_maxSubSteps = 3;
    
    //create parameters
    orpheus::value_specifications::ValueBag &params = accessParameters();
    params.content()["gravityX"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["gravityY"] = orpheus::value_specifications::ValueSpecification::Float(-10.0f);
    params.content()["gravityZ"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["linearDamping"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["angularDamping"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
}

BulletSimulation::~BulletSimulation()
{
	erase();
}

void BulletSimulation::initialize()
{
	setTexturing(true);
	setShadows(true);

	setCameraDistance(btScalar(SCALING*50.));

	///collision configuration contains default setup for memory, collision setup
	m_collisionConfiguration = new btDefaultCollisionConfiguration();
	//m_collisionConfiguration->setConvexConvexMultipointIterations();

	///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
	m_dispatcher = new	btCollisionDispatcher(m_collisionConfiguration);

	m_broadphase = new btDbvtBroadphase();

	///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
	btSequentialImpulseConstraintSolver* sol = new btSequentialImpulseConstraintSolver;
	m_solver = sol;

	m_dynamicsWorld = new btDiscreteDynamicsWorld(m_dispatcher,m_broadphase,m_solver,m_collisionConfiguration);
	//m_dynamicsWorld->setDebugDrawer(&gDebugDraw);
    
    /*
    btContactSolverInfo& info = m_dynamicsWorld->getSolverInfo();
    info.m_splitImpulse = 1; //enable split impulse feature
    //optionally set the m_splitImpulsePenetrationThreshold (only used when m_splitImpulse  is enabled)
    //only enable split impulse position correction when the penetration is deeper than this m_splitImpulsePenetrationThreshold, otherwise use the regular velocity/position constraint coupling (Baumgarte).
    info.m_splitImpulsePenetrationThreshold = -0.02;
	*/
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    
    m_dynamicsWorld->setGravity(btVector3(params.content()["gravityX"]->asFloat(),params.content()["gravityY"]->asFloat(),params.content()["gravityZ"]->asFloat()));
    
    createGround();
}

void BulletSimulation::applyParameters()
{
    if (m_dynamicsWorld)
    {
        orpheus::value_specifications::ValueBag &params = accessParameters();
        m_dynamicsWorld->setGravity(btVector3(params.content()["gravityX"]->asFloat(),params.content()["gravityY"]->asFloat(),params.content()["gravityZ"]->asFloat()));
    }
}

boost::shared_ptr<Model> BulletSimulation::copy() const
{
    boost::shared_ptr<Model> copy = boost::shared_ptr<Model>(new BulletSimulation());
    copy->accessParameters() = getParameters().copy();
    return copy;
}

void BulletSimulation::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    std::map<boost::uuids::uuid, bool> updated;
    
    for (std::size_t i=1; i<img->size(); ++i) //skip the first, the ground!
    {
        const orpheus::metamodel::MentalEntity &pobj = img->getObject(i);
        btTransform btt;
        btt.setIdentity();
        btt.setOrigin(pobj.pos);
        btt.setRotation(pobj.rot);
        
        btRigidBody* body;
        
        std::map<boost::uuids::uuid, btRigidBody*>::iterator found;
        found = _perceptionToBullet.find(pobj.id);
        if (found != _perceptionToBullet.end())
        {
            body = found->second;
            
            m_dynamicsWorld->removeRigidBody(body);
            if (body->getMotionState())
			{
                body->getMotionState()->setWorldTransform(btt);
			}
            body->setWorldTransform(btt);
            
            updated[pobj.id]=true;
            
            //std::cerr << "updated old body " << pobj.id << std::endl;
        }
        else
        {
            btDefaultMotionState* ms = new btDefaultMotionState(btt);
            body = createRigidBody(btt, pobj.sh, pobj.shSize, pobj.mass);
            body->setMotionState(ms);
            _perceptionToBullet[pobj.id] = body;
            _bulletToPerception[body] = pobj.id;
            updated[pobj.id]=true;
            //std::cerr << "created new body " << pobj.id << std::endl;
        }
        body->setLinearVelocity(pobj.lvel);
        body->setAngularVelocity(pobj.avel);
        
        orpheus::value_specifications::ValueBag &params = accessParameters();
        body->setDamping(params.content()["linearDamping"]->asFloat(), params.content()["angularDamping"]->asFloat());
        
        body->activate(true);
        
        m_dynamicsWorld->addRigidBody(body);
    }
    
    //remove objects which are not contained anymore by the image
    bool repeatSearch = true;
    while (repeatSearch)
    {
        repeatSearch = false;
        std::map<boost::uuids::uuid, btRigidBody*>::iterator itr;
        for(itr = _perceptionToBullet.begin(); itr != _perceptionToBullet.end(); /*avoiding trouble while deleting from map*/)
        {
            //cout << "Key: " << (*itr).first << " Value: " << (*itr).second;
            std::map<boost::uuids::uuid, bool>::iterator foundUpdated;
            foundUpdated = updated.find(itr->first);
            if ((foundUpdated == updated.end()) || (foundUpdated->second == false))
            {
                //delete obj
                btRigidBody* body = itr->second;
                if (body && body->getMotionState())
                {
                    delete body->getMotionState();
                }
                m_dynamicsWorld->removeRigidBody(body );
                _perceptionToBullet.erase(itr++);
                _bulletToPerception.erase(body);
                repeatSearch = true;
                //std::cerr << "BulletSimulation::updateFromImage REMOVED OBJECT !" << std::endl;
            }
            else
            {
                ++itr;
            }
        }
    }
    
}

void BulletSimulation::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output)
{
    if (m_dynamicsWorld)
	{
		for (int i=1; i<m_dynamicsWorld->getNumCollisionObjects(); ++i)
		{
			btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
            
            boost::uuids::uuid objId = _bulletToPerception[body]; //_bulletToPerception.at(body); ---- warning ! phantom object because of the ground issue in bullet !
            
            if (!accessPermissions().hasPermission(objId)) continue;
            
            btTransform loc;
            loc.setIdentity();
            
			if (body && body->getMotionState())
			{
                body->getMotionState()->getWorldTransform(loc);
			}
            else if (body)
            {
                loc = obj->getWorldTransform();
            }
            
            if (output->contains(objId))
            {
                const orpheus::metamodel::MentalEntity &pin = input->getObject(objId);
                orpheus::metamodel::MentalEntity &pout = output->accessObject(objId);
                pout.pos += (loc.getOrigin()-pin.pos);
                
                btQuaternion quat = loc.getRotation().normalized();
                quat *= (pin.rot).inverse();
                quat.normalize();
                quat *= (pout.rot);
                quat.normalize();
                pout.rot = quat;
                
                pout.lvel += (body->getLinearVelocity()-pin.lvel);
                pout.avel += (body->getAngularVelocity()-pin.avel);
                //std::cerr << "BulletSimulation::applyStepToImage object exists, updating" << std::endl;
                
                //std::cerr << "before: " << pin.pos.x() << " " << pin.pos.y() << " " << pin.pos.z() << std::endl;
                //std::cerr << "after: " << pout.pos.x() << " " << pout.pos.y() << " " << pout.pos.z() << std::endl;
                
                //std::cerr << "after bullet: " << pout.pos.x() << " " << pout.pos.y() << " " << pout.pos.z() << std::endl;
                //std::cerr << "after bullet: " << pout.lvel.x() << " " << pout.lvel.y() << " " << pout.lvel.z() << std::endl;
            }
            else
            {
                orpheus::metamodel::MentalEntity pout;
                pout.id = objId;
                pout.pos = loc.getOrigin();
                pout.rot = loc.getRotation();
                pout.lvel = body->getLinearVelocity();
                pout.avel = body->getAngularVelocity();
                output->addObject(pout);
                //std::cerr << "BulletSimulation::applyStepToImage object doesn't exist, creating" << std::endl;
            }
            
            /*
            orpheus::metamodel::MentalEntity pobj;
            pobj.pos = loc.getOrigin();
            pobj.rot = loc.getRotation();
            pobj.lvel = body->getLinearVelocity();
            pobj.avel = body->getAngularVelocity();
            output->addObject(pobj);
            */
		}
	}
}

void BulletSimulation::step(float dt)
{
	step(dt, false);
}

void BulletSimulation::step(float dt, bool display)
{
	if (display)
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
    
	///step the simulation
	if (m_dynamicsWorld)
	{
		m_dynamicsWorld->stepSimulation(dt, 200);
        
		//optional but useful: debug drawing
        if (display)
        {
            m_dynamicsWorld->debugDrawWorld();
        }

		btVector3 aabbMin(1,1,1);
		btVector3 aabbMax(2,2,2);

		MyOverlapCallback aabbOverlap(aabbMin,aabbMax);
		m_dynamicsWorld->getBroadphase()->aabbTest(aabbMin,aabbMax,aabbOverlap);
		
		//if (aabbOverlap.m_numOverlap)
		//	printf("#aabb overlap = %d\n", aabbOverlap.m_numOverlap);
	}
	
	if (display)
	{
		renderme();
		glFlush();
		swapBuffers();
	}
}

void BulletSimulation::clientMoveAndDisplay()
{
	step(0.01f, true);
}

void BulletSimulation::displayCallback(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	
	renderme();

	//optional but useful: debug drawing to detect problems
	if (m_dynamicsWorld)
		m_dynamicsWorld->debugDrawWorld();

	glFlush();
	swapBuffers();
}

void BulletSimulation::initPhysics()
{
	initialize();
}

void BulletSimulation::createScene()
{
    createGround();
    

	{
		//create a few dynamic rigidbodies
		// Re-using the same collision is better for memory usage and performance

		/// Create Dynamic Objects
		btTransform startTransform;
		startTransform.setIdentity();

		float start_x = START_POS_X - ARRAY_SIZE_X/2;
		float start_y = START_POS_Y;
		float start_z = START_POS_Z - ARRAY_SIZE_Z/2;

		for (int k=0;k<ARRAY_SIZE_Y;k++)
		{
			for (int i=0;i<ARRAY_SIZE_X;i++)
			{
				for(int j = 0;j<ARRAY_SIZE_Z;j++)
				{
					startTransform.setOrigin(SCALING*btVector3(
										btScalar(2.0*i + start_x),
										btScalar(20+2.0*k + start_y),
										btScalar(2.0*j + start_z)));

			
                    btRigidBody* body = createRigidBody(startTransform, "BOX", btVector3(1.0f, 1.0f, 1.0f), 1.0f);
                    m_dynamicsWorld->addRigidBody(body);
				}
			}
		}
	}
}

void BulletSimulation::createGround()
{
    ///create a few basic rigid bodies
	//btBoxShape* groundShape = new btBoxShape(btVector3(btScalar(500.),btScalar(50.),btScalar(500.)));
    btBoxShape* groundShape = new btBoxShape(btVector3(btScalar(500.),btScalar(500.),btScalar(50.)));
	//groundShape->initializePolyhedralFeatures();
//	btCollisionShape* groundShape = new btStaticPlaneShape(btVector3(0,1,0),50);
	
	m_collisionShapes.push_back(groundShape);

	btTransform groundTransform;
	groundTransform.setIdentity();
	//groundTransform.setOrigin(btVector3(0,-50,0));
    groundTransform.setOrigin(btVector3(0,0,-50));
	
	//We can also use DemoApplication::localCreateRigidBody, but for clarity it is provided here:
	{
		btScalar mass(0.);

		//rigidbody is dynamic if and only if mass is non zero, otherwise static
		bool isDynamic = (mass != 0.f);

		btVector3 localInertia(0,0,0);
		if (isDynamic)
			groundShape->calculateLocalInertia(mass,localInertia);

		//using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
		btDefaultMotionState* myMotionState = new btDefaultMotionState(groundTransform);
		btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,groundShape,localInertia);
		btRigidBody* body = new btRigidBody(rbInfo);
        
        body->setActivationState(DISABLE_DEACTIVATION);

		//add the body to the dynamics world
        m_dynamicsWorld->addRigidBody(body);
	}
}

btRigidBody* BulletSimulation::createRigidBody(btTransform transform, std::string shapeType, btVector3 shSize, float objMass)
{
    btCollisionShape* colShape;
    if (shapeType == "BOX")
    {
        colShape = new btBoxShape(btVector3(shSize.getX(),shSize.getY(),shSize.getZ()));
    }
    else if (shapeType == "SPHERE")
    {
        colShape = new btSphereShape(shSize.getX());
    }
    else if (shapeType == "CONE")
    {
        colShape = new btConeShape(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULESHAPE")
    {
        colShape = new btCapsuleShape(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULEX")
    {
        colShape = new btCapsuleShapeX(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULEZ")
    {
        colShape = new btCapsuleShapeZ(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CYLINDERY")
    {
        colShape = new btCylinderShape(btVector3(shSize.getX(), shSize.getY(), shSize.getZ()));
    }
    else
    {
        std::cerr << "Unknown shape tag [" << shapeType << "]. Creating Box instead." << std::endl;
        colShape = new btBoxShape(btVector3(SCALING*1,SCALING*1,SCALING*1));
    }
    
    m_collisionShapes.push_back(colShape);
    
    btScalar	mass(objMass);
    //rigidbody is dynamic if and only if mass is non zero, otherwise static
    bool isDynamic = (mass != 0.f);
    
    btVector3 localInertia(0,0,0);
    if (isDynamic)
        colShape->calculateLocalInertia(mass,localInertia);
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(transform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    btRigidBody* body = new btRigidBody(rbInfo);
    
    //std::cerr << "Obj velocity: " << body->getLinearVelocity().x() << " " << body->getLinearVelocity().y() << " " << body->getLinearVelocity().z() << std::endl;

    //body->setCollisionFlags( body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
    body->setActivationState(DISABLE_DEACTIVATION);
    
    //body->setFriction(0.0f);
    
    return body;
}

void BulletSimulation::erase()
{
	//cleanup in the reverse order of creation/initialization

	//remove the rigidbodies from the dynamics world and delete them
	int i;
	if (m_dynamicsWorld)
	{
		for (i=m_dynamicsWorld->getNumCollisionObjects()-1; i>=0 ;i--)
		{
			btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
			if (body && body->getMotionState())
			{
				delete body->getMotionState();
			}
			m_dynamicsWorld->removeCollisionObject( obj );
			delete obj;
		}
	}

	//delete collision shapes
	for (int j=0;j<m_collisionShapes.size();j++)
	{
		btCollisionShape* shape = m_collisionShapes[j];
		delete shape;
	}
	m_collisionShapes.clear();

	if (m_dynamicsWorld) delete m_dynamicsWorld;
	
	if (m_solver) delete m_solver;
	
	if (m_broadphase) delete m_broadphase;
	
	if (m_dispatcher) delete m_dispatcher;

	if (m_collisionConfiguration) delete m_collisionConfiguration;
	
	m_dynamicsWorld = NULL;
	m_solver = NULL;
	m_broadphase = NULL;
	m_dispatcher = NULL;
	m_collisionConfiguration = NULL;
    
    _perceptionToBullet.clear();
    _bulletToPerception.clear();
}

}
}
