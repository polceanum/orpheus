#ifndef ORPHEUS_SIMULATION_CONTROLLER_H
#define ORPHEUS_SIMULATION_CONTROLLER_H

#include "Models/model.h"
#include "Metamodel/perceptualImage.h"
#include "ValueSpecifications/valueBag.h"

#include <vector>

namespace orpheus
{
namespace simulation_engine
{

class SimulationController
{
public:
	SimulationController();
	virtual ~SimulationController();
    
    void mutateModelParameters(boost::shared_ptr<orpheus::models::Model>, long long);
    
    std::vector<orpheus::value_specifications::ValueBag> getParameterHistory();
    
protected:
    
private:
    //std::vector<std::map<std::string, boost::any> > _parameterHistory;
    std::vector<orpheus::value_specifications::ValueBag> _parameterHistory;
    
};

}
}

#endif
