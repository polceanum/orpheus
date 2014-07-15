#ifndef BULLET_PERCEPTION_VE_ORPHY3_H
#define BULLET_PERCEPTION_VE_ORPHY3_H

#include "Models/model.h"
#include "bullet/Orphy3/orphyCat3.h"
#include "bullet/Orphy3/bird3.h"
#include "bullet/Orphy3/food3.h"
#include "SimulationEngine/simulation.h"

#ifdef _WINDOWS
#include "Win32DemoApplication.h"
#define PlatformDemoApplication Win32DemoApplication
#else
#include "GlutDemoApplication.h"
#define PlatformDemoApplication GlutDemoApplication
#endif

#include "LinearMath/btAlignedObjectArray.h"
#include <string>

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

namespace bullet_orphy3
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
    
    void takeDecision();
    
    virtual void buildPerception();
    virtual void runORPHEUS(boost::shared_ptr<orpheus::metamodel::PerceptualImage>);
	
	virtual void step(float dt, bool display);
	
	virtual void initPhysics();
	
	void createScene();
    
	virtual void clientMoveAndDisplay();

	virtual void displayCallback();
	
	void save(std::string);
	void load(std::string);
	
protected:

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
    
    //--------------------------------------------------------
    boost::shared_ptr<orphy_agents::OrphyCat> _orphy;
    std::vector<boost::shared_ptr<orphy_agents::Bird> > _birds;
    std::vector<boost::shared_ptr<orphy_agents::Food> > _food;
    //--------------------------------------------------------
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _perceptionSims;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _decisionSims;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _remoteDecisionSims64;
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _remoteDecisionSims65;
    std::vector<bool> _decisionChecked;
    bool _foundDecision;
};

}

}
}

#endif //BASIC_DEMO_H

