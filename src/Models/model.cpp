#include "Models/model.h"

#include "Metamodel/mentalImage.h"

namespace orpheus
{
namespace models
{

Model::Model()
{
	
}

Model::~Model()
{
	
}

void Model::learn(boost::shared_ptr<const orpheus::metamodel::MentalImage>, boost::shared_ptr<const orpheus::metamodel::MentalImage>, const orpheus::value_specifications::ValueBag&)
{
    //dummy
    std::cerr << "Model: called learn() on a model which doesn't implement the learn method." << std::endl;
}

double Model::getPredictionError()
{
    //dummy
    std::cerr << "Model: called getPredictionError on a model which does not provide this." << std::endl;

    return 0.0;
}

void Model::saveInternalData()
{
    //dummy
    std::cerr << "Model: called saveInternalData on a model which does not provide this." << std::endl;
}

void Model::loadInternalData()
{
    //dummy
    std::cerr << "Model: called loadInternalData on a model which does not provide this." << std::endl;
}

void Model::reset()
{
    erase();
	initialize();
}

void Model::step(double dt, boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> result)
{
    _virtualTimeBeforeStep = result->getCurrentVirtualTime();
    updateFromImage(input);
    step(dt);
    applyStepToImage(input, result);
}

void Model::initFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    _virtualTimeBeforeStep = img->getCurrentVirtualTime();
    updateFromImage(img);
    //step(0.01);
}

uint32_t Model::_getVirtualTimeBeforeStep()
{
    return _virtualTimeBeforeStep;
}

void Model::setPermissions(ModelPermissions mp)
{
    _permissions = mp;
}

ModelPermissions& Model::accessPermissions()
{
    return _permissions;
}

//std::map<std::string, boost::any>& Model::accessParameters()
orpheus::value_specifications::ValueBag& Model::accessParameters()
{
    return _parameters;
}

const orpheus::value_specifications::ValueBag& Model::getParameters() const
{
    return _parameters;
}

bool Model::hasParameter(std::string param)
{
    return (_parameters.content().find(param) != _parameters.content().end());
}

}
}
