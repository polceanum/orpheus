#ifndef ORPHEUS_SIMULATION_LOCAL_H
#define ORPHEUS_SIMULATION_LOCAL_H

#include "SimulationEngine/simulation.h"
#include "Models/model.h"
#include "Metamodel/mentalImage.h"

#include <boost/thread/thread.hpp>
#include <boost/enable_shared_from_this.hpp>
#include <vector>

namespace orpheus
{
namespace simulation_engine
{

class SimulationLocal : public boost::enable_shared_from_this<SimulationLocal>, public Simulation
{
public:
    SimulationLocal(boost::shared_ptr<orpheus::metamodel::MentalImage>); //create from perceptual image
	virtual ~SimulationLocal();
	
    //------------------------------------------------------------------//
	virtual void start();
	virtual void stop();
	virtual void destroy();
	
    virtual void setMaxRunTime(double); //seconds
    virtual double getMaxRunTime();
    virtual void setZeroTime(uint32_t);
    
    virtual void setStepSize(double);
    
    virtual boost::shared_ptr<orpheus::metamodel::MentalImage> getMentalImage(); //provide the current perceptual image of this simulation
    virtual double getTotalRunTime();
    
    virtual bool isRunning(); //whether or not the thread is working
    
    virtual void addSimulationController(boost::shared_ptr<SimulationController>);
    virtual std::vector<orpheus::value_specifications::ValueBag> getSimulationControllerHistory(std::string tag);
    
    virtual void setGoal(boost::shared_ptr<orpheus::goal_system::Goal>);
    virtual boost::shared_ptr<orpheus::goal_system::Goal> accessGoal();
    
    boost::shared_ptr<orpheus::models::Model> getModelsFor(boost::uuids::uuid);
    //------------------------------------------------------------------//
    
    void addModel(boost::shared_ptr<orpheus::models::Model>);
    
    virtual void setSubscriberFeedInterval(long long ms); //number of milliseconds between each frame sent to subscribers
	
protected:
	virtual void worker(); //method that gets sent to the thread. all logic in here
    
    bool _actionsAllowed();
    virtual double _getTimeBeforeActions();

	//main-only variables
	boost::shared_ptr<boost::thread> _thread;
	
	//cross-thread variables
	bool _working;
	boost::mutex _mutex;
    double _stepSize;
    double _totalRunTime;
    double _maxRunTime;
    boost::shared_ptr<orpheus::metamodel::MentalImage> _simulationImage;
    long _subscriberFeedInterval;
    std::vector<boost::shared_ptr<SimulationController> > _simulationControllers;
    boost::shared_ptr<orpheus::goal_system::Goal> _goal;
	
	//thread-only variables
    std::vector<boost::shared_ptr<orpheus::models::Model> > _models;
    bool _modelsInitalized;
    boost::posix_time::ptime _lastSubscriptionFeed;
    boost::posix_time::ptime _simulationLocalStartTime;
    double _controllerTime;
    double lastTimeRatios[5];
	
private:
	
};

}
}

#endif
