#ifndef AGENT_VISION_TEST_H
#define AGENT_VISION_TEST_H

/*
#ifdef _WINDOWS
#include "Win32DemoApplication.h"
#define PlatformDemoApplication Win32DemoApplication
#else
#include "GlutDemoApplication.h"
#define PlatformDemoApplication GlutDemoApplication
#endif
*/

#include "LinearMath/btAlignedObjectArray.h"
#include <string>
#include "boost/shared_ptr.hpp"

#include "Metamodel/perceptualImage.h"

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

namespace reactive_behaviors2
{

//-----------------------------------------------------------------//

class VisionTest //: public PlatformDemoApplication
{
public:
	VisionTest();
	virtual ~VisionTest();
	
	virtual void initialize();
	virtual void erase();
	virtual void reset(); //erase+initialize
	
	virtual void initPhysics();
	
	void createScene();
    
    btRigidBody* createRigidBody(btTransform, std::string, btVector3, float);
    void updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage>);
    
    void rayTest(btVector3&, btVector3&, btCollisionWorld::ClosestRayResultCallback&);
    
protected:
	

private:
    btDynamicsWorld* m_dynamicsWorld;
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
}

#endif

