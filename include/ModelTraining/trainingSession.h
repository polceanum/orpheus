#ifndef ORPHEUS_TRAINING_SESSION_H
#define ORPHEUS_TRAINING_SESSION_H

#include "Metamodel/perceptualImage.h"
#include "Models/model.h"
#include <string>
#include <boost/thread.hpp>
#include <boost/enable_shared_from_this.hpp>

namespace orpheus
{
namespace model_training
{

class TrainingSession : public boost::enable_shared_from_this<TrainingSession>
{
public:
	TrainingSession();
	virtual ~TrainingSession();
	
	virtual void start();
	virtual void stop();
	virtual void destroy();
    
    void addModel(boost::shared_ptr<orpheus::models::Model>);
    
    std::vector<boost::shared_ptr<orpheus::models::Model> > getModelSet();
    
    void addEvidence(boost::shared_ptr<orpheus::metamodel::PerceptualImage>);
    
    virtual void setStepSize(float);
    
    virtual bool isRunning(); //whether or not the thread is working
    
    float getCurrentError();
    
    void setId(boost::uuids::uuid);
    boost::uuids::uuid getId();
    
protected:
    
    boost::uuids::uuid _sessionId; //unique simulation identifier
    
    virtual void worker(); //method that gets sent to the thread. all logic in here

	//main-only variables
	boost::shared_ptr<boost::thread> _thread;
	
	//cross-thread variables
	bool _working;
	boost::mutex _mutex;
    float _stepSize;
    std::vector<boost::shared_ptr<orpheus::metamodel::PerceptualImage> > _evidenceQueue;
    float _currentError;
	
	//thread-only variables
	std::vector<boost::shared_ptr<orpheus::models::Model> > _models;
    bool _modelsInitalized;
    
private:
	
};

}
}

#endif
