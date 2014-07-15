#ifndef BIRD2
#define BIRD2

#include "btBulletDynamicsCommon.h"

#include "bullet/Orphy2/agent2.h"
#include "bullet/Orphy2/food2.h"
#include "bullet/Orphy2/orphyCat2.h"

#include "boost/shared_ptr.hpp"
#include <vector>

namespace orpheus
{
namespace perception
{

namespace bullet_orphy2
{
namespace orphy_agents
{

#define BIRD2_MAX_SPEED 30.0f

class Bird : public Agent
{
public:
	Bird(btDynamicsWorld*);
	virtual ~Bird();
    
    virtual void step(float);
    
    void addAvoid(btVector3);
    void addRunAway(boost::shared_ptr<OrphyCat>);
    void addFoodLocation(boost::shared_ptr<Food>);
    
    void consume();
    
protected:
    void _sight(float);
    void _propulsion(float);
    void _steer(float, float);
    void _holdAltitude(float);
    void _stabilizeRoll(float);
    void _avoid(btVector3, float, float);
    void _goTo(btVector3, float);
	
private:
    float _altitude;
    bool _dead;
    std::vector<boost::shared_ptr<OrphyCat> > _toRunAwayFrom;
    std::vector<btVector3> _toAvoid;
    std::vector<boost::shared_ptr<Food> > _foodLocations;
	bool _useSight;
};

}
}

}
}

#endif
