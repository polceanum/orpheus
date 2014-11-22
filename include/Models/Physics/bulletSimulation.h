#ifndef BULLET_SIMULATION_H
#define BULLET_SIMULATION_H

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
#include <map>

class btBroadphaseInterface;
class btCollisionShape;
class btOverlappingPairCache;
class btCollisionDispatcher;
class btConstraintSolver;
struct btCollisionAlgorithmCreateFunc;
class btDefaultCollisionConfiguration;

namespace orpheus
{
namespace models
{

//-----------------------------------------------------------------//

class BulletSimulation : public PlatformDemoApplication, public Model
{
public:
	BulletSimulation();
	virtual ~BulletSimulation();
	
	//------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy() const;
    
protected:
    virtual void step(float dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output);
	//-------------------------------------------//
	
public:
    
	virtual void step(float dt, bool display);
	
	virtual void initPhysics();
	
	void createScene();
    void createGround();
    btRigidBody* createRigidBody(btTransform, std::string, btVector3, float);
	virtual void clientMoveAndDisplay();

	virtual void displayCallback();
	
	static DemoApplication* Create()
	{
		BulletSimulation* demo = new BulletSimulation;
		demo->myinit();
		demo->initPhysics();
		return demo;
	}

protected:
	float _simSpeedMultiplier;
	int _maxSubSteps;
    std::map<boost::uuids::uuid, btRigidBody*> _perceptionToBullet;
    std::map<btRigidBody*, boost::uuids::uuid> _bulletToPerception;

private:
	//keep the collision shapes, for deletion/cleanup
	btAlignedObjectArray<btCollisionShape*>	m_collisionShapes;

	btBroadphaseInterface*	m_broadphase;

	btCollisionDispatcher*	m_dispatcher;

	btConstraintSolver*	m_solver;

	btDefaultCollisionConfiguration* m_collisionConfiguration;
};

}
}

#endif //BASIC_DEMO_H

