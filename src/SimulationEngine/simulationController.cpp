#include "SimulationEngine/simulationController.h"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace simulation_engine
{

SimulationController::SimulationController(std::string tag, boost::shared_ptr<orpheus::models::Model> target) : _tag(tag), _targetModel(target)
{
    
}

SimulationController::~SimulationController()
{
    
}

std::string SimulationController::getTag() const
{
    return _tag;
}

void SimulationController::mutateModelParameters(boost::shared_ptr<const orpheus::metamodel::MentalImage> img, bool actionsAllowed)
{
    if (actionsAllowed)
    {
        if (mutateParameterHook(img))
        {
            orpheus::value_specifications::ValueBag params = _targetModel->accessParameters().copy();
            params.content()["realtimestamp"] = orpheus::value_specifications::ValueSpecification::LongLong(img->getCurrentVirtualTime());
            
            _parameterHistory.push_back(params);
        }
    }
    else
    {
        while (_transferredParameterHistory.size() > 0 && _transferredParameterHistory[0].content()["realtimestamp"]->asLongLong() <= img->getCurrentVirtualTime())
        {
            orpheus::value_specifications::ValueBag& params = _targetModel->accessParameters();
            params = _transferredParameterHistory[0].copy();
            _transferredParameterHistory.erase(_transferredParameterHistory.begin());
        }
    }
}

std::vector<orpheus::value_specifications::ValueBag> SimulationController::getParameterHistory()
{
    return _parameterHistory;
}

void SimulationController::transferParameterHistory(std::vector<orpheus::value_specifications::ValueBag> hist, long long startTime)
{
    _transferredParameterHistory.clear();
    for (int i=0; i<hist.size(); ++i)
    {
        if (hist[i].content()["realtimestamp"]->asLongLong() >= startTime)
        {
            _transferredParameterHistory.push_back(hist[i].copy());
        }
    }
}

}
}
