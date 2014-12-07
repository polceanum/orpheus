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
	SimulationController(std::string tag, boost::shared_ptr<orpheus::models::Model> target);
	virtual ~SimulationController();
    
    std::string getTag() const;
    
    void mutateModelParameters(boost::shared_ptr<const orpheus::metamodel::MentalImage>, bool actionsAllowed);
    
    std::vector<orpheus::value_specifications::ValueBag> getParameterHistory();
    
    void transferParameterHistory(std::vector<orpheus::value_specifications::ValueBag>, long long startTime);
    
    //------------------------------------------------------------------------------//
    //return true if history should be kept for the current model
    //i.e. true = keep mutation history -- false = don't keep history -- History is required to replay actions in the real world !
    virtual bool mutateParameterHook(boost::shared_ptr<const orpheus::metamodel::MentalImage>) = 0; //called by the mutateModelParameters in each simulation
    //------------------------------------------------------------------------------//
    
protected:
    boost::shared_ptr<orpheus::models::Model> _targetModel;
    
private:
    std::string _tag;
    std::vector<orpheus::value_specifications::ValueBag> _parameterHistory;
    std::vector<orpheus::value_specifications::ValueBag> _transferredParameterHistory; //actions transferred from previous simulation which are still happening
    
};

}
}

#endif
