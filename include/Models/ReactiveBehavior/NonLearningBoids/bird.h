#ifndef BIRD_MODEL_H
#define BIRD_MODEL_H

#include "btBulletDynamicsCommon.h"

#include "Models/ReactiveBehavior/NonLearningBoids/agent.h"
#include "Models/ReactiveBehavior/NonLearningBoids/food.h"

#include "boost/shared_ptr.hpp"
#include <vector>

namespace orpheus
{
namespace models
{

namespace reactive_behaviors
{

#define BIRD_MAX_SPEED 30.0f

class Bird : public Agent
{
public:
	Bird();
	virtual ~Bird();
    
    //------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy();
    
protected:
    virtual void step(float dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output);
	//-------------------------------------------//
    
protected:
    void _propulsion(float);
    void _steer(float, float);
    void _holdAltitude(float);
    void _stabilizeRoll(float);
	
private:
    float _altitude;
    std::vector<boost::uuids::uuid> _idsToAvoid;
    std::vector<btVector3> _birdsToAvoid;
    std::vector<boost::uuids::uuid> _runAwayIds;
    std::vector<btVector3> _runAwayLocations;
    std::vector<boost::uuids::uuid> _foodIds;
    std::vector<btVector3> _foodLocations;
    std::vector<boost::uuids::uuid> _eatenFood;
	
};

}

}
}

#endif
