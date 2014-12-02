#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _satisfied(false), _stopIfSatisfied(false)
{
	
}

Goal::~Goal()
{
	
}

bool Goal::isSatisfied()
{
    return _satisfied;
}

void Goal::setSatisfied(bool s)
{
    _satisfied = s;
}

bool Goal::stopSimulationIfSatisfied()
{
    return _stopIfSatisfied;
}

void Goal::setStopSimulationIfSatisfied(bool s)
{
    _stopIfSatisfied = s;
}

}
}
