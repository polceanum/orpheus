#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _stopIfSatisfied(false), _satisfaction(0.0f), _satisfactionThresholdToStop(0.99f)
{
	
}

Goal::~Goal()
{
	
}

bool Goal::isSatisfied()
{
    return (_satisfaction > 0.99f); //default level, can be overriden
}

void Goal::setSatisfaction(float s)
{
    _satisfaction = s;
}

float Goal::getSatisfaction()
{
    return _satisfaction;
}

bool Goal::stopSimulationIfSatisfiedOverThreshold()
{
    return (_stopIfSatisfied && (_satisfaction >= _satisfactionThresholdToStop));
}

void Goal::setStopSimulationIfSatisfied(bool s)
{
    _stopIfSatisfied = s;
}

void Goal::setSatisfactionThresholdToStop(float t)
{
    _satisfactionThresholdToStop = t;
}

}
}
