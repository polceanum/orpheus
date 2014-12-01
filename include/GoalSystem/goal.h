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
    virtual void update(boost::shared_ptr<orpheus::metamodel::MentalImage>) = 0;
    //----------------------------------------------------------------------//
    
    virtual bool isSatisfied();
    virtual void setSatisfied(bool);
	
protected:
    bool _satisfied;
    
private:
	
};

}
}

#endif
