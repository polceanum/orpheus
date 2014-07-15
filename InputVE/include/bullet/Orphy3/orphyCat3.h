#ifndef ORPHY_CAT3
#define ORPHY_CAT3

#include "btBulletDynamicsCommon.h"

#include "bullet/Orphy3/agent3.h"

#include "boost/shared_ptr.hpp"
#include <vector>

namespace orpheus
{
namespace perception
{

namespace bullet_orphy3
{
namespace orphy_agents
{

#define CAT_MAX_SPEED 20.0f

class Bird;

class CatCommand
{
public:
	bool forward;
	bool jump;
	int turn;
    long timestamp;
};

class OrphyCat : public Agent
{
public:
    OrphyCat(btDynamicsWorld*);
	virtual ~OrphyCat();
    
    virtual void step(float);
    
    void addBird(boost::shared_ptr<Bird>);
    
    void setCommands(std::vector<CatCommand>);
    bool hasCommands();
	
protected:
    void _propulsion(float);
    void _steer(float, float);
    void _stabilizeUp(float);
    void _jump(bool, float);
    void _eat(float);
	
private:
    std::vector<boost::shared_ptr<Bird> > _birds;
    std::vector<CatCommand> _commands;
    long long _lastTimeFollowedCmd;
	
};

}
}

}
}

#endif
