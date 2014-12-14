#ifndef ORPHEUS_SYNTHESIZER_POLICY
#define ORPHEUS_SYNTHESIZER_POLICY

#include "SimulationEngine/simulation.h"
#include <vector>

namespace orpheus
{
namespace simulation_engine
{

//Policy applied by ActionSynthetizer to modify the future action sequence
class SynthesizerPolicy
{
public:
    SynthesizerPolicy();
	virtual ~SynthesizerPolicy();
	
	virtual bool apply(boost::shared_ptr<Simulation> source, std::string tag, std::vector<orpheus::value_specifications::ValueBag>& actions)=0; //to be implemented by subclasses
	
protected:
    
	
private:
    
};

}
}

#endif
