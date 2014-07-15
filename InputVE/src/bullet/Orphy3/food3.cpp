#include "bullet/Orphy3/food3.h"

#include "LinearMath/btDefaultMotionState.h"

namespace orpheus
{
namespace perception
{

namespace bullet_orphy3
{
namespace orphy_agents
{

Food::Food(btDynamicsWorld* world)
{
    _dynamicsWorld = world;
    
    btConeShape* colShape = new btConeShape(1.0f, 1.0f);
    _collisionShape = colShape;

    /// Create Dynamic Objects
    btTransform startTransform;
    startTransform.setIdentity();

    btScalar mass(1.f);

    //rigidbody is dynamic if and only if mass is non zero, otherwise static
    bool isDynamic = (mass != 0.f);

    btVector3 localInertia(0,0,0);
    if (isDynamic)
        colShape->calculateLocalInertia(mass,localInertia);
    
    startTransform.setOrigin(btVector3(btScalar((((float)rand())/RAND_MAX)*200.0f-100.0f), btScalar(0.5f), (((float)rand())/RAND_MAX)*200.0f-100.0f));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    _dynamicsWorld->addRigidBody(_body);
}

Food::~Food()
{
    if (_body && _body->getMotionState())
    {
        delete _body->getMotionState();
    }
    _dynamicsWorld->removeCollisionObject( _body );
    delete _body;
    
    delete _collisionShape;
}

btVector3 Food::getOrigin()
{
    return _body->getWorldTransform().getOrigin();
}

void Food::consume()
{
    _body->activate(true);
    _body->getWorldTransform().setOrigin(btVector3(btScalar((((float)rand())/RAND_MAX)*200.0f-100.0f), btScalar(0.5f), (((float)rand())/RAND_MAX)*200.0f-100.0f));
}

}
}

}
}
