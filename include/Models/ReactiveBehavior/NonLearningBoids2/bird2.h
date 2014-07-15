#ifndef BIRD2_MODEL_H
#define BIRD2_MODEL_H

#include "btBulletDynamicsCommon.h"

#include "Models/ReactiveBehavior/NonLearningBoids2/agent2.h"
#include "Models/ReactiveBehavior/NonLearningBoids2/food2.h"
#include "Models/ReactiveBehavior/NonLearningBoids2/visionTest2.h"

#include "boost/shared_ptr.hpp"
#include <vector>

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

#define BIRD2_MAX_SPEED 30.0f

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
    void _sight(float);
    void _propulsion(float);
    void _steer(float, float);
    void _holdAltitude(float);
    void _stabilizeRoll(float);
    void _avoid(btVector3, float, float);
    void _goTo(btVector3, float);
	
private:
    float _altitude;
    std::vector<boost::uuids::uuid> _idsToAvoid;
    std::vector<btVector3> _birdsToAvoid;
    std::vector<boost::uuids::uuid> _runAwayIds;
    std::vector<btVector3> _runAwayLocations;
    std::vector<boost::uuids::uuid> _foodIds;
    std::vector<btVector3> _foodLocations;
    std::vector<boost::uuids::uuid> _eatenFood;
    
    boost::shared_ptr<VisionTest> _visionTest;
    bool _useSight;
    bool _need;
	
};

}

}
}

#endif
