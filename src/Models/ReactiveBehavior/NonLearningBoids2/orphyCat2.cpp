#include "Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.h"

#include "LinearMath/btDefaultMotionState.h"
#include "ValueSpecifications/valueSpecification.h"
#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

OrphyCat::OrphyCat()
{
    //create parameters
    orpheus::value_specifications::ValueBag &params = accessParameters();
    params.content()["forward"] = orpheus::value_specifications::ValueSpecification::Bool(false);
    params.content()["jump"] = orpheus::value_specifications::ValueSpecification::Bool(false);
    params.content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(0);
}

OrphyCat::~OrphyCat()
{
    
}

void OrphyCat::initialize()
{
    
}

void OrphyCat::erase()
{
    
}

void OrphyCat::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //m_dynamicsWorld->setGravity(btVector3(0,boost::any_cast<float>(params["gravity"]),0));
}

boost::shared_ptr<Model> OrphyCat::copy()
{
    boost::shared_ptr<Model> copy = boost::shared_ptr<Model>(new OrphyCat());
    copy->accessParameters() = accessParameters().copy();
    return copy;
}

void OrphyCat::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if ((permitted.size() > 0) && (img->contains(permitted[0])))
    {
        const orpheus::metamodel::PerceptualObject &pobj = img->getObject(permitted[0]);
        _position = pobj.pos;
        _rotation = pobj.rot;
        _linearVelocity = pobj.lvel;
        _angularVelocity = pobj.avel;
        
        //see birds
        _birdsIds.clear();
        _birdsPositions.clear();
        for (int i=0; i<img->size(); ++i)
        {
            if (img->getObject(i).sh == "CAPSULEZ")
            {
                _birdsIds.push_back(img->getObject(i).id);
                _birdsPositions.push_back(img->getObject(i).pos);
            }
        }
    }
    else
    {
        //std::cerr << "Rogue Bird module !" << std::endl;
    }
}

void OrphyCat::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if ((permitted.size() > 0) && (input->contains(permitted[0])) && (output->contains(permitted[0])))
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
        //std::cerr << "Rogue Bird module !" << std::endl;
    }
    
    for (int i=0; i<_eatenFood.size(); ++i)
    {
        if (output->contains(_eatenFood[i]))
        {
            output->removeObject(_eatenFood[i]);
            //std::cerr << "removing bird" << std::endl;
        }
    }
    _eatenFood.clear();
}

void OrphyCat::step(float dt)
{
    //_linearVelocity = btVector3(0,0,0);
    _angularVelocity = btVector3(0,0,0);
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    
    if (params.content()["forward"]->asBool())
    {
        _propulsion(dt);
    }
    else
    {
        _linearVelocity.setX(0.0f);
        _linearVelocity.setZ(0.0f);
    }
    
    if (params.content()["jump"]->asBool())
    {
        _jump(true, dt);
    }
    else
    {
        _jump(false, dt);
    }
    
    if (params.content()["turn"]->asInt() > 0)
    {
        _steer(M_PI/2.0f, dt);
    }
    else if (params.content()["turn"]->asInt() < 0)
    {
        _steer(-M_PI/2.0f, dt);
    }
    
    _stabilizeUp(dt);
    _eat(dt);
}

void OrphyCat::_propulsion(float dt)
{
    /*
    btVector3 pos = _position;
    pos = pos + CAT_MAX_SPEED*dt*getForwardVector();
    _position = pos;
    */
    _linearVelocity = CAT_MAX_SPEED*getForwardVector();
}

void OrphyCat::_steer(float angle, float dt)
{
    btQuaternion quat = _rotation;
    btVector3 axis = getUpVector();
    
    btQuaternion quat2(axis, angle*dt);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void OrphyCat::_stabilizeUp(float dt)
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

void OrphyCat::_jump(bool j, float dt)
{
    btVector3 pos = _position;
    if (j)
    {
        pos.setY(10.0f);
    }
    else
    {
        pos.setY(1.0f);
    }
    _position = pos;
}

void OrphyCat::_eat(float dt)
{
    if (_birdsPositions.size()==0) return;
    
    for (int i=0; i<_birdsPositions.size(); ++i)
    {
        btVector3 toTarget = _birdsPositions[i] - _position;
        float dist = toTarget.length();
        
        if (dist < 5.0f)
        {
            _eatenFood.push_back(_birdsIds[i]);
            //std::cerr << "eaten !!" << std::endl;
        }
    }
}

}

}
}
