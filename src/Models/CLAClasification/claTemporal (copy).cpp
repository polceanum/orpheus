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
    py_stop();
}

void CLATemporal::initialize()
{
    _pyUser = new PyExternalUser(ModelPythonWrapper::PythonContextManager::getInstance()->getState());
    py_init();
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
    //
}

void CLATemporal::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output)
{
    //
}

void CLATemporal::step(float dt)
{
    
}

void CLATemporal::py_init()
{
    PyExternalUser::Use use(*_pyUser);
    try
    {
        //aquire_py_GIL lock;
        try
        {
            boost::python::object init = boost::python::extract<boost::python::object>(_context["init"]);
            if(init)
            {
                init();
            }
            else
            {
                std::cerr << "Script did not have a hello function!\n";
            }
        }
        catch(const boost::python::error_already_set &e)
        {
            std::cerr << "Exception in script: ";
            ModelPythonWrapper::PythonContextManager::getInstance()->print_py_error();
        }
    }
    catch(const std::exception &e)
    {
        std::cerr << "Exception in script: " << e.what() << "\n";
    }
}

void CLATemporal::py_stop()
{
    PyExternalUser::Use use(*_pyUser);
    try
    {
        //aquire_py_GIL lock;
        try
        {
            boost::python::object stop = boost::python::extract<boost::python::object>(_context["stop"]);
            if(stop)
            {
                stop();
            }
            else
            {
                std::cerr << "Script did not have a hello function!\n";
            }
        }
        catch(const boost::python::error_already_set &e)
        {
            std::cerr << "Exception in script: ";
            ModelPythonWrapper::PythonContextManager::getInstance()->print_py_error();
        }
    }
    catch(const std::exception &e)
    {
        std::cerr << "Exception in script: " << e.what() << "\n";
    }
}

}
}
