#include "Models/CLATemporal/claTemporal.h"

#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/random_generator.hpp>
#include "BulletCollision/NarrowPhaseCollision/btRaycastCallback.h"
#include "ValueSpecifications/valueSpecification.h"
#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace models
{

CLATemporal::CLATemporal()
{
    _shouldLoadFromFile = false;
    boost::uuids::uuid loc = boost::uuids::random_generator()();
    _parentLocation = boost::lexical_cast<std::string>(loc);
    
    _context = ModelPythonWrapper::PythonContextManager::getInstance()->createContextFromFile("/home/mihai/Work/ORPHEUS/ORPHEUS/src/Models/CLATemporal/embedded.py");
    
    //create parameters
    orpheus::value_specifications::ValueBag &params = accessParameters();
    params.content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vx"); //default
}

CLATemporal::~CLATemporal()
{
    py_call("stop");
}

void CLATemporal::learn(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<const orpheus::metamodel::PerceptualImage> expected)
{
    const orpheus::metamodel::PerceptualObject &iobj = input->getObject(2);
    const orpheus::metamodel::PerceptualObject &eobj = expected->getObject(2);
    float vx = iobj.lvel.x();
    float vy = iobj.lvel.y();
    float vz = iobj.lvel.z();
    
    if (vx < -100.0f) vx = -100.0f;
    if (vx >  100.0f) vx =  100.0f;
    if (vy < -100.0f) vy = -100.0f;
    if (vy >  100.0f) vy =  100.0f;
    if (vz < -100.0f) vz = -100.0f;
    if (vz >  100.0f) vz =  100.0f;
    
    float resultField = 0.0f;
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    if (params.content()["resultField"]->asString() == "vx")
    {
        resultField = eobj.lvel.x();
    }
    else if (params.content()["resultField"]->asString() == "vy")
    {
        resultField = eobj.lvel.y();
    }
    else if (params.content()["resultField"]->asString() == "vz")
    {
        resultField = eobj.lvel.z();
    }
    
    std::map<std::string, float> toSend;
    toSend["field0"] = vx;
    toSend["field1"] = vy;
    toSend["field2"] = vz;
    toSend["result"] = resultField;
    
    py_call("step", toSend);
    
    while (py_rcall<int>("isReady") == 0) //wait to finish
    {
        boost::this_thread::sleep(boost::posix_time::milliseconds(5));
    }
    
    float result = py_rcall<float>("getStepResult");
    
    //std::cerr << ((fabs(result - vx)<0.2)?"OK | ":"-- | ") << "Error=" << fabs(result - vx) << "\t\tResult: " << result << " (reality: " << vx << ") <<<" << std::endl;
    
    //std::cerr << params.content()["resultField"]->asString() << " error: " << fabs(result-resultField) << std::endl;
    
    std::cerr << params.content()["resultField"]->asString() << "\t\tError=" << fabs(result - resultField) << "\t\tResult: " << result << " (reality: " << resultField << ") <<<" << std::endl;
    
    boost::uuids::uuid loc = boost::uuids::random_generator()();
    _parentLocation = boost::lexical_cast<std::string>(loc);
}

void CLATemporal::initialize()
{
    _pyUser = new PyExternalUser(ModelPythonWrapper::PythonContextManager::getInstance()->getState());
    
    if (_shouldLoadFromFile)
    {
        std::map<std::string, std::string> args;
        args["location"] = _parentLocation;
        
        py_call("loadFromFile", args);
        
        _shouldLoadFromFile = false;
    }
    else
    {
        py_call("init"); //ordinary initialization
    }
    
    boost::posix_time::ptime t1 = boost::posix_time::microsec_clock::local_time();
    
    while (py_rcall<int>("isReady") == 0) //wait to finish
    {
        boost::this_thread::sleep(boost::posix_time::milliseconds(5));
    }
    
    boost::posix_time::ptime t2 = boost::posix_time::microsec_clock::local_time();
    
    boost::posix_time::time_duration msdiff = t2 - t1;
    std::cerr << "real time to init: " << msdiff.total_milliseconds()/1000.0f << std::endl;
    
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
    boost::shared_ptr<CLATemporal> copy = boost::shared_ptr<CLATemporal>(new CLATemporal());
    
    copy->accessParameters() = accessParameters().copy();
    
    std::map<std::string, std::string> args;
    args["location"] = _parentLocation;
    py_call("saveToFile", args);
    
    copy->_shouldLoadFromFile = true;
    copy->_parentLocation = _parentLocation;
    
    return copy;
}

void CLATemporal::updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    /*
    std::vector<boost::uuids::uuid> grants = accessPermissions().getPermissionList();
    if (grants.size() == 0)
    {
        std::cerr << "No permissions for SMController !" << std::endl;
    }
    */
    
    //_controlledObj = grants[1];
    
    //const orpheus::metamodel::PerceptualObject &cobj = img->getObject(_controlledObj);
    
    const orpheus::metamodel::PerceptualObject &cobj = img->getObject(2);
    _vx = cobj.lvel.x();
    _vy = cobj.lvel.y();
    _vz = cobj.lvel.z();
    
    if (_vx < -100.0f) _vx = -100.0f;
    if (_vx >  100.0f) _vx =  100.0f;
    if (_vy < -100.0f) _vy = -100.0f;
    if (_vy >  100.0f) _vy =  100.0f;
    if (_vz < -100.0f) _vz = -100.0f;
    if (_vz >  100.0f) _vz =  100.0f;
}

void CLATemporal::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    float result = py_rcall<float>("getStepResult");
    
    const orpheus::metamodel::PerceptualObject &iobj = input->getObject(2);
    orpheus::metamodel::PerceptualObject &oobj = output->accessObject(2);
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    if (params.content()["resultField"]->asString() == "vx")
    {
        oobj.lvel.setX(oobj.lvel.x() + result-iobj.lvel.x());
    }
    else if (params.content()["resultField"]->asString() == "vy")
    {
        oobj.lvel.setY(oobj.lvel.y() + result-iobj.lvel.y());
    }
    else if (params.content()["resultField"]->asString() == "vz")
    {
        oobj.lvel.setZ(oobj.lvel.z() + result-iobj.lvel.z());
    }
    
    //std::cerr << params.content()["resultField"]->asString() << ": " << result << std::endl;
}

void CLATemporal::step(float dt)
{
    py_call("disableLearning");
    
    std::map<std::string, float> toSend;
    toSend["field0"] = _vx;
    toSend["field1"] = _vy;
    toSend["field2"] = _vz;
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    if (params.content()["resultField"]->asString() == "vx")
    {
        toSend["result"] = _vx;
    }
    else if (params.content()["resultField"]->asString() == "vy")
    {
        toSend["result"] = _vy;
    }
    else if (params.content()["resultField"]->asString() == "vz")
    {
        toSend["result"] = _vz;
    }
    
    py_call("step", toSend);
    
    while (py_rcall<int>("isReady") == 0) //wait to finish
    {
        boost::this_thread::sleep(boost::posix_time::milliseconds(5));
    }
    
    py_call("enableLearning");
}

}
}
