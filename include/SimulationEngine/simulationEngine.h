#ifndef ORPHEUS_SIMULATION_ENGINE
#define ORPHEUS_SIMULATION_ENGINE

#include "SimulationEngine/simulation.h"

#include <boost/shared_ptr.hpp>
#include <vector>

#include <boost/thread/thread.hpp>

namespace orpheus
{
namespace simulation_engine
{

//     <<Singleton>>
class SimulationEngine
{
public:
	virtual ~SimulationEngine();
	
	void addSimulation(boost::shared_ptr<Simulation>);
	void removeSimulation(std::size_t);
    void removeSimulation(boost::shared_ptr<Simulation>);
    void removeSimulation(boost::uuids::uuid);
    void removeSimulationNow(boost::uuids::uuid); //synchronous deletion (bypass garbage collector) to avoid escalation of memory leaks
    boost::shared_ptr<Simulation> accessSimulation(std::size_t);
    boost::shared_ptr<Simulation> accessSimulation(boost::uuids::uuid);
	std::size_t size();
    
	static boost::shared_ptr<SimulationEngine> getInstance();
    
    void addLazySubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client);
	
protected:
	
private:
	SimulationEngine();
	static boost::shared_ptr<SimulationEngine> _instance;
	
	std::vector<boost::shared_ptr<Simulation> > _simulations;
    
    std::vector<boost::shared_ptr<orpheus::communication::tcp_client> > _lazySubscribers;
    
    //garbage collection
    boost::shared_ptr<boost::thread> _garbageMan;
    boost::mutex _mutex;
    std::vector<boost::shared_ptr<Simulation> > _garbage;
    void _collectGarbage();
};

}
}

#endif
