#include "Models/ReactiveBehavior/NonLearningBoids2/bird2.h"

#include "boost/uuid/uuid_io.hpp"
#include "BulletCollision/NarrowPhaseCollision/btRaycastCallback.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

Bird::Bird()
{
	_altitude = 10.0f;
    
    _useSight = true;
    _need = false;
}

Bird::~Bird()
{
	
}

void Bird::initialize()
{
    _visionTest = boost::shared_ptr<VisionTest>(new VisionTest());
    _visionTest->initialize();
    _visionTest->createScene();
}

void Bird::erase()
{
    
}

void Bird::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //m_dynamicsWorld->setGravity(btVector3(0,boost::any_cast<float>(params["gravity"]),0));
}

boost::shared_ptr<Model> Bird::copy()
{
    boost::shared_ptr<Model> copy = boost::shared_ptr<Model>(new Bird());
    copy->accessParameters() = accessParameters().copy();
    return copy;
}

void Bird::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    _visionTest->updateFromImage(img);
    
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if ((permitted.size() > 0) && (img->contains(permitted[0])))
    {
        const orpheus::metamodel::PerceptualObject &pobj = img->getObject(permitted[0]);
        _position = pobj.pos;
        _rotation = pobj.rot;
        _linearVelocity = pobj.lvel;
        _angularVelocity = pobj.avel;
        
        //see foods
        _foodIds.clear();
        _foodLocations.clear();
        for (int i=0; i<img->size(); ++i)
        {
            if (img->getObject(i).sh == "CONE")
            {
                _foodIds.push_back(img->getObject(i).id);
                _foodLocations.push_back(img->getObject(i).pos);
            }
        }
        
        /*
        //see avoids
        _idsToAvoid.clear();
        _birdsToAvoid.clear();
        for (int i=0; i<img->size(); ++i)
        {
            if (img->getObject(i).sh == "CAPSULEZ")
            {
                _idsToAvoid.push_back(img->getObject(i).id);
                _birdsToAvoid.push_back(img->getObject(i).pos);
            }
        }
        */
        
        //see runaways
        _runAwayIds.clear();
        _runAwayLocations.clear();
        _idsToAvoid.clear();
        _birdsToAvoid.clear();
        for (int i=1; i<img->size(); ++i)
        {
            if (img->getObject(i).sh == "SPHERE")
            {
                _runAwayIds.push_back(img->getObject(i).id);
                _runAwayLocations.push_back(img->getObject(i).pos);
            }
            else if ((img->getObject(i).sh == "BOX") && (img->getObject(i).shSize.getX() < 10.0f))
            {
                _idsToAvoid.push_back(img->getObject(i).id);
                _birdsToAvoid.push_back(img->getObject(i).pos);
            }
        }
    }
    else
    {
        //std::cerr << "Rogue Bird module !" << std::endl;
    }
}

void Bird::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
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
        }
    }
    _eatenFood.clear();
}

void Bird::step(float dt)
{
    _angularVelocity = btVector3(0.0f, 0.0f, 0.0f);
    
    _sight(dt);
    _propulsion(dt);
    _stabilizeRoll(dt);
    //_steer(M_PI_2/4.0f, dt);
    _goTo(btVector3(0.0f, 0.0f, 0.0f), dt);
    _holdAltitude(dt);
}

void Bird::_sight(float dt)
{
    //btVector3 red(1,0,0);
    //btVector3 blue(0,0,1);
    
    if (_useSight)
    {
        for (int i=0; i<_runAwayLocations.size(); ++i)
        {
            btVector3 from = _position+getForwardVector()*2.0f;
            btVector3 to = _runAwayLocations[i];
            
            if ((to-from).angle(getForwardVector()) > 3.0f*M_PI/4.0f) continue;
            if ((to-from).length() > 100.0f) continue;
            
            /*
            float rndUp = ((float)rand()/RAND_MAX)*2.0f-1.0f;
            float rndRight = ((float)rand()/RAND_MAX)*2.0f-1.0f;
            to += getUpVector()*20.0f*rndUp;
            to += getRightVector()*20.0f*rndRight;
            */
            
            btCollisionWorld::ClosestRayResultCallback	closestResults(from,to);
            closestResults.m_flags |= btTriangleRaycastCallback::kF_FilterBackfaces;
            _visionTest->rayTest(from,to,closestResults);
            
            if (closestResults.hasHit())
            {
                btVector3 p = from.lerp(to,closestResults.m_closestHitFraction);
                //_debugDrawer->drawSphere(p,1.0f,red);
                //_debugDrawer->drawLine(p,p+closestResults.m_hitNormalWorld,blue);
                
                const btRigidBody* body = btRigidBody::upcast(closestResults.m_collisionObject);
                const btCollisionShape* colShape = body->getCollisionShape();
                if (!body->isStaticObject())
                {
                    if (std::string(colShape->getName()) == std::string("SPHERE"))
                    {
                        //std::cerr << "colShape: " << colShape->getName() << " OMG OMG !! TEH CAT IS HERE !!" << std::endl;
                        _avoid(p, M_PI_2, dt);
                    }
                }
            }
        }
    }
    /*
    for (int i=0; i<_birdsToAvoid.size(); ++i)
    {
        btVector3 from = _position+getForwardVector()*2.0f;
        btVector3 to = _birdsToAvoid[i];
        
        if ((to-from).angle(getForwardVector()) > _fieldOfView) continue;
        if ((to-from).length() > 20.0f) continue;
        
        btCollisionWorld::ClosestRayResultCallback	closestResults(from,to);
        closestResults.m_flags |= btTriangleRaycastCallback::kF_FilterBackfaces;
        _visionTest->rayTest(from,to,closestResults);
        
        if (closestResults.hasHit())
        {
            btVector3 p = from.lerp(to,closestResults.m_closestHitFraction);
            //_debugDrawer->drawSphere(p,1.0f,red);
            //_debugDrawer->drawLine(p,p+closestResults.m_hitNormalWorld,blue);
            
            const btRigidBody* body = btRigidBody::upcast(closestResults.m_collisionObject);
            const btCollisionShape* colShape = body->getCollisionShape();
            if (body->isStaticObject())
            {
                if (std::string(colShape->getName()) == std::string("Box"))
                {
                    //std::cerr << "colShape: " << colShape->getName() << " OMG OMG !! TEH CAT IS HERE !!" << std::endl;
                    _avoid(p, M_PI_2, dt);
                }
            }
        }
    }
    */
}

void Bird::_propulsion(float dt)
{
    /*
    //std::cerr << "position_before = " << _position.getX() << " " << _position.getY() << " " << _position.getZ() << std::endl;
    btVector3 pos = _position;
    pos = pos + BIRD2_MAX_SPEED*dt*getForwardVector();
    _position = pos;
    //std::cerr << "position_after = " << _position.getX() << " " << _position.getY() << " " << _position.getZ() << " " << std::endl;
    */
    
    _linearVelocity = BIRD2_MAX_SPEED*getForwardVector();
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

void Bird::_avoid(btVector3 loc, float angle, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(-angle, dt);
    }
    else
    {
        _steer(angle, dt);
    }
}

void Bird::_goTo(btVector3 loc, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(M_PI_2/2.0f, dt);
    }
    else
    {
        _steer(-M_PI_2/2.0f, dt);
    }
}

}

}
}
