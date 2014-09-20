#include "Models/StateMachine/smController.h"

#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/uuid/uuid_io.hpp>

#include "Metamodel/perceptualObject.h"
#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace models
{

SMController::SMController(): _controlledObj()
{
    _initialized = false;
    _currentState = 0;
    _px = 0.0f;
    _py = 0.0f;
    _pz = 0.0f;
    _vx = 0.0f;
    _vy = 0.0f;
    _vz = 0.0f;
    
    //std::map<std::string, boost::any> &params = accessParameters();
    //set params...
}

SMController::~SMController()
{
    
}

void SMController::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //apply params...
}

boost::shared_ptr<Model> SMController::copy()
{
    boost::shared_ptr<Model> copy = boost::shared_ptr<Model>(new SMController());
    copy->accessParameters() = accessParameters().copy();
    return copy;
}

void SMController::initialize()
{
    _currentState = 0;
}

void SMController::erase()
{
    //delete any internal data
}

void SMController::step(float dt)
{
    long long now = _getVirtualTimeBeforeStep()+(long long)(dt*1000);
    long long t1 = (long long)(now/1000.0);
    long long t2 = (long long)(_getVirtualTimeBeforeStep()/1000.0);
    
    /*
    if (t1 > t2)
    {
        std::cerr << "SMController::step: before" << " Pos: " << _px << " " << _py << " " << _pz << std::endl;
        _currentState = t1%4;
        if (_currentState == 0)
        {
            //_vy += 3.0f;
            _px -= 10.0f;
            std::cerr << "virt state 1" << std::endl;
        }
        else if (_currentState == 1)
        {
            //_vx += 3.0f;
            _pz -= 10.0f;
            std::cerr << "virt state 2" << std::endl;
        }
        else if (_currentState == 2)
        {
            _px += 10.0f;
            std::cerr << "virt state 3" << std::endl;
        }
        else
        {
            _pz += 10.0f;
            std::cerr << "virt state 4" << std::endl;
        }
        
        std::cerr << "SMController::step: after" << " Pos: " << _px << " " << _py << " " << _pz << std::endl;
    }
    */
    
    if (t1 > t2)
    {
        _currentState = t1%4;
        if (_currentState == 0)
        {
            //_vy += 3.0f;
            _vx -= 10.0f;
            //std::cerr << "virt state 1" << std::endl;
        }
        else if (_currentState == 1)
        {
            //_vx += 3.0f;
            _vz -= 10.0f;
            //std::cerr << "virt state 2" << std::endl;
        }
        else if (_currentState == 2)
        {
            _vx += 10.0f;
            //std::cerr << "virt state 3" << std::endl;
        }
        else
        {
            _vz += 10.0f;
            //std::cerr << "virt state 4" << std::endl;
        }
    }
    
}

std::string SMController::toString()
{
    return "";
}

void SMController::fromString(std::string)
{
    
}

void SMController::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    if (!_initialized)
    {
        std::vector<boost::uuids::uuid> grants = accessPermissions().getPermissionList();
        if (grants.size() == 0)
        {
            std::cerr << "No permissions for SMController !" << std::endl;
        }
        
        _controlledObj = grants[0];
        _initialized = true;
    }
    
    const orpheus::metamodel::PerceptualObject &cobj = img->getObject(_controlledObj);
    _px = cobj.pos.x();
    _py = cobj.pos.y();
    _pz = cobj.pos.z();
    _vx = cobj.lvel.x();
    _vy = cobj.lvel.y();
    _vz = cobj.lvel.z();
    //std::cerr << "virt_xyz: " << _vx << " " << _vy << " " << _vz << std::endl;
}

void SMController::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    const orpheus::metamodel::PerceptualObject &pin = input->getObject(_controlledObj);
    orpheus::metamodel::PerceptualObject &pout = output->accessObject(_controlledObj);
    
    btVector3 currentPos(_px, _py, _pz);
    btVector3 currentVel(_vx, _vy, _vz);
    
    pout.pos += (currentPos-pin.pos);
    pout.lvel += (currentVel-pin.lvel);
}

//-------------------------------------------//

}
}
