#ifndef BIRD
#define BIRD

#include "btBulletDynamicsCommon.h"

#include "bullet/Orphy/agent.h"
#include "bullet/Orphy/food.h"
#include "bullet/Orphy/orphyCat.h"

#include "boost/shared_ptr.hpp"
#include <vector>

namespace orpheus
{
namespace perception
{

namespace bullet_orphy
{
namespace orphy_agents
{

#define BIRD_MAX_SPEED 30.0f

class Bird : public Agent
{
public:
	Bird(btDynamicsWorld*);
	virtual ~Bird();
    
    virtual void step(float);
    
    void addAvoidBird(boost::shared_ptr<Bird>);
    void addRunAway(boost::shared_ptr<OrphyCat>);
    void addFoodLocation(boost::shared_ptr<Food>);
    
    void consume();
    
protected:
    void _propulsion(float);
    void _steer(float, float);
    void _holdAltitude(float);
    void _stabilizeRoll(float);
	
private:
    float _altitude;
    bool _dead;
    std::vector<boost::shared_ptr<OrphyCat> > _toRunAwayFrom;
    std::vector<boost::shared_ptr<Bird> > _birdsToAvoid;
    std::vector<boost::shared_ptr<Food> > _foodLocations;
	
};

}
}

}
}

#endif
