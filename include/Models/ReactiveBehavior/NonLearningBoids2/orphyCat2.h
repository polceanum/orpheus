#ifndef ORPHY_CAT2_MODEL_H
#define ORPHY_CAT2_MODEL_H

#include "btBulletDynamicsCommon.h"

#include "Models/ReactiveBehavior/NonLearningBoids2/agent2.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

#define CAT_MAX_SPEED 20.0f

class OrphyCat : public Agent
{
public:
    OrphyCat();
	virtual ~OrphyCat();
    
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
    void _stabilizeUp(float);
    void _jump(bool, float);
    void _eat(float);
	
private:
    std::vector<boost::uuids::uuid> _birdsIds;
    std::vector<btVector3> _birdsPositions;
    std::vector<boost::uuids::uuid> _eatenFood;
	
};

}

}
}

#endif
