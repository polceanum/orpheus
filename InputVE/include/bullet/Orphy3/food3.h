#ifndef FOOD3
#define FOOD3

#include "btBulletDynamicsCommon.h"

namespace orpheus
{
namespace perception
{

namespace bullet_orphy3
{
namespace orphy_agents
{

class Food
{
public:
    Food(btDynamicsWorld*);
	virtual ~Food();
    
    btVector3 getOrigin();
    
    void consume();
	
protected:
    btDynamicsWorld* _dynamicsWorld;
    btCollisionShape* _collisionShape;
    btRigidBody* _body;
    
private:
	
};

}
}

}
}

#endif
