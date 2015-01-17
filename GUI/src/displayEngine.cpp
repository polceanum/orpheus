#include "displayEngine.h"
#include "GlutStuff.h"
///btBulletDynamicsCommon.h is the main Bullet include file, contains most common include files.
#include "btBulletDynamicsCommon.h"
#include "btBulletWorldImporter.h"

#include <stdio.h> //printf debugging
#include "GLDebugDrawer.h"
#include "LinearMath/btAabbUtil2.h"

#include <SimulationEngine/simulationEngine.h>
#include <SimulationEngine/simulationLocal.h>
#include <Communication/communicationManager.h>

#include "Tools/base64.h"
#include <iostream>

#define SCENE_SCALE 10.0f

namespace orpheus
{
namespace gui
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

static GLDebugDrawer gDebugDraw;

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

DisplayEngine::DisplayEngine()
{
    
}

DisplayEngine::~DisplayEngine()
{
	erase();
}

void DisplayEngine::save(std::string filename)
{
	btDefaultSerializer* serializer = new btDefaultSerializer();
	m_dynamicsWorld->serialize(serializer);

	FILE* file = fopen(filename.c_str(),"wb");
	fwrite(serializer->getBufferPointer(),serializer->getCurrentBufferSize(),1, file);
	fclose(file);
}

void DisplayEngine::load(std::string filename)
{
	//in your source code add
	btBulletWorldImporter* fileLoader = new btBulletWorldImporter(m_dynamicsWorld);

	//optionally enable the verbose mode to provide debugging information during file loading (a lot of data is generated, so this option is very slow)
	//fileLoader->setVerboseMode(true);

	fileLoader->loadFile(filename.c_str());
}

void DisplayEngine::step(float dt)
{
	step(dt, false);
}

void DisplayEngine::step(float /*dt*/, bool display)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    static boost::posix_time::ptime lastNow = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
	
	///step the simulation
	if (m_dynamicsWorld)
	{
        boost::posix_time::time_duration msdiff = now - lastNow;
        //std::cerr << "diff between real steps: " << msdiff.total_milliseconds()/1000.0f << std::endl;
        
        std::string msg = orpheus::communication::CommunicationManager::getInstance("me")->getServer()->getLastMessage();
        if (msg != "")
        {
            //std::cerr << "msg = [" << msg << "]" << std::endl;
            boost::shared_ptr<orpheus::metamodel::MentalImage> img = orpheus::metamodel::MentalImage::fromString(msg);
            
            updateFromImage(img);
        }
        
        //m_dynamicsWorld->stepSimulation((msdiff.total_milliseconds()/1000.0f), 100);
        
		//optional but useful: debug drawing
        if (display)
        {
            m_dynamicsWorld->debugDrawWorld();
        }

		//btVector3 aabbMin(1,1,1);
		//btVector3 aabbMax(2,2,2);

		//MyOverlapCallback aabbOverlap(aabbMin,aabbMax);
		//m_dynamicsWorld->getBroadphase()->aabbTest(aabbMin,aabbMax,aabbOverlap);
	}
    
    lastNow = now;
	
	if (display)
	{
		renderme();
		glFlush();
		swapBuffers();
	}
}

void DisplayEngine::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    std::map<boost::uuids::uuid, bool> updated;
    
    int added = 0;
    int removed = 0;
    int kept = 0;
    
    for (std::size_t i=1; i<img->size(); ++i) //skip the first, the ground!
    {
        const orpheus::metamodel::MentalEntity &pobj = img->getObject(i);
        btTransform btt;
        btt.setIdentity();
        //btt.setOrigin(btVector3(pobj.pos.x(), pobj.pos.y(), pobj.pos.z()));
        btt.setOrigin(btVector3(-pobj.pos.x()*SCENE_SCALE, pobj.pos.z()*SCENE_SCALE, pobj.pos.y()*SCENE_SCALE)); //HACK
        //btt.setRotation(pobj.rot);
        
        //btVector3 axis(-pobj.rot.getAxis().x(), pobj.rot.getAxis().z(), pobj.rot.getAxis().y());
        //float angle = pobj.rot.getAngle();
        btQuaternion eigenQuat(pobj.rot.x(), pobj.rot.y(), pobj.rot.z(), pobj.rot.w());
        btVector3 axis(eigenQuat.getAxis().x(), eigenQuat.getAxis().z(), eigenQuat.getAxis().y());
        float angle = -eigenQuat.getAngle();
        btQuaternion newQ;
        newQ.setRotation(axis, angle);
        btt.setRotation(newQ);
        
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
        //body->setLinearVelocity(btVector3(pobj.lvel.x(), pobj.lvel.y() pobj.lvel.z()));
        //body->setAngularVelocity(pobj.avel);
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

void DisplayEngine::clientMoveAndDisplay()
{
	step(0.0f, true);
}

void DisplayEngine::displayCallback(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	
	renderme();

	//optional but useful: debug drawing to detect problems
	if (m_dynamicsWorld)
		m_dynamicsWorld->debugDrawWorld();

	glFlush();
	swapBuffers();
}

void DisplayEngine::initPhysics()
{
	initialize();
}

void DisplayEngine::initialize()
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
	
	m_dynamicsWorld->setGravity(btVector3(0,-10,0));
}

void DisplayEngine::createScene()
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


	{
		//create a few dynamic rigidbodies
		// Re-using the same collision is better for memory usage and performance

		btBoxShape* colShape = new btBoxShape(btVector3(SCALING*1,SCALING*1,SCALING*1));
		//btCollisionShape* colShape = new btSphereShape(btScalar(1.));
		m_collisionShapes.push_back(colShape);

		/// Create Dynamic Objects
		btTransform startTransform;
		startTransform.setIdentity();

		btScalar	mass(1.f);

		//rigidbody is dynamic if and only if mass is non zero, otherwise static
		bool isDynamic = (mass != 0.f);

		btVector3 localInertia(0,0,0);
		if (isDynamic)
			colShape->calculateLocalInertia(mass,localInertia);

		float start_x = START_POS_X - ARRAY_SIZE_X/2;
		float start_y = START_POS_Y;
		float start_z = START_POS_Z - ARRAY_SIZE_Z/2;
        /*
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

			
					//using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
					btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
					btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
					btRigidBody* body = new btRigidBody(rbInfo);
                    
					m_dynamicsWorld->addRigidBody(body);
				}
			}
		}
        */
        
        /*
        startTransform.setOrigin(SCALING*btVector3(
                            btScalar(0.0f),
                            btScalar(1.5f),
                            btScalar(0.0f)));


        //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
        btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
        btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
        btRigidBody* body = new btRigidBody(rbInfo);
        
        m_dynamicsWorld->addRigidBody(body);
        */
	}
}

btRigidBody* DisplayEngine::createRigidBody(btTransform transform, std::string shapeType, Eigen::Vector3d shSize, float objMass)
{
    btCollisionShape* colShape;
    if (shapeType == "BOX")
    {
        //colShape = new btBoxShape(btVector3(shSize.getX(),shSize.getY(),shSize.getZ()));
        colShape = new btBoxShape(btVector3(shSize.x()*SCENE_SCALE/2,shSize.z()*SCENE_SCALE/2,shSize.y()*SCENE_SCALE/2)); //HACK
    }
    else if (shapeType == "SPHERE")
    {
        colShape = new btSphereShape(shSize.x()*SCENE_SCALE);
    }
    else if (shapeType == "CONE")
    {
        //colShape = new btConeShape(shSize.getX(), shSize.getY());
        colShape = new btConeShape(shSize.x()*SCENE_SCALE, shSize.z()*SCENE_SCALE); //hack
    }
    else if (shapeType == "CAPSULESHAPE")
    {
        //colShape = new btCapsuleShape(shSize.getX(), shSize.getY());
        colShape = new btCapsuleShape(shSize.x()*SCENE_SCALE, shSize.z()*SCENE_SCALE); //hack
    }
    else if (shapeType == "CAPSULEX")
    {
        //colShape = new btCapsuleShapeX(shSize.getX(), shSize.getY());
        colShape = new btCapsuleShapeX(shSize.x()*SCENE_SCALE, shSize.z()*SCENE_SCALE); //hack
    }
    else if (shapeType == "CAPSULEZ")
    {
        //colShape = new btCapsuleShapeZ(shSize.getX(), shSize.getY());
        colShape = new btCapsuleShapeZ(shSize.x()*SCENE_SCALE, shSize.z()*SCENE_SCALE); //hack
    }
    else if (shapeType == "CYLINDERY")
    {
        //colShape = new btCylinderShape(btVector3(shSize.getX(), shSize.getY(), shSize.getZ()));
        colShape = new btCylinderShape(btVector3(shSize.x()*SCENE_SCALE, shSize.z()*SCENE_SCALE, shSize.y()*SCENE_SCALE));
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

void DisplayEngine::reset()
{
	erase();
	initialize();
}

void DisplayEngine::erase()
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
/*
void DisplayEngine::buildPerception()
{
    std::cerr << "vvvvv" << std::endl;
    std::cerr << _outputString.str() << std::endl;
    _outputString.str(std::string());
    
    boost::shared_ptr<orpheus::metamodel::MentalImage> img = boost::shared_ptr<orpheus::metamodel::MentalImage>(new orpheus::metamodel::MentalImage());
    int i;
	if (m_dynamicsWorld)
	{
        std::cerr << "real nr of objects: " << m_dynamicsWorld->getNumCollisionObjects() << std::endl;
		for (i=0; i<m_dynamicsWorld->getNumCollisionObjects(); ++i)
		{
			btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
			//if (body && body->getMotionState())
			{
				btTransform loc;
                loc.setIdentity();
                body->getMotionState()->getWorldTransform(loc);
                orpheus::metamodel::MentalEntity pobj;
                pobj.pos = loc.getOrigin();
                pobj.rot = loc.getRotation();
                pobj.lvel = body->getLinearVelocity();
                pobj.avel = body->getAngularVelocity();
                img->addObject(pobj);
			}
		}
	}
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Perceiving: " << nowMillis << std::endl;
    img->setZeroTime(now);
    
    //TEST
    boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
    if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > 0)
    {
        //when making the difference, you could advance the simulation a little, to match the actual time to the current perception !!
        orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(0)->buildMentalImage()->printDiffTo(img);
        
        orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(0);
    }
    orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
    sim->setMaxRunTime(1.0f);
    sim->start();
    
    //std::cerr << "perception tick !" << std::endl;
}
*/

}
}
