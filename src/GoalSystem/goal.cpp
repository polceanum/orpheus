#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _satisfaction(0.0f), _satisfactionThreshold(0.99f), _abortSimulation(false)
{
	
}

Goal::~Goal()
{
	
}

bool Goal::isSatisfied()
{
    return (_satisfaction > _satisfactionThreshold);
}

void Goal::setSatisfactionThreshold(float t)
{
    _satisfactionThreshold = t;
}

void Goal::setSatisfaction(float s)
{
    _satisfaction = s;
}

float Goal::getSatisfaction()
{
    return _satisfaction;
}

bool Goal::requestsAbortSimulation()
{
    return _abortSimulation;
}

}
}
