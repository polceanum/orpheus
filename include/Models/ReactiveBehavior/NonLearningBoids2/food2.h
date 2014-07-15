#ifndef FOOD2_MODEL_H
#define FOOD2_MODEL_H

#include "btBulletDynamicsCommon.h"

#include "Models/model.h"

namespace orpheus
{
namespace models
{

namespace reactive_behaviors2
{

class Food : public Model
{
public:
    Food();
	virtual ~Food();
    
    btVector3 getOrigin();
    
    void consume();
    
    //------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
protected:
    virtual void step(float dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output);
	//-------------------------------------------//
	
protected:
    btVector3 _position;
    btQuaternion _rotation;
    btVector3 _linearVelocity;
    btVector3 _angularVelocity;
    
private:
	
};

}

}
}

#endif
