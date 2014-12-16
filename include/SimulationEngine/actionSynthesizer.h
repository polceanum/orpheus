#ifndef ORPHEUS_ACTION_SYNTHESIZER
#define ORPHEUS_ACTION_SYNTHESIZER

#include "SimulationEngine/simulation.h"
#include "SimulationEngine/synthesizerPolicy.h"

#include <boost/shared_ptr.hpp>
#include <vector>

#include <boost/thread/thread.hpp>

namespace orpheus
{
namespace simulation_engine
{

class ActionSynthesizer : public boost::enable_shared_from_this<ActionSynthesizer>
{
public:
    ActionSynthesizer(std::string tag, boost::shared_ptr<SynthesizerPolicy>);
	virtual ~ActionSynthesizer();
	
    void setActionSequence(std::vector<orpheus::value_specifications::ValueBag> actions);
    
	void manageSimulation(boost::shared_ptr<Simulation>);
    
    std::vector<orpheus::value_specifications::ValueBag> getActionsToPerform();
    std::size_t getNumberOfActionsToPerform();
    
    void clearOldActions(uint32_t now);
    void clearAllActions();
    void clearAllSimulations();
    
    virtual void start();
	virtual void stop();
	
protected:
    
	
private:
    std::string _tag;
    
    void worker(); //method that gets sent to the thread. most logic in here
    boost::mutex _mutex;
    
    //main-only variables
	boost::shared_ptr<boost::thread> _thread;
	
	//cross-thread variables
	bool _working;
    std::vector<orpheus::value_specifications::ValueBag> _actions;
    bool _actionsSubmittedFromMainThread;
    std::vector<boost::shared_ptr<Simulation> > _simulations;
    bool _clearSimulations;
    
    //thread only
    std::vector<orpheus::value_specifications::ValueBag> _threadActions;
    boost::shared_ptr<SynthesizerPolicy> _policy;
};

}
}

#endif
