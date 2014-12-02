#include "SimulationEngine/simulationController.h"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace simulation_engine
{

SimulationController::SimulationController()
{
    
}

SimulationController::~SimulationController()
{
    
}

void SimulationController::mutateModelParameters(boost::shared_ptr<orpheus::models::Model> model, long long realTime)
{
    if (mutateParameterHook(model, realTime))
    {
        orpheus::value_specifications::ValueBag params = model->accessParameters().copy();
        params.content()["realtimestamp"] = orpheus::value_specifications::ValueSpecification::LongLong(realTime);
        
        _parameterHistory.push_back(params);
    }
}

std::vector<orpheus::value_specifications::ValueBag> SimulationController::getParameterHistory()
{
    return _parameterHistory;
}

}
}
