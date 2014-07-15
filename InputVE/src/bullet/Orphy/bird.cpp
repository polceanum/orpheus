#include "bullet/Orphy/bird.h"

namespace orpheus
{
namespace perception
{

namespace bullet_orphy
{
namespace orphy_agents
{

Bird::Bird(btDynamicsWorld* world) : Agent(world)
{
	_altitude = 10.0f;
    _dead = false;
    
    btCapsuleShapeZ* colShape = new btCapsuleShapeZ(1.0f, 1.0f); //btBoxShape(btVector3(1.0f,1.0f,1.0f));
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
    
    startTransform.setOrigin(btVector3(btScalar(0.0f), btScalar(10.0f), btScalar(0.0f)));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    //_body->setCollisionFlags(_body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
    _body->setActivationState(DISABLE_DEACTIVATION);
    
    _dynamicsWorld->addRigidBody(_body);
}

Bird::~Bird()
{
	
}

void Bird::step(float dt)
{
    btTransform loc;
    loc.setIdentity();
    
    if (_body && _body->getMotionState())
    {
        _body->getMotionState()->getWorldTransform(loc);
        //std::cerr << "dbg1" << std::endl;
    }
    else if (_body)
    {
        loc = _body->getWorldTransform();
        //std::cerr << "dbg2" << std::endl;
    }
    
    _position = loc.getOrigin();
    _rotation = loc.getRotation();
    _linearVelocity = btVector3(0,0,0); //_body->getLinearVelocity();
    _angularVelocity = btVector3(0,0,0); //_body->getAngularVelocity();
    
    //---------------------------------------------------//
    
    _body->activate(true);
    
    _propulsion(dt);
    _stabilizeRoll(dt);
    _steer(M_PI_2/4.0f, dt);
    _holdAltitude(dt);
    
    //---------------------------------------------------//
    
    if (_dead)
    {
        //respawn
        //_position = btVector3(btScalar((((float)rand())/RAND_MAX)*200.0f-100.0f), btScalar(10.0f), (((float)rand())/RAND_MAX)*200.0f-100.0f);
        _position = btVector3(btScalar(0.0f), btScalar(10.0f), btScalar(0.0f));
        _rotation = btQuaternion(0,0,0,1);
        _dead = false;
    }
    
    btTransform btt;
    btt.setIdentity();
    btt.setOrigin(_position);
    btt.setRotation(_rotation);
    
    _body->setWorldTransform(btt);
    _body->getMotionState()->setWorldTransform(btt);
    _body->setLinearVelocity(_linearVelocity);
    _body->setAngularVelocity(_angularVelocity);
}

void Bird::addAvoidBird(boost::shared_ptr<Bird> bird)
{
    _birdsToAvoid.push_back(bird);
}

void Bird::addRunAway(boost::shared_ptr<OrphyCat> cat)
{
    _toRunAwayFrom.push_back(cat);
}

void Bird::addFoodLocation(boost::shared_ptr<Food> food)
{
    _foodLocations.push_back(food);
}

void Bird::consume()
{
	_dead = true;
}

void Bird::_propulsion(float dt)
{
    btVector3 pos = _position;
    pos = pos + BIRD_MAX_SPEED*dt*getForwardVector();
    _position = pos;
}

void Bird::_steer(float angle, float dt)
{
    btQuaternion quat = _rotation;
    btVector3 axis = getUpVector();
    
    btQuaternion quat2(axis, angle*dt);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void Bird::_holdAltitude(float dt)
{
    btVector3 pos = _position;
    pos = pos + (_altitude-pos.getY())*dt*btVector3(0.0f, 1.0f, 0.0f);
    _position = pos;
}

void Bird::_stabilizeRoll(float dt)
{
    btQuaternion quat = _rotation;
    btVector3 torqueVector = getUpVector().cross(btVector3(0.0f, 1.0f, 0.0f));
    float angle = getUpVector().angle(btVector3(0.0f, 1.0f, 0.0f));
    btVector3 axis = torqueVector.normalized();
    if (axis.length() != axis.length()) //in case of exactly correct position, torque vector becomes 0, therefore the normalization is NaN.
    {
        axis = btVector3(1.0f, 0.0f, 0.0f);
    }
    
    btQuaternion quat2 = btQuaternion(axis, angle*dt*10);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

}
}

}
}
