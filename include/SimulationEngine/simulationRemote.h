#ifndef ORPHEUS_SIMULATION_REMOTE_H
#define ORPHEUS_SIMULATION_REMOTE_H

#include "SimulationEngine/simulation.h"

namespace orpheus
{
namespace simulation_engine
{

class SimulationRemote : public Simulation
{
public:
	SimulationRemote(boost::shared_ptr<orpheus::metamodel::PerceptualImage>, std::string, std::string);
	virtual ~SimulationRemote();
    
    //------------------------------------------------------------------//
	virtual void start();
	virtual void stop();
	virtual void destroy();
	
    virtual void setMaxRunTime(float); //seconds
    virtual float getMaxRunTime();
    virtual void setZeroTime(boost::posix_time::ptime);
    
    virtual void setStepSize(float);
    
    virtual boost::shared_ptr<orpheus::metamodel::PerceptualImage> getPerceptualImage(); //provide the current perceptual image of this simulation
    virtual float getTotalRunTime();
    
    virtual bool isRunning(); //whether or not the thread is working
    
    virtual void setSimulationController(boost::shared_ptr<SimulationController>);
    virtual std::vector<orpheus::value_specifications::ValueBag> getSimulationControllerHistory();
    
    virtual void setGoal(boost::shared_ptr<orpheus::goal_system::Goal>);
    virtual boost::shared_ptr<orpheus::goal_system::Goal> accessGoal();
    
    boost::shared_ptr<orpheus::models::Model> getModelsFor(boost::uuids::uuid);
    //------------------------------------------------------------------//
	
    void setFinished();
    void setGoalAchieved(bool);
    void deserializeSimulationControllerHistory(std::string&);
    
protected:
    boost::shared_ptr<orpheus::goal_system::Goal> _goal;
    
    boost::shared_ptr<orpheus::communication::tcp_client> _slaveClient;
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> _simulationImage;
    std::vector<orpheus::value_specifications::ValueBag> _parameterHistory;
    bool _goalAchieved;
    bool _working;
    
    std::string _host;
    std::string _port;
	
private:
	
};

}
}

#endif
