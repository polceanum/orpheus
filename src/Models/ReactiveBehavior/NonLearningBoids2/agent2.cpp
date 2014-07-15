#include "Models/ReactiveBehavior/NonLearningBoids2/agent2.h"

#include "LinearMath/btDefaultMotionState.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

Agent::Agent()
{
    _fieldOfView = M_PI/6.0;
    /*
    btBoxShape* colShape = new btBoxShape(btVector3(1.0f,1.0f,1.0f));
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
    
    startTransform.setOrigin(btVector3(btScalar(0.0f), btScalar(0.5f), btScalar(0.0f)));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    _dynamicsWorld->addRigidBody(_body);
    */
}

Agent::~Agent()
{
    /*
    if (_body && _body->getMotionState())
    {
        delete _body->getMotionState();
    }
    _dynamicsWorld->removeCollisionObject( _body );
    delete _body;
    
    delete _collisionShape;
    */
}

//Returns local forward vector of bird 
btVector3 Agent::getForwardVector()
{
    btVector3 localForwardVector;
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(_position);
    trans.setRotation(_rotation);
    localForwardVector = (trans * WORLD_FORWARD - _position);
    return localForwardVector.normalized();
} 

//Returns local up vector of bird 
btVector3 Agent::getUpVector()
{
    btVector3 localUpVector;
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(_position);
    trans.setRotation(_rotation);
    localUpVector = (trans * WORLD_UP - _position);
    return localUpVector.normalized();
}

btVector3 Agent::getRightVector()
{
    btVector3 forward = getForwardVector();
    btVector3 up = getUpVector();
    
    return (forward.cross(up)).normalized();
}

bool Agent::canSee(btVector3 pos)
{
    btVector3 toTarget = pos - _position;
    
    float dot = getForwardVector().dot(toTarget.normalized());
    
    return (acos(dot) < _fieldOfView);
}

void Agent::_applyFriction(float dt, float linearFriction, float angularFriction)
{
    btVector3 vel;
    
    vel = _linearVelocity;
    vel = vel * linearFriction;
    //_body->setLinearVelocity(vel);
    _linearVelocity = vel;
    
    vel = _angularVelocity;
    vel = vel * angularFriction;
    //_body->setAngularVelocity(vel);
    _angularVelocity = vel;
}

}

}
}
