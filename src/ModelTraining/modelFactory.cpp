#include "ModelTraining/modelFactory.h"

#include <dlfcn.h>

#include "Models/Physics/bulletSimulation.h"
//#include "Models/KRLS/krls.h"

namespace orpheus
{
namespace model_training
{

boost::shared_ptr<ModelFactory> ModelFactory::_instance;

ModelFactory::ModelFactory() //private
{
    
}

ModelFactory::~ModelFactory()
{
    //close plugins
    std::map<std::string, void*>::iterator iter;
    for (iter = _handleMap.begin(); iter != _handleMap.end(); ++iter)
    {
       dlclose(iter->second);
    }
    _handleMap.clear();
}

boost::shared_ptr<ModelFactory> ModelFactory::getInstance()
{
	if (!_instance)
	{
		_instance = boost::shared_ptr<ModelFactory>(new ModelFactory());
	}
	
	return _instance;
}

boost::shared_ptr<orpheus::models::Model> ModelFactory::createModel(std::string type)
{
    //verify if model is implemented in ORPHEUS (native models)
    if (type == "BulletPhysics")
    {
        return boost::shared_ptr<orpheus::models::Model>(new orpheus::models::BulletSimulation());
    }
    //else if (type == "KRLS")
    //{
    //    return boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    //}
    
    //check if we have a dynamic library with this name -- no ? then try to load it
    if (_handleMap.find(type) == _handleMap.end())
    {
        //try to load dynamic library with this name
        std::string libName = "./lib" + type + ".so";
        
        void *handle=dlopen(libName.c_str(),RTLD_LAZY);
        if(handle)
        {
            _handleMap[type] = handle;
        }
        else
        {
            std::cerr << "Failed to load lib" << type << ".so ! Reason: " << dlerror() << std::endl;
        }
    }
    
    //check if we have a dynamic library with this name -- yes ? use it !
    if (_handleMap.find(type) != _handleMap.end())
    {
        //found handle ! time to create and deliver the object
        void *sym=dlsym(_handleMap[type],"createObject");
        if(sym)
        {
            orpheus::models::Model *(*fnct)();
            fnct=reinterpret_cast<orpheus::models::Model *(*)()>(sym);
            return boost::shared_ptr<orpheus::models::Model>(fnct());
        }
        else
        {
            std::cerr << "Failed to create instance of " << type << " ! Reason: " << dlerror() << std::endl;
        }
    }
    
    return boost::shared_ptr<orpheus::models::Model>(); //null
}

}
}
