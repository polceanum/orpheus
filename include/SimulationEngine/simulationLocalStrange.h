#ifndef ORPHEUS_SIMULATION_LOCAL_STRANGE_H
#define ORPHEUS_SIMULATION_LOCAL_STRANGE_H

#include "SimulationEngine/simulationLocal.h"
#include "Models/model.h"
#include "Metamodel/perceptualImage.h"

#include <boost/thread/thread.hpp>
#include <boost/enable_shared_from_this.hpp>
#include <vector>

namespace orpheus
{
namespace simulation_engine
{

class SimulationLocalStrange : public SimulationLocal
{
public:
    SimulationLocalStrange(boost::uuids::uuid, boost::shared_ptr<orpheus::metamodel::PerceptualImage>, boost::shared_ptr<orpheus::communication::tcp_client>); //create from perceptual image
	virtual ~SimulationLocalStrange();
    
    //------------------------------------------------------------------//
    virtual void start();
    //------------------------------------------------------------------//
	
	
protected:
	virtual void worker(); //method that gets sent to the thread. all logic in here
    virtual float _getTimeBeforeActions();
	
private:
	boost::shared_ptr<orpheus::communication::tcp_client> _masterClient;
    long long _requestTransferTime;
};

}
}

#endif
