#ifndef ORPHEUS_GOAL_H
#define ORPHEUS_GOAL_H

#include "Metamodel/perceptualImage.h"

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
	
    virtual void update(boost::shared_ptr<orpheus::metamodel::PerceptualImage>);
    virtual bool isSatisfied();
    virtual void setSatisfied(bool);
    
    //test
    //virtual int getSatisfaction();
	
protected:
    bool _satisfied;
	//int _satisfaction; //test
    
private:
	
};

}
}

#endif
