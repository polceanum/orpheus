#ifndef CATCHGOAL_H
#define CATCHGOAL_H

#include "Metamodel/mentalImage.h"
#include "GoalSystem/goal.h"

#include <string>

namespace orpheus
{
namespace goal_system
{

class CatchGoal : public Goal
{
public:
	CatchGoal();
	virtual ~CatchGoal();
	
    //----------------------------------------------------------------------//
    virtual void update(boost::shared_ptr<const orpheus::metamodel::MentalImage>);
    //----------------------------------------------------------------------//
    
};

}
}

#endif
