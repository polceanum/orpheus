#ifndef CLA_TEMPORAL_H
#define CLA_TEMPORAL_H

#include "Models/modelPythonWrapper.h"
#include "boost/thread.hpp"

namespace orpheus
{
namespace models
{

class CLATemporal : public ModelPythonWrapper
{
public:
    CLATemporal();
    virtual ~CLATemporal();
    
    //------Model interface implementation ------//
public:
    virtual void learn(boost::shared_ptr<const orpheus::metamodel::PerceptualImage>, boost::shared_ptr<const orpheus::metamodel::PerceptualImage>);
    
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy();
    
protected:
    virtual void step(float dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::PerceptualImage> input, boost::shared_ptr<orpheus::metamodel::PerceptualImage> output);
	//-------------------------------------------//
    
private:
    float _vx, _vy, _vz;
    
    boost::uuids::uuid _controlledObj;
    
    //for copies
    bool _shouldLoadFromFile;
    std::string _parentLocation;
};

}
}

#endif
