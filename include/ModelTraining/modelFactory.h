#ifndef ORPHEUS_MODELFACTORY
#define ORPHEUS_MODELFACTORY

#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>

#include "Models/model.h"

namespace orpheus
{
namespace model_training
{

//     <<Singleton>>
class ModelFactory
{
public:
	virtual ~ModelFactory();
	
	static boost::shared_ptr<ModelFactory> getInstance();
    
    boost::shared_ptr<orpheus::models::Model> createModel(std::string type);
	
protected:
	
private:
	ModelFactory();
	static boost::shared_ptr<ModelFactory> _instance;
	
    boost::mutex _sessionMutex;
    
    std::map<std::string, void*> _handleMap;
};

}
}

#endif
