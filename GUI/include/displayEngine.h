#ifndef DISPLAY_ENGINE_H
#define DISPLAY_ENGINE_H

#include <Models/model.h>

#ifdef _WINDOWS
#include "Win32DemoApplication.h"
#define PlatformDemoApplication Win32DemoApplication
#else
#include "GlutDemoApplication.h"
#define PlatformDemoApplication GlutDemoApplication
#endif

#include "LinearMath/btAlignedObjectArray.h"
#include <string>

#include <eigen3/Eigen/Geometry>

class btBroadphaseInterface;
class btCollisionShape;
class btOverlappingPairCache;
class btCollisionDispatcher;
class btConstraintSolver;
struct btCollisionAlgorithmCreateFunc;
class btDefaultCollisionConfiguration;

namespace orpheus
{
namespace gui
{

//-----------------------------------------------------------------//

class DisplayEngine : public PlatformDemoApplication
{
public:
	DisplayEngine();
	virtual ~DisplayEngine();
	
	virtual void initialize();
	virtual void erase();
	virtual void reset(); //erase+initialize
	virtual void step(float dt);
	
	virtual void step(float dt, bool display);
	
	virtual void initPhysics();
	
	void createScene();
	virtual void clientMoveAndDisplay();

	virtual void displayCallback();
	
	void setSimulationSpeed(float);
	
	void save(std::string);
	void load(std::string);
    
    btRigidBody* createRigidBody(btTransform, std::string, Eigen::Vector3d, float);
    void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage>);
    
protected:
	

private:
	//keep the collision shapes, for deletion/cleanup
	btAlignedObjectArray<btCollisionShape*>	m_collisionShapes;

	btBroadphaseInterface*	m_broadphase;

	btCollisionDispatcher*	m_dispatcher;

	btConstraintSolver*	m_solver;

	btDefaultCollisionConfiguration* m_collisionConfiguration;
    
    std::map<boost::uuids::uuid, btRigidBody*> _perceptionToBullet;
    std::map<btRigidBody*, boost::uuids::uuid> _bulletToPerception;
};

}
}

#endif //BASIC_DEMO_H

