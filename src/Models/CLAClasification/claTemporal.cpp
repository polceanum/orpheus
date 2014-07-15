#include "Models/CLATemporal/claTemporal.h"

#include "boost/uuid/uuid_io.hpp"
#include "BulletCollision/NarrowPhaseCollision/btRaycastCallback.h"

namespace orpheus
{
namespace models
{

CLATemporal::CLATemporal()
{
    _context = ModelPythonWrapper::PythonContextManager::getInstance()->createContextFromFile("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/embedded.py");
}

CLATemporal::~CLATemporal()
{
    py_call("stop");
}

void CLATemporal::learn(boost::shared_ptr<orpheus::metamodel::PerceptualImage> img)
{
    updateFromImage(img);
    step(0.0f);
}

void CLATemporal::initialize()
{
    _pyUser = new PyExternalUser(ModelPythonWrapper::PythonContextManager::getInstance()->getState());
    py_call("init");
    
    
    //boost::posix_time::ptime t1 = boost::posix_time::microsec_clock::local_time();
    
    while (py_rcall<int>("isReady") == 0) //wait to finish
    {
        boost::this_thread::sleep(boost::posix_time::milliseconds(10));
    }
    
    //boost::posix_time::ptime t2 = boost::posix_time::microsec_clock::local_time();
    
    //boost::posix_time::time_duration msdiff = t2 - t1;
    //std::cerr << "real time to init: " << msdiff.total_milliseconds()/1000.0f << std::endl;
    
}

void CLATemporal::erase()
{
    
}

void CLATemporal::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //m_dynamicsWorld->setGravity(btVector3(0,boost::any_cast<float>(params["gravity"]),0));
}

boost::shared_ptr<Model> CLATemporal::copy()
{
    boost::shared_ptr<Model> copy = boost::shared_ptr<Model>(new CLATemporal());
    copy->accessParameters() = accessParameters().copy();
    return copy;
}

void CLATemporal::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    std::vector<boost::uuids::uuid> grants = accessPermissions().getPermissionList();
    if (grants.size() == 0)
    {
        std::cerr << "No permissions for SMController !" << std::endl;
    }
    
    _controlledObj = grants[0];
    
    const orpheus::metamodel::PerceptualObject &cobj = img->getObject(_controlledObj);
    _px = cobj.pos.x();
    _py = cobj.pos.y();
    _pz = cobj.pos.z();
    _vx = cobj.lvel.x();
    _vy = cobj.lvel.y();
    _vz = cobj.lvel.z();
}

void CLATemporal::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    //float result = py_rcall<float>("getStepResult");
    
    //std::cerr << "Result: " << result << std::endl;
}

void CLATemporal::step(float dt)
{
    std::map<std::string, float> toSend;
    toSend["vx"] = _vx;
    toSend["vy"] = _vy;
    toSend["vz"] = _vz;
    
    py_call("step", boost::ref(toSend));
    
    while (py_rcall<int>("isReady") == 0) //wait to finish
    {
        boost::this_thread::sleep(boost::posix_time::milliseconds(10));
    }
    
    float result = py_rcall<float>("getStepResult");
    
    std::cerr << "Result: " << result << std::endl;
}

}
}
