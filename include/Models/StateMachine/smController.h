#ifndef STATEMACHINE_CONTROLLER_H
#define STATEMACHINE_CONTROLLER_H

#include "Models/model.h"

namespace orpheus
{
namespace models
{

class SMController : public Model
{
public:
    SMController();
    virtual ~SMController();
    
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
    
public:
    virtual std::string toString(); //deprecated
	virtual void fromString(std::string); //deprecated
    
private:
    int _currentState;
    float _px, _py, _pz;
    float _vx, _vy, _vz;
    bool _initialized;
    boost::uuids::uuid _controlledObj;
};

}
}

#endif
