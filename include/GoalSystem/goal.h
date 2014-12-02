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
    virtual void setSatisfied(bool);
    virtual bool stopSimulationIfSatisfied();
    virtual void setStopSimulationIfSatisfied(bool);
	
protected:
    bool _satisfied;
    bool _stopIfSatisfied;
    
private:
	
};

}
}

#endif
