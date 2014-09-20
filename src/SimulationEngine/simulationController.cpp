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
    if (model->hasParameter("forward"))
    {
        //std::cerr << "In SimulationController ... just testing action" << std::endl;
        
        float rnd;
        
        rnd = ((float)rand()/RAND_MAX);
        
        if (rnd < 0.1f)
        {
            model->accessParameters().content()["forward"] = orpheus::value_specifications::ValueSpecification::Bool(true);
        }
        else if (rnd < 0.2f)
        {
            model->accessParameters().content()["forward"] = orpheus::value_specifications::ValueSpecification::Bool(false);
        }
        else if (rnd < 0.3f)
        {
            model->accessParameters().content()["jump"] = orpheus::value_specifications::ValueSpecification::Bool(true);
        }
        else if (rnd < 0.4f)
        {
            model->accessParameters().content()["jump"] = orpheus::value_specifications::ValueSpecification::Bool(false);
        }
        else if (rnd < 0.5f)
        {
            model->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(-1);
        }
        else if (rnd < 0.6f)
        {
            model->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(0);
        }
        else if (rnd < 0.7f)
        {
            model->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(1);
        }
        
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
