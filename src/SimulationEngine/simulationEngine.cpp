#include "SimulationEngine/simulationEngine.h"

#include <boost/uuid/uuid_io.hpp>

namespace orpheus
{
namespace simulation_engine
{

boost::shared_ptr<SimulationEngine> SimulationEngine::_instance;

SimulationEngine::SimulationEngine() //private
{
    
}

SimulationEngine::~SimulationEngine()
{
    
}

boost::shared_ptr<SimulationEngine> SimulationEngine::getInstance()
{
	if (!_instance)
	{
		_instance = boost::shared_ptr<SimulationEngine>(new SimulationEngine());
        
        //start garbage collector
        _instance->_garbageMan = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&SimulationEngine::_collectGarbage, _instance)));
	}
	
	return _instance;
}

void SimulationEngine::addSimulation(boost::shared_ptr<Simulation> sim)
{
	for (int i=0; i<_simulations.size(); ++i)
	{
		if (_simulations[i] == sim)
		{
			std::cerr << "Trying to add already existing simulation, skipping." << std::endl;
			return;
		}
	}
	
    //add lazy subscribers, if any
    for (size_t i=0; i<_lazySubscribers.size(); ++i)
    {
        if (!sim->hasSubscriber(_lazySubscribers[i]))
        {
            sim->addSubscriber(_lazySubscribers[i]);
        }
    }
    _lazySubscribers.clear();
    
	_simulations.push_back(sim);
}

//hidious memory leak happens sometimes due to the garbage collection strategy. TODO: FIX IT !!
void SimulationEngine::removeSimulation(std::size_t index)
{
    if (_simulations.size()==0) std::cerr << "Requested simulation removal, but no simulations exist. Crashing..." << std::endl;
    _mutex.lock();
        _garbage.push_back(_simulations[index]);
    _mutex.unlock();
    
	_simulations.erase(_simulations.begin()+index);
}

void SimulationEngine::removeSimulation(boost::shared_ptr<Simulation> sim)
{
    for (int i=0; i<_simulations.size(); ++i)
    {
        if (_simulations[i] == sim)
        {
            _mutex.lock();
                _garbage.push_back(_simulations[i]);
            _mutex.unlock();
            
            _simulations.erase(_simulations.begin()+i);
            return;
        }
    }
}

void SimulationEngine::removeSimulation(boost::uuids::uuid id)
{
    for (int i=0; i<_simulations.size(); ++i)
    {
        if (_simulations[i]->getId() == id)
        {
            _mutex.lock();
                _garbage.push_back(_simulations[i]);
            _mutex.unlock();
            
            _simulations.erase(_simulations.begin()+i);
            return;
        }
    }
}

//synchronous deletion (bypass garbage collector) to avoid escalation of memory leaks
void SimulationEngine::removeSimulationNow(boost::uuids::uuid id)
{
    for (int i=0; i<_simulations.size(); ++i)
    {
        if (_simulations[i]->getId() == id)
        {
            _simulations[i]->destroy();
            _simulations.erase(_simulations.begin()+i);
            return;
        }
    }
}

boost::shared_ptr<Simulation> SimulationEngine::accessSimulation(std::size_t index)
{
    return _simulations[index];
}

boost::shared_ptr<Simulation> SimulationEngine::accessSimulation(boost::uuids::uuid id)
{
    for (int i=0; i<_simulations.size(); ++i)
    {
        if (_simulations[i]->getId() == id)
        {
            return _simulations[i];
        }
    }
    std::cerr << "Simulation " << id << " not found !" << std::endl;
    return boost::shared_ptr<Simulation>();
}

std::size_t SimulationEngine::size()
{
	return _simulations.size();
}

void SimulationEngine::addLazySubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client)
{
    _lazySubscribers.push_back(client);
}

void SimulationEngine::_collectGarbage()
{
    while (true)
    {
        if (_mutex.try_lock())
        {
            if (_garbage.size() > 0)
            {
                _garbage[0]->destroy();
                _garbage.erase(_garbage.begin());
            }
            _mutex.unlock();
        }
        //boost::this_thread::sleep(boost::posix_time::milliseconds(10));
        boost::this_thread::sleep_for(boost::chrono::milliseconds(5));
    }
}

}
}
