#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _satisfaction(0.0), _satisfactionThreshold(0.99), _abortSimulation(false)
{
	
}

Goal::~Goal()
{
	
}

bool Goal::isSatisfied() const
{
    return (_satisfaction > _satisfactionThreshold);
}

void Goal::setSatisfactionThreshold(double t)
{
    _satisfactionThreshold = t;
}

void Goal::setSatisfaction(double s)
{
    _satisfaction = s;
}

double Goal::getSatisfaction() const
{
    return _satisfaction;
}

bool Goal::requestsAbortSimulation() const
{
    return _abortSimulation;
}

}
}
