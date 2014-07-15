#include "Models/ReactiveBehavior/NonLearningBoids2/visionTest2.h"
#include "GlutStuff.h"
///btBulletDynamicsCommon.h is the main Bullet include file, contains most common include files.
#include "btBulletDynamicsCommon.h"
#include "btBulletWorldImporter.h"

#include <stdio.h> //printf debugging
#include "GLDebugDrawer.h"
#include "LinearMath/btAabbUtil2.h"

#include "SimulationEngine/simulationEngine.h"
#include "SimulationEngine/simulationLocal.h"
#include "Communication/communicationManager.h"

#include "Tools/base64.h"
#include <iostream>

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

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

//----------------------------------------------------------------------------------------------------------------------------------------//
//public:

VisionTest::VisionTest()
{
    
}

VisionTest::~VisionTest()
{
	erase();
}

void VisionTest::rayTest(btVector3 &from, btVector3 &to, btCollisionWorld::ClosestRayResultCallback &crrc)
{
    m_dynamicsWorld->rayTest(from, to, crrc);
}

void VisionTest::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    std::map<boost::uuids::uuid, bool> updated;
    
    int added = 0;
    int removed = 0;
    int kept = 0;
    
    for (std::size_t i=1; i<img->size(); ++i) //skip the first, the ground!
    {
        const orpheus::metamodel::PerceptualObject &pobj = img->getObject(i);
        
        btTransform btt;
        btt.setIdentity();
        btt.setOrigin(pobj.pos);
        btt.setRotation(pobj.rot);
        
        //std::cerr << "from backup image, before bullet: " << pobj.pos.x() << " " << pobj.pos.y() << " " << pobj.pos.z() << std::endl;
        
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
            kept++;
        }
        else
        {
            body = createRigidBody(btt, pobj.sh, pobj.shSize, pobj.mass);
            _perceptionToBullet[pobj.id] = body;
            _bulletToPerception[body] = pobj.id;
            updated[pobj.id]=true;
            added++;
        }
        body->setLinearVelocity(pobj.lvel);
        body->setAngularVelocity(pobj.avel);
        body->activate(true);
        
        m_dynamicsWorld->addRigidBody(body);
        //std::cerr << "body vel: " << pobj.lvel.x() << " " << pobj.lvel.y() << " " << pobj.lvel.z() << std::endl;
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
                m_dynamicsWorld->removeCollisionObject( body );
                _perceptionToBullet.erase(itr++);
                _bulletToPerception.erase(body);
                repeatSearch = true;
                removed++;
                //std::cerr << "BulletSimulation::updateFromImage REMOVED OBJECT !" << std::endl;
            }
            else
            {
                ++itr;
            }
        }
    }
}

void VisionTest::initPhysics()
{
	initialize();
}

void VisionTest::initialize()
{
	//setTexturing(true);
	//setShadows(true);

	//setCameraDistance(btScalar(SCALING*50.));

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
	
	m_dynamicsWorld->setGravity(btVector3(0,-10,0));
}

void VisionTest::createScene()
{
	///create a few basic rigid bodies
	btBoxShape* groundShape = new btBoxShape(btVector3(btScalar(500.),btScalar(50.),btScalar(500.)));
	//groundShape->initializePolyhedralFeatures();
//	btCollisionShape* groundShape = new btStaticPlaneShape(btVector3(0,1,0),50);
	
	m_collisionShapes.push_back(groundShape);

	btTransform groundTransform;
	groundTransform.setIdentity();
	groundTransform.setOrigin(btVector3(0,-50,0));
	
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

		//add the body to the dynamics world
		m_dynamicsWorld->addRigidBody(body);
	}
}

btRigidBody* VisionTest::createRigidBody(btTransform transform, std::string shapeType, btVector3 shSize, float objMass)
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
    body->setActivationState(DISABLE_DEACTIVATION);
    
    //m_dynamicsWorld->addRigidBody(body);
    
    return body;
}

void VisionTest::reset()
{
	erase();
	initialize();
}

void VisionTest::erase()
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
}

}
}
}
