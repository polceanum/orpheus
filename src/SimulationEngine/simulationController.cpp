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

void SimulationController::mutateModelParameters(boost::shared_ptr<orpheus::models::Model> model, boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    if (mutateParameterHook(model, img))
    {
        orpheus::value_specifications::ValueBag params = model->accessParameters().copy();
        params.content()["realtimestamp"] = orpheus::value_specifications::ValueSpecification::LongLong(img->getCurrentVirtualTime());
        
        _parameterHistory.push_back(params);
    }
}

std::vector<orpheus::value_specifications::ValueBag> SimulationController::getParameterHistory()
{
    return _parameterHistory;
}

}
}
