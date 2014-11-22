#include "Models/model.h"

#include "Metamodel/perceptualImage.h"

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

void Model::learn(boost::shared_ptr<const orpheus::metamodel::PerceptualImage>, boost::shared_ptr<const orpheus::metamodel::PerceptualImage>)
{
    //dummy
    std::cerr << "Model: called learn on a model which is not able to learn." << std::endl;
}

float Model::getPredictionError()
{
    //dummy
    std::cerr << "Model: called getPredictionError on a model which does not provide this." << std::endl;

    return 0.0f;
}

void Model::reset()
{
    erase();
	initialize();
}

void Model::step(float dt, boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> result)
{
    _virtualTimeBeforeStep = result->getCurrentVirtualTime();
    updateFromImage(input);
    step(dt);
    applyStepToImage(input, result);
}

void Model::initFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img)
{
    _virtualTimeBeforeStep = img->getCurrentVirtualTime();
    updateFromImage(img);
    step(0.01);
}

long long Model::_getVirtualTimeBeforeStep()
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
