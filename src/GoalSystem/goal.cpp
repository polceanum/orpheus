#include "GoalSystem/goal.h"

namespace orpheus
{
namespace goal_system
{

Goal::Goal() : _satisfied(false)/*, _satisfaction(0)*/
{
	
}

Goal::~Goal()
{
	
}

void Goal::update(boost::shared_ptr<orpheus::metamodel::PerceptualImage> img)
{
    //Cat test: test if bird is eaten !
    //std::cerr << img->size() << std::endl;
    
    //if (img->size() < 16) //32)//13)
    if (img->size() < 3)
    {
        std::cerr << "Satisfaction !" << std::endl;
        _satisfied = true;
        
        //_satisfaction = 16-img->size();
    }
    
    
    /*
    //test defend perimeter ! ... failed
    int sat = 0;
    for (int i=0; i<img->size(); ++i)
    {
        if (img->getObject(i).sh == "CAPSULEZ")
        {
            if (img->getObject(i).pos.length() > 10)
            {
                sat++;
            }
        }
    }
    
    if (sat > 0)
    {
        //std::cerr << "Satisfaction !" << std::endl;
        //_satisfied = true;
        _satisfaction = sat;
    }
    */
}

bool Goal::isSatisfied()
{
    return _satisfied;
}

void Goal::setSatisfied(bool s)
{
    _satisfied = s;
}
/*
int Goal::getSatisfaction()
{
    return _satisfaction;
}
*/
}
}
