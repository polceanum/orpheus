#include "bullet/Orphy2/bulletPerceptionVE_orphy2.h"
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
#include "SimulationEngine/simulationRemote.h"

#include "Models/Physics/bulletSimulation.h"
#include "Models/ReactiveBehavior/NonLearningBoids/bird.h"
#include "Models/ReactiveBehavior/NonLearningBoids/orphyCat.h"
#include "Models/ReactiveBehavior/NonLearningBoids/food.h"

#include "ModelAssignment/modelAssignment.h"

#include "ValueSpecifications/valueBag.h"
#include "ValueSpecifications/intSpecification.h"

#include "Tools/base64.h"
#include <iostream>
#include <time.h>

namespace orpheus
{
namespace perception
{

namespace bullet_orphy2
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
    _unifiedStepSize = 0.10f;
    
    _lastPerception = boost::posix_time::microsec_clock::local_time();
    _perceptionDelay = perceptionDelay;
    
    srand (time(NULL));
}

BulletPerceptionVE::~BulletPerceptionVE()
{
	erase();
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
    static boost::posix_time::ptime lastNow = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    
	if (display)
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
    
    //testing debug draw !!
    gDebugDraw.drawLine(btVector3(0.0f, 0.0f, 0.0f),btVector3(0.0f, 10.0f, 0.0f),btVector3(1.0f, 0.0f, 0.0f));
	
	///step the simulation
	if (m_dynamicsWorld)
	{
        boost::posix_time::time_duration msdiff = now - lastNow;
        float dt = msdiff.total_milliseconds()/1000.0f;
        
        //std::cerr << "dt = " << dt << std::endl;
        
        takeDecision();
        
        //step agents
        _orphy->step(dt);
        
        for (int i=0; i<_birds.size(); ++i)
        {
            _birds[i]->step(dt);
        }
        
        m_dynamicsWorld->stepSimulation(dt, 200);
        
        //write to file for plotting !
        static btVector3 lastOrphyPos = btVector3(0.0f, 0.0f, 0.0f);
        btVector3 orphyPos = _orphy->getOrigin();
        orphyPos.setY(0.0f);
        if ((orphyPos-lastOrphyPos).length() > 0.2f)
        {
            FILE* dataFile = fopen("../TrajectoryPlotter/data.txt", "a+");
            fprintf(dataFile, "%f %f %f\n", orphyPos.x(), orphyPos.y(), orphyPos.z());
            fclose(dataFile);
            lastOrphyPos = orphyPos;
        }
        
        //optional but useful: debug drawing
        if (display)
        {
            m_dynamicsWorld->debugDrawWorld();
        }

		btVector3 aabbMin(1,1,1);
		btVector3 aabbMax(2,2,2);

		MyOverlapCallback aabbOverlap(aabbMin,aabbMax);
		m_dynamicsWorld->getBroadphase()->aabbTest(aabbMin,aabbMax,aabbOverlap);
		
        
        boost::posix_time::ptime now2 = boost::posix_time::microsec_clock::local_time();
        boost::posix_time::time_duration msdiff2 = now2 - _lastPerception;
        float delay = msdiff2.total_milliseconds()/1000.0f;
        if (delay >= _perceptionDelay)
        {
            //std::cerr << delay << std::endl;
            buildPerception();
            _lastPerception = boost::posix_time::microsec_clock::local_time();
        }
	}
	
	if (display)
	{
		renderme();
		glFlush();
		swapBuffers();
	}
    
    //lastNow = now;
    lastNow = boost::posix_time::microsec_clock::local_time();
    
    boost::this_thread::sleep(boost::posix_time::milliseconds((_unifiedStepSize)*1000));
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
        
        body->setFriction(0.0f);
        
		//add the body to the dynamics world
		m_dynamicsWorld->addRigidBody(body);
	}
    
    int nrOfBirds = 10;
    int nrOfFood = 0;
    int nrOfObstacles = 4;
    
    //populate Orphy environment
    _orphy = boost::shared_ptr<orphy_agents::OrphyCat>(new orphy_agents::OrphyCat(m_dynamicsWorld));
    _orphy->setDebugDrawer(&gDebugDraw);
    
    for (int i=0; i<nrOfBirds; ++i)
    {
        boost::shared_ptr<orphy_agents::Bird> bird = boost::shared_ptr<orphy_agents::Bird>(new orphy_agents::Bird(m_dynamicsWorld));
        bird->setDebugDrawer(&gDebugDraw);
        bird->addRunAway(_orphy);
        _orphy->addBird(bird);
        _birds.push_back(bird);
    }
    
    /*
    for (int i=0; i<_birds.size(); ++i)
    {
        for (int j=0; j<_birds.size(); ++j)
        {
            if (i==j) continue;
            
            _birds[i]->addAvoidBird(_birds[j]);
        }
    }
    */
    
    for (int i=0; i<nrOfFood; ++i)
    {
        boost::shared_ptr<orphy_agents::Food> food = boost::shared_ptr<orphy_agents::Food>(new orphy_agents::Food(m_dynamicsWorld));
        _food.push_back(food);
        for (int j=0; j<_birds.size(); ++j)
        {
            _birds[j]->addFoodLocation(food);
        }
    }
    
    //write to file for plotting !
    FILE* dataFile = fopen("../TrajectoryPlotter/data.txt", "w+");
    fclose(dataFile);
    FILE* yummyFile = fopen("../TrajectoryPlotter/yummy.txt", "w+");
    fclose(yummyFile);
    FILE* obstacleFile = fopen("../TrajectoryPlotter/obstacles.txt", "w+");
    
    for (int i=0; i<nrOfObstacles; ++i)
    {
        //btCylinderShape* obsShape = new btCylinderShape(btVector3(5.0f,10.0f,5.0f));
        btBoxShape* obsShape = new btBoxShape(btVector3(5.0f,10.0f,5.0f));
    
        /// Create Dynamic Objects
        btTransform startTransform;
        startTransform.setIdentity();
    
        btScalar mass(0.f);
    
        //rigidbody is dynamic if and only if mass is non zero, otherwise static
        bool isDynamic = (mass != 0.f);
    
        btVector3 localInertia(0,0,0);
        if (isDynamic)
            obsShape->calculateLocalInertia(mass,localInertia);
        
        //startTransform.setOrigin(btVector3(btScalar(0.0f), btScalar(10.0f), btScalar(0.0f)));
        btVector3 location = btVector3(btScalar((((float)rand())/RAND_MAX)*100.0f-50.0f), btScalar(10.0f), (((float)rand())/RAND_MAX)*100.0f-50.0f);
        
        //make same obstacles
        switch (i)
        {
            case 0: location = btVector3(-30.0f, 10.000000f, -30.0f); break;
            case 1: location = btVector3(-30.0f, 10.000000f, 30.0f); break;
            case 2: location = btVector3(30.0f, 10.000000f, 30.f); break;
            case 3: location = btVector3(30.0f, 10.000000f, -30.0f); break;
        }
        startTransform.setOrigin(location);
        
        //write to file for plotting!
        fprintf(obstacleFile, "%f %f %f\n", location.x(), location.y(), location.z());
        
        for (int j=0; j<_birds.size(); ++j)
        {
            _birds[j]->addAvoid(location);
        }
        
        //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
        btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
        btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,obsShape,localInertia);
        btRigidBody *body = new btRigidBody(rbInfo);
        
        body->setFriction(0.0f);
        
        m_dynamicsWorld->addRigidBody(body);
    }
    
    fclose(obstacleFile);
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

void BulletPerceptionVE::takeDecision()
{
    if (_orphy->hasCommands())
    {
        return;
    }
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > decisionSims;
    for (int i=0; i<_remoteDecisionSims64.size(); ++i) decisionSims.push_back(_remoteDecisionSims64[i]);
    for (int i=0; i<_remoteDecisionSims65.size(); ++i) decisionSims.push_back(_remoteDecisionSims65[i]);
    for (int i=0; i<_decisionSims.size(); ++i) decisionSims.push_back(_decisionSims[i]);
    
    for (int i=0; i<decisionSims.size(); ++i)
    {
        if ((!decisionSims[i]->isRunning()) && (decisionSims[i]->accessGoal()->isSatisfied()))
        {
            boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            
            std::vector<orpheus::value_specifications::ValueBag> history = decisionSims[i]->getSimulationControllerHistory();
            
            if (history.size() == 0 || history[0].content()["realtimestamp"]->asLongLong() < nowMillis)
            {
                //std::cerr << "!! " << boost::any_cast<long long>(history[0].content()["realtimestamp"]) << " vs " << nowMillis << std::endl;
                continue;
            }
            
            std::cerr << "I think I can eat a bird !" << std::endl;
            
            //perform actions !!
            
            std::vector<orpheus::perception::bullet_orphy2::orphy_agents::CatCommand> cmds;
            for (int j=0; j<history.size(); ++j)
            {
                orpheus::perception::bullet_orphy2::orphy_agents::CatCommand cc;
                cc.forward = history[j].content()["forward"]->asBool();
                cc.jump = history[j].content()["jump"]->asBool();
                cc.turn = history[j].content()["turn"]->asInt();
                cc.timestamp = history[j].content()["realtimestamp"]->asLongLong();
                cmds.push_back(cc);
            }
            _orphy->setCommands(cmds);
            break;
        }
    }
}

void BulletPerceptionVE::buildPerception()
{
    int nrPerceptionSims = 0;
    int nrDecisionSims = 20; //30 is a good number for this machine
    int nrRemoteSims64 = 0; //10 is a good number for this machine
    int nrRemoteSims65 = 0; //10 is a good number for this machine
    
    //--------------------------------------
    
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> img = boost::shared_ptr<orpheus::metamodel::PerceptualImage>(new orpheus::metamodel::PerceptualImage());
    
	if (m_dynamicsWorld)
	{
        //std::cerr << "real nr of objects: " << m_dynamicsWorld->getNumCollisionObjects() << std::endl;
		for (int i=0; i<m_dynamicsWorld->getNumCollisionObjects(); ++i)
		{
			btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
            btCollisionShape* colShape = body->getCollisionShape();
			//if (body && body->getMotionState())
			{
				btTransform loc;
                loc.setIdentity();
                body->getMotionState()->getWorldTransform(loc);
                orpheus::metamodel::PerceptualObject pobj;
                if (colShape)
                {
                    std::string shName = colShape->getName();
                    shName = boost::to_upper_copy(shName);
                    pobj.sh = shName;
                    if (shName == "BOX")
                    {
                        btVector3 size = ((btBoxShape*)colShape)->getHalfExtentsWithoutMargin();
                        pobj.shSize = size;
                    }
                    else if (shName == "SPHERE")
                    {
                        btScalar radius = ((btSphereShape*)colShape)->getRadius();
                        pobj.shSize.setX(radius);
                    }
                    else if (shName == "CONE")
                    {
                        btScalar radius = ((btConeShape*)colShape)->getRadius();
                        btScalar height = ((btConeShape*)colShape)->getHeight();
                        pobj.shSize.setX(radius);
                        pobj.shSize.setY(height);
                    }
                    else if (shName == "CAPSULESHAPE")
                    {
                        btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                        btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                        pobj.shSize.setX(radius);
                        pobj.shSize.setY(height);
                    }
                    else if (shName == "CAPSULEX")
                    {
                        btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                        btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                        pobj.shSize.setX(radius);
                        pobj.shSize.setY(height);
                    }
                    else if (shName == "CAPSULEZ")
                    {
                        btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                        btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                        pobj.shSize.setX(radius);
                        pobj.shSize.setY(height);
                    }
                    else if (shName == "CYLINDERY")
                    {
                        btVector3 size = ((btCylinderShape*)colShape)->getHalfExtentsWithoutMargin();
                        pobj.shSize = size;
                    }
                    else
                    {
                        std::cerr << "Unknown shape tag [" << shName << "]. Creating Box instead." << std::endl;
                        pobj.sh = "BOX";
                        pobj.shSize = btVector3(1.0f, 1.0f, 1.0f);
                    }
                }
                if (body->getInvMass() == btScalar(0.))
                {
                    pobj.mass = 0.0f;
                }
                else
                {
                    pobj.mass = btScalar(1.0f) / body->getInvMass();
                }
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
    //std::cerr << "Perceiving: " << nowMillis << std::endl;
    img->setZeroTime(now);
    
    /*
    if (img->hasDuplicates())
    {
        std::cerr << "DUPLICATES DETECTED IN ORIGINAL IMAGE !!!" << std::endl;
    }
    */
    
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    
    //image adjustment
    for (int i=0; i<_perceptionSims.size(); ++i)
    {
        boost::shared_ptr<orpheus::metamodel::PerceptualImage> simImage = _perceptionSims[i]->getPerceptualImage();
        std::vector<boost::uuids::uuid> transferred = img->adjustToCorrespondWith(simImage);
        
        orpheus::model_assignment::ModelAssignment::getInstance()->learnObjectModelAssociations(transferred, _perceptionSims[i]);
    }
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> > pSims;
    for (int i=0; i<nrPerceptionSims; ++i)
    {
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        sim->setSubscriberFeedInterval(10);
        
        orpheus::model_assignment::ModelAssignment::getInstance()->assignModelsToSimulation(sim);
        
        if (_perceptionSims.size() > i)
        {
            sim->transferSubscriptionsFrom(_perceptionSims[i]);
        }
        
        pSims.push_back(sim);
    }
    
    while (_perceptionSims.size() > 0)
    {
        orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_perceptionSims[0]);
        _perceptionSims.erase(_perceptionSims.begin());
    }
    
    for (int i=0; i<pSims.size(); ++i)
    {
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(pSims[i]);
        _perceptionSims.push_back(pSims[i]);
        pSims[i]->setMaxRunTime(_perceptionDelay);
        pSims[i]->setStepSize(_unifiedStepSize);
        
        boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
        pSims[i]->setZeroTime(now);
        
        pSims[i]->start();
    }
    
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> > dSims;
    for (int i=0; i<nrDecisionSims; ++i)
    {
        if ((i < _decisionSims.size()) && (_decisionSims[i]->isRunning())) continue;
        
        if (_decisionSims.size() > i)
        {
            boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            
            std::vector<orpheus::value_specifications::ValueBag> history = _decisionSims[i]->getSimulationControllerHistory();
            
            if (history.size() > 0 && _decisionSims[i]->accessGoal()->isSatisfied() && history[0].content()["realtimestamp"]->asLongLong() > nowMillis)
            {
                //std::cerr << "still valid successful prediction !" << std::endl;
                continue; //still valid
            }
        }
        
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        sim->setSubscriberFeedInterval(120);
        
        orpheus::model_assignment::ModelAssignment::getInstance()->assignModelsToSimulation(sim);
        
        //add controller
        boost::shared_ptr<orpheus::simulation_engine::SimulationController> ctrl = boost::shared_ptr<orpheus::simulation_engine::SimulationController>(new orpheus::simulation_engine::SimulationController());
        sim->setSimulationController(ctrl);
        
        //add goal
        boost::shared_ptr<orpheus::goal_system::Goal> goal = boost::shared_ptr<orpheus::goal_system::Goal>(new orpheus::goal_system::Goal());
        sim->setGoal(goal);
        
        if (_decisionSims.size() > i)
        {
            sim->transferSubscriptionsFrom(_decisionSims[i]);
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_decisionSims[i]);
            _decisionSims[i] = sim;
        }
        else
        {
            _decisionSims.push_back(sim);
        }
        
        float rnd = ((float)rand()/RAND_MAX);
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
        sim->setMaxRunTime(1.0f+14.0f*rnd);
        sim->setStepSize(_unifiedStepSize);
        
        boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
        sim->setZeroTime(now);
        
        sim->start();
    }
    
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    
    for (int i=0; i<nrRemoteSims64; ++i)
    {
        if ((i < _remoteDecisionSims64.size()) && (_remoteDecisionSims64[i]->isRunning())) continue;
        
        if (_remoteDecisionSims64.size() > i)
        {
            boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            
            std::vector<orpheus::value_specifications::ValueBag> history = _remoteDecisionSims64[i]->getSimulationControllerHistory();
            
            if (history.size() > 0 && _remoteDecisionSims64[i]->accessGoal()->isSatisfied() && history[0].content()["realtimestamp"]->asLongLong() > nowMillis)
            {
                //std::cerr << "still valid successful prediction !" << std::endl;
                continue; //still valid
            }
        }
        
        boost::shared_ptr<orpheus::simulation_engine::SimulationRemote> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationRemote>(new orpheus::simulation_engine::SimulationRemote(img, "192.168.41.64", "8090"));
        
        //add goal
        boost::shared_ptr<orpheus::goal_system::Goal> goal = boost::shared_ptr<orpheus::goal_system::Goal>(new orpheus::goal_system::Goal());
        sim->setGoal(goal);
        
        if (_remoteDecisionSims64.size() > i)
        {
            sim->transferSubscriptionsFrom(_remoteDecisionSims64[i]);
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_remoteDecisionSims64[i]);
            _remoteDecisionSims64[i] = sim;
        }
        else
        {
            _remoteDecisionSims64.push_back(sim);
        }
        
        float rnd = ((float)rand()/RAND_MAX);
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
        sim->setMaxRunTime(5.0f+10.0f*rnd);
        sim->setStepSize(_unifiedStepSize);
        
        boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
        sim->setZeroTime(now);
        
        sim->start();
    }
    
    //--------------------------------------------
    
    for (int i=0; i<nrRemoteSims65; ++i)
    {
        if ((i < _remoteDecisionSims65.size()) && (_remoteDecisionSims65[i]->isRunning())) continue;
        
        if (_remoteDecisionSims65.size() > i)
        {
            boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
            boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
            long long nowMillis = (now - epoch).total_milliseconds();
            
            std::vector<orpheus::value_specifications::ValueBag> history = _remoteDecisionSims65[i]->getSimulationControllerHistory();
            
            if (history.size() > 0 && _remoteDecisionSims65[i]->accessGoal()->isSatisfied() && history[0].content()["realtimestamp"]->asLongLong() > nowMillis)
            {
                //std::cerr << "still valid successful prediction !" << std::endl;
                continue; //still valid
            }
        }
        
        boost::shared_ptr<orpheus::simulation_engine::SimulationRemote> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationRemote>(new orpheus::simulation_engine::SimulationRemote(img, "192.168.41.65", "8090"));
        
        //add goal
        boost::shared_ptr<orpheus::goal_system::Goal> goal = boost::shared_ptr<orpheus::goal_system::Goal>(new orpheus::goal_system::Goal());
        sim->setGoal(goal);
        
        if (_remoteDecisionSims65.size() > i)
        {
            sim->transferSubscriptionsFrom(_remoteDecisionSims65[i]);
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_remoteDecisionSims65[i]);
            _remoteDecisionSims65[i] = sim;
        }
        else
        {
            _remoteDecisionSims65.push_back(sim);
        }
        
        float rnd = ((float)rand()/RAND_MAX);
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
        sim->setMaxRunTime(5.0f+10.0f*rnd);
        sim->setStepSize(_unifiedStepSize);
        
        boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
        sim->setZeroTime(now);
        
        sim->start();
    }
}

}

}
}
