#include "bullet/Orphy3/catchGoal.h"

namespace orpheus
{
namespace goal_system
{

CatchGoal::CatchGoal() : Goal()
{
    
}

CatchGoal::~CatchGoal()
{
    
}

void CatchGoal::update(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    //Cat test: test if bird is eaten !
    //std::cerr << img->size() << std::endl;
    
    //if (img->size() < 16) //32)//13)
    if (img->size() < 3)
    {
        std::cerr << "Satisfaction !" << std::endl;
        _satisfaction = 1.0f;
        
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

}
}
