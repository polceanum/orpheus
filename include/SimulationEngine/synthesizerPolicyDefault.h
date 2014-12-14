#ifndef ORPHEUS_SYNTHESIZER_POLICY_DEFAULT
#define ORPHEUS_SYNTHESIZER_POLICY_DEFAULT

#include "SimulationEngine/synthesizerPolicy.h"
#include <vector>

namespace orpheus
{
namespace simulation_engine
{

//Policy applied by ActionSynthetizer to modify the future action sequence
class SynthesizerPolicyDefault : public SynthesizerPolicy
{
public:
    SynthesizerPolicyDefault();
	virtual ~SynthesizerPolicyDefault();
	
	virtual bool apply(boost::shared_ptr<Simulation> source, std::string tag, std::vector<orpheus::value_specifications::ValueBag>& actions);
	
protected:
    
	
private:
    
};

}
}

#endif
