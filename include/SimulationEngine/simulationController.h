#ifndef ORPHEUS_SIMULATION_CONTROLLER_H
#define ORPHEUS_SIMULATION_CONTROLLER_H

#include "Models/model.h"
#include "Metamodel/mentalImage.h"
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
    
    void mutateModelParameters(boost::shared_ptr<orpheus::models::Model>, boost::shared_ptr<const orpheus::metamodel::MentalImage>);
    
    //------------------------------------------------------------------------------//
    //return true if history should be kept for the current model
    //i.e. true = keep mutation history -- false = don't keep history -- History is required to replay actions in the real world !
    virtual bool mutateParameterHook(boost::shared_ptr<orpheus::models::Model>, boost::shared_ptr<const orpheus::metamodel::MentalImage>) = 0; //called by the mutateModelParameters in each simulation
    //------------------------------------------------------------------------------//
    
    std::vector<orpheus::value_specifications::ValueBag> getParameterHistory();
    
protected:
    
private:
    //std::vector<std::map<std::string, boost::any> > _parameterHistory;
    std::vector<orpheus::value_specifications::ValueBag> _parameterHistory;
    
};

}
}

#endif
