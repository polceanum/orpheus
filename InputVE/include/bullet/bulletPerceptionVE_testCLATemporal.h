#ifndef BULLET_PERCEPTION_VE_TESTCLATEMPORAL_H
#define BULLET_PERCEPTION_VE_TESTCLATEMPORAL_H

#include "Models/model.h"

#ifdef _WINDOWS
#include "Win32DemoApplication.h"
#define PlatformDemoApplication Win32DemoApplication
#else
#include "GlutDemoApplication.h"
#define PlatformDemoApplication GlutDemoApplication
#endif

#include "LinearMath/btAlignedObjectArray.h"
#include <string>

#include "SimulationEngine/simulation.h"

class btBroadphaseInterface;
class btCollisionShape;
class btOverlappingPairCache;
class btCollisionDispatcher;
class btConstraintSolver;
struct btCollisionAlgorithmCreateFunc;
class btDefaultCollisionConfiguration;

namespace orpheus
{
namespace perception
{

namespace bullet_testCLATemporal
{

//-----------------------------------------------------------------//

class BulletPerceptionVE : public PlatformDemoApplication
{
public:
	BulletPerceptionVE(float);
	virtual ~BulletPerceptionVE();
	
	//------Model interface implementation ------//
	virtual void initialize();
	virtual void erase();
	virtual void reset(); //erase+initialize
	virtual void step(float dt);
	
	virtual std::string toString();
	virtual void fromString(std::string);
	//-------------------------------------------//
    
    virtual void buildPerception(float);
	
	virtual void step(float dt, bool display);
	
	virtual void initPhysics();
	
	void createScene();
	virtual void clientMoveAndDisplay();

	virtual void displayCallback();
	
	void setSimulationSpeed(float);
	
	void save(std::string);
	void load(std::string);
	/*
	static DemoApplication* Create()
	{
        BulletPerceptionVE* demo = new BulletPerceptionVE;
		demo->myinit();
		demo->initPhysics();
		return demo;
	}
    */
protected:
	float _simSpeedMultiplier;
	int _maxSubSteps;

private:
	//keep the collision shapes, for deletion/cleanup
	btAlignedObjectArray<btCollisionShape*>	m_collisionShapes;

	btBroadphaseInterface*	m_broadphase;

	btCollisionDispatcher*	m_dispatcher;

	btConstraintSolver*	m_solver;

	btDefaultCollisionConfiguration* m_collisionConfiguration;
    
    float _perceptionDelay;
    boost::posix_time::ptime _lastPerception;
    float _unifiedStepSize;
    
    //SM stuff
    int _currentState;
    int _moves;
    long _lastPassedTime;
    float _px, _py, _pz;
    float _vx, _vy, _vz;
    void _SMstep(float);
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _perceptionSims;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _decisionSims;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _remoteDecisionSims64;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _remoteDecisionSims65;
};

}

}
}

#endif //BASIC_DEMO_H

