#ifndef KRLSCONTROLLER_H
#define KRLSCONTROLLER_H

#include "Models/model.h"

#include <dlib/svm.h>
#include <btBulletDynamicsCommon.h>

namespace orpheus
{
namespace models
{

class KRLSController : public Model
{
public:
    KRLSController();
    virtual ~KRLSController();
    
    //------Model interface implementation ------//
public:
    virtual void learn(boost::shared_ptr<const orpheus::metamodel::PerceptualImage>, boost::shared_ptr<const orpheus::metamodel::PerceptualImage>);
    virtual float getPredictionError();
    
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
    dlib::krls<dlib::radial_basis_kernel<dlib::matrix<double,3,1> > > _krlsObject;
    btVector3 _state;
    
    //experimental, should be higher in the class hierarchy
    std::vector<float> _realHistory;
    std::vector<float> _predictionHistory;
};

}
}

#endif
