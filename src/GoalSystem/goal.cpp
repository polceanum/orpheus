#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _satisfied(false)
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

}
}
