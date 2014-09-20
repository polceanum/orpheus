#include "Models/ReactiveBehavior/NonLearningBoids2/food2.h"

#include "LinearMath/btDefaultMotionState.h"
#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

Food::Food()
{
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
    
    startTransform.setOrigin(btVector3(btScalar((((float)rand())/RAND_MAX)*200.0f-100.0f), btScalar(0.5f), (((float)rand())/RAND_MAX)*200.0f-100.0f));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    _dynamicsWorld->addRigidBody(_body);
    */
}

Food::~Food()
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

btVector3 Food::getOrigin()
{
    return _position;
}

void Food::consume()
{
    _position = btVector3(0.0f, 0.0f, -1000.0f);
}

void Food::initialize()
{
    
}

void Food::erase()
{
    
}

void Food::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //m_dynamicsWorld->setGravity(btVector3(0,boost::any_cast<float>(params["gravity"]),0));
}

void Food::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if (permitted.size() > 0)
    {
        const orpheus::metamodel::PerceptualObject &pobj = img->getObject(permitted[0]);
        _position = pobj.pos;
        _rotation = pobj.rot;
        _linearVelocity = pobj.lvel;
        _angularVelocity = pobj.avel;
    }
    else
    {
        std::cerr << "Rogue Food module !" << std::endl;
    }
}

void Food::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if (permitted.size() > 0)
    {
        const orpheus::metamodel::PerceptualObject &pin = input->getObject(permitted[0]);
        orpheus::metamodel::PerceptualObject &pout = output->accessObject(permitted[0]);
        pout.pos += (_position-pin.pos);
        
        btQuaternion quat = _rotation.normalized();
        quat *= (pin.rot).inverse();
        quat.normalize();
        quat *= (pout.rot);
        quat.normalize();
        pout.rot = quat;
        
        pout.lvel += (_linearVelocity-pin.lvel);
        pout.avel += (_angularVelocity-pin.avel);
    }
    else
    {
        std::cerr << "Rogue Food module !" << std::endl;
    }
}

void Food::step(float dt)
{
    //just be delicious...
}

}

}
}
