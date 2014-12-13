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
    virtual void setSatisfactionThreshold(double);
    virtual void setSatisfaction(double);
    virtual double getSatisfaction();
    
    virtual bool requestsAbortSimulation();
    
	
protected:
    double _satisfaction;
    double _satisfactionThreshold;
    
    bool _abortSimulation;
    
private:
	
};

}
}

#endif
