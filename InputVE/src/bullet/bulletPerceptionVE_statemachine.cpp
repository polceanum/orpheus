#include "bullet/bulletPerceptionVE_statemachine.h"
#include "GlutStuff.h"
///btBulletDynamicsCommon.h is the main Bullet include file, contains most common include files.
#include "btBulletDynamicsCommon.h"
#include "btBulletWorldImporter.h"

#include <stdio.h> //printf debugging
#include "GLDebugDrawer.h"
#include "LinearMath/btAabbUtil2.h"

#include "Metamodel/perceptualImage.h"
#include "SimulationEngine/simulationEngine.h"
#include "SimulationEngine/simulationLocal.h"

#include "Models/Physics/bulletSimulation.h"
#include "Models/StateMachine/smController.h"

#include "ValueSpecifications/valueSpecification.h"

#include "Tools/base64.h"
#include <iostream>

namespace orpheus
{
namespace perception
{

namespace bullet_statemachine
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

BulletPerceptionVE::BulletPerceptionVE(float perceptionDelay)
{
	_simSpeedMultiplier = 1.0f;
	_maxSubSteps = 3;
    
    _perceptionDelay = perceptionDelay;
}

BulletPerceptionVE::~BulletPerceptionVE()
{
	erase();
}

void BulletPerceptionVE::setSimulationSpeed(float s)
{
	_simSpeedMultiplier = s;
	_maxSubSteps = (int)fmax(_simSpeedMultiplier, 3);
}

void BulletPerceptionVE::save(std::string filename)
{
	btDefaultSerializer* serializer = new btDefaultSerializer();
	m_dynamicsWorld->serialize(serializer);

	FILE* file = fopen(filename.c_str(),"wb");
	fwrite(serializer->getBufferPointer(),serializer->getCurrentBufferSize(),1, file);
	fclose(file);
}

std::string BulletPerceptionVE::toString()
{
	btDefaultSerializer* serializer = new btDefaultSerializer();
	m_dynamicsWorld->serialize(serializer);
	
	std::string outStr = std::string(reinterpret_cast<const char*>(serializer->getBufferPointer()), serializer->getCurrentBufferSize());
	return base64_encode(outStr);
}

void BulletPerceptionVE::load(std::string filename)
{
	//in your source code add
	btBulletWorldImporter* fileLoader = new btBulletWorldImporter(m_dynamicsWorld);

	//optionally enable the verbose mode to provide debugging information during file loading (a lot of data is generated, so this option is very slow)
	//fileLoader->setVerboseMode(true);

	fileLoader->loadFile(filename.c_str());
}

void BulletPerceptionVE::fromString(std::string inStr)
{
	//in your source code add
	btBulletWorldImporter* fileLoader = new btBulletWorldImporter(m_dynamicsWorld);

	//optionally enable the verbose mode to provide debugging information during file loading (a lot of data is generated, so this option is very slow)
	//fileLoader->setVerboseMode(true);
	
	std::string decoded = base64_decode(inStr);
	char *cstr = new char[decoded.size()];
	memcpy(cstr, decoded.c_str(), decoded.size());
	fileLoader->loadFileFromMemory(cstr, decoded.size());
	delete [] cstr;
}

void BulletPerceptionVE::step(float dt)
{
	step(dt, false);
}

void BulletPerceptionVE::step(float /*dt*/, bool display)
{
	if (display)
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
    
    static boost::posix_time::ptime lastNow = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
	
	///step the simulation
	if (m_dynamicsWorld)
	{
        boost::posix_time::time_duration msdiff = now - lastNow;
        //std::cerr << "diff between real steps: " << msdiff.total_milliseconds()/1000.0f << std::endl;
        
        //--------------------------------
        
        {
            btCollisionObject* objj = m_dynamicsWorld->getCollisionObjectArray()[m_dynamicsWorld->getNumCollisionObjects()-1];
            btRigidBody* bodyj = btRigidBody::upcast(objj);
            
            btTransform locj;
            locj.setIdentity();
            if (bodyj && bodyj->getMotionState())
            {
                bodyj->getMotionState()->getWorldTransform(locj);
            }
            else if (bodyj)
            {
                locj = objj->getWorldTransform();
            }
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            //std::cerr << "(before) BulletPerceptionVE::step: " << (nowMillis - (long long)(msdiff.total_milliseconds())) << " Pos: " << locj.getOrigin().x() << " " << locj.getOrigin().y() << " " << locj.getOrigin().z() << std::endl;
            //_outputString << locj.getOrigin().x() << " " << locj.getOrigin().y() << " " << locj.getOrigin().z() << std::endl;
        }
        
        //--------------------------------
        
        m_dynamicsWorld->stepSimulation((msdiff.total_milliseconds()/1000.0f), 100);
        
        //--------------------------------
        
        {
            btCollisionObject* objj = m_dynamicsWorld->getCollisionObjectArray()[m_dynamicsWorld->getNumCollisionObjects()-1];
            btRigidBody* bodyj = btRigidBody::upcast(objj);
            
            btTransform locj;
            locj.setIdentity();
            if (bodyj && bodyj->getMotionState())
            {
                bodyj->getMotionState()->getWorldTransform(locj);
            }
            else if (bodyj)
            {
                locj = objj->getWorldTransform();
            }
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            //std::cerr << "(after) BulletPerceptionVE::step: " << nowMillis << " Pos: " << locj.getOrigin().x() << " " << locj.getOrigin().y() << " " << locj.getOrigin().z() << std::endl;
            //_outputString << locj.getOrigin().x() << " " << locj.getOrigin().y() << " " << locj.getOrigin().z() << std::endl;
        }
        
        //--------------------------------
        
        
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
        
        //SM test
        
        btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[m_dynamicsWorld->getNumCollisionObjects()-1];
        btRigidBody* body = btRigidBody::upcast(obj);
        btTransform loc;
        body->getMotionState()->getWorldTransform(loc); //loc = obj->getWorldTransform();
        btVector3 vel = body->getLinearVelocity();
        _px = loc.getOrigin().x();
        _py = loc.getOrigin().y();
        _pz = loc.getOrigin().z();
        _vx = vel.x();
        _vy = vel.y();
        _vz = vel.z();
        
        _SMstep((msdiff.total_milliseconds()/1000.0f));
        btVector3 newVel(_vx, _vy, _vz);
        loc.getOrigin().setX(_px);
        loc.getOrigin().setY(_py);
        loc.getOrigin().setZ(_pz);
        
        //if (body->getMotionState())
        {
            //body->getMotionState()->setWorldTransform(loc);
        }
        //else
        {
            //body->setWorldTransform(loc);
        }
        
        body->setLinearVelocity(newVel);
        //body->clearForces();
        //std::cerr << "real_xyz: " << _vx << " " << _vy << " " << _vz << std::endl;
        
        
        
        static float delay = 0.0f;
        delay += msdiff.total_milliseconds()/1000.0f;
        if (delay > _perceptionDelay)
        {
            std::cerr << delay << std::endl;
            buildPerception();
            delay-=_perceptionDelay;
        }
	}
    
    lastNow = now;
	
	if (display)
	{
		renderme();
		glFlush();
		swapBuffers();
	}
}

void BulletPerceptionVE::_SMstep(float dt)
{
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    long long t1 = (long long)((double)nowMillis/1000.0);
    long long t2 = (long long)((double)_lastPassedTime/1000.0);
    
    //std::cerr << "BulletPerceptionVE::step: " << (nowMillis - (long long)(dt*1000)) << " Pos: " << _px << " " << _py << " " << _pz << std::endl;
    
    /*
    if (t1 > t2)
    {
        std::cerr << "BulletPerceptionVE::step: before" << " Pos: " << _px << " " << _py << " " << _pz << std::endl;
        
        _currentState = t1%4;
        if (_currentState == 0)
        {
            //_vy += 3.0f;
            _px -= 10.0f;
            std::cerr << "real state 1" << std::endl;
        }
        else if (_currentState == 1)
        {
            //_vx += 3.0f;
            _pz -= 10.0f;
            std::cerr << "real state 2" << std::endl;
        }
        else if (_currentState == 2)
        {
            _px += 10.0f;
            std::cerr << "real state 3" << std::endl;
        }
        else
        {
            _pz += 10.0f;
            std::cerr << "real state 4" << std::endl;
        }
        
        std::cerr << "BulletPerceptionVE::step: after" << " Pos: " << _px << " " << _py << " " << _pz << std::endl;
    }
    */
    
    if (t1 > t2)
    {
        _currentState = t1%4;
        if (_currentState == 0)
        {
            //_vy += 3.0f;
            _vx -= 10.0f;
            //std::cerr << "real state 1" << std::endl;
        }
        else if (_currentState == 1)
        {
            //_vx += 3.0f;
            _vz -= 10.0f;
            //std::cerr << "real state 2" << std::endl;
        }
        else if (_currentState == 2)
        {
            _vx += 10.0f;
            //std::cerr << "real state 3" << std::endl;
        }
        else
        {
            _vz += 10.0f;
            //std::cerr << "real state 4" << std::endl;
        }
    }
    
    /*
    if (_moves >= 1)
    {
        _moves = 0;
        _currentState++;
        _currentState %= 4;
    }
    */
    
    _lastPassedTime = nowMillis;
}

void BulletPerceptionVE::clientMoveAndDisplay()
{
	step(0.0f, true);
}

void BulletPerceptionVE::displayCallback(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	
	renderme();

	//optional but useful: debug drawing to detect problems
	if (m_dynamicsWorld)
		m_dynamicsWorld->debugDrawWorld();

	glFlush();
	swapBuffers();
}

void BulletPerceptionVE::initPhysics()
{
	initialize();
}

void BulletPerceptionVE::initialize()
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

void BulletPerceptionVE::createScene()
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
        
        {
            startTransform.setOrigin(SCALING*btVector3(
                                btScalar(5.0f),
                                btScalar(5.5f),
                                btScalar(5.0f)));
    
    
            //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
            btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
            btRigidBody* body = new btRigidBody(rbInfo);
            
            m_dynamicsWorld->addRigidBody(body);
        }
        
        {
            startTransform.setOrigin(SCALING*btVector3(
                                btScalar(0.0f),
                                btScalar(1.5f),
                                btScalar(0.0f)));
    
    
            //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
            btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
            btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
            btRigidBody* body = new btRigidBody(rbInfo);
            
            m_dynamicsWorld->addRigidBody(body);
        }
	}
}

void BulletPerceptionVE::reset()
{
	erase();
	initialize();
}

void BulletPerceptionVE::erase()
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

void BulletPerceptionVE::buildPerception()
{
    std::cerr << "vvvvv" << std::endl;
    std::cerr << _outputString.str() << std::endl;
    _outputString.str(std::string());
    
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> img = boost::shared_ptr<orpheus::metamodel::PerceptualImage>(new orpheus::metamodel::PerceptualImage());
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
                orpheus::metamodel::PerceptualObject pobj;
                pobj.pos = loc.getOrigin();
                pobj.rot = loc.getRotation();
                pobj.lvel = body->getLinearVelocity();
                pobj.avel = body->getAngularVelocity();
                img->addObject(pobj);
			}
            /*
            else if (body)
            {
                btTransform loc;
                loc.setIdentity();
                loc = obj->getWorldTransform();
                orpheus::metamodel::PerceptualObject pobj;
                pobj.pos = loc.getOrigin();
                pobj.rot = loc.getRotation();
                pobj.lvel = body->getLinearVelocity();
                pobj.avel = body->getAngularVelocity();
                img->addObject(pobj);
            }
            */
		}
	}
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Perceiving: " << nowMillis << std::endl;
    img->setZeroTime(now);
    
    //TEST
    /*
    boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
    if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > 0)
    {
        sim->transferSubscriptionsFrom(orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(0));
        
        //when making the difference, you could advance the simulation a little, to match the actual time to the current perception !!
        //orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(0)->buildPerceptualImage()->printDiffTo(img);
        
        orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(0);
    }
    orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
    sim->setMaxRunTime(1.0f);
    sim->start();
    */
    
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> > sims;
    for (int i=0; i<3; ++i)
    {
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        
        //create physics model
        boost::shared_ptr<orpheus::models::BulletSimulation> physics = boost::shared_ptr<orpheus::models::BulletSimulation>(new orpheus::models::BulletSimulation());
        physics->accessPermissions().grantAll(img);
        physics->accessParameters().content()["gravity"] = orpheus::value_specifications::ValueSpecification::Float(-10+((float)rand()/RAND_MAX)*20);
        physics->applyParameters();
        sim->addModel(physics);
        
        //create state machine model
        boost::shared_ptr<orpheus::models::SMController> stateMachine = boost::shared_ptr<orpheus::models::SMController>(new orpheus::models::SMController());
        stateMachine->accessPermissions().grantPermission(img->getObject(img->size()-1).id);
        sim->addModel(stateMachine);
        
        if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > i)
        {
            sim->transferSubscriptionsFrom(orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(i));
        }
        
        sims.push_back(sim);
    }
    
    for (int i=0; i<3; ++i)
    {
        if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > 0)
        {
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(0);
        }
    }
    
    for (int i=0; i<3; ++i)
    {
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sims[i]);
        sims[i]->setMaxRunTime(10.0f);
        sims[i]->start();
    }
    
    //std::cerr << "perception tick !" << std::endl;
}

}

}
}
