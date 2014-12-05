#ifndef ORPHEUS_GOAL_H
#define ORPHEUS_GOAL_H

#include "Metamodel/mentalImage.h"

#include <string>

namespace orpheus
{
namespace goal_system
{

class Goal
{
public:
	Goal();
	virtual ~Goal();
	
    //----------------------------------------------------------------------//
    virtual void update(boost::shared_ptr<const orpheus::metamodel::MentalImage>) = 0;
    //----------------------------------------------------------------------//
    
    virtual bool isSatisfied();
    virtual void setSatisfactionThreshold(float);
    virtual void setSatisfaction(float);
    virtual float getSatisfaction();
    
    virtual bool requestsAbortSimulation();
    
	
protected:
    float _satisfaction;
    float _satisfactionThreshold;
    
    bool _abortSimulation;
    
private:
	
};

}
}

#endif
