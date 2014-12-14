#include "SimulationEngine/synthesizerPolicyDefault.h"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace simulation_engine
{

SynthesizerPolicyDefault::SynthesizerPolicyDefault() : SynthesizerPolicy()
{
    
}

SynthesizerPolicyDefault::~SynthesizerPolicyDefault()
{
    
}

bool SynthesizerPolicyDefault::apply(boost::shared_ptr<Simulation> source, std::string tag, std::vector<orpheus::value_specifications::ValueBag>& actions)
{
    //if (source->getGoal()->isSatisfied())
    {
        double satisfaction = source->getGoal()->getSatisfaction();
        
        std::vector<orpheus::value_specifications::ValueBag> history = source->getSimulationControllerHistory(tag);
        if (history.size() > 0)
        {
            long long startTime = history[0].content()["realtimestamp"]->asLongLong();
            
            /*
            //debugging
            std::cerr << "Before:" << std::endl;
            for (std::size_t i=0; i<actions.size(); ++i)
            {
                std::cerr << "(" << actions[i].content()["realtimestamp"]->asLongLong() << "," << actions[i].content()["satisfactionLevel"]->asDouble() << ") ";
            }
            std::cerr << std::endl;
            */
            
            //assuming compatibility (actions transfered)
            
            //search action sequence for the start time of the source
            std::size_t index=0;
            while ((index<actions.size()) && (actions[index].content()["realtimestamp"]->asLongLong() < startTime)) index++;
            
            if (index<actions.size())
            {
                if (actions[index].content()["satisfactionLevel"]->asDouble() < satisfaction)
                {
                    //remove from index to the end
                    actions.erase(actions.begin()+index, actions.end());
                }
                else
                {
                    return false;
                }
            }
            
            //add actions from source
            for (std::size_t i=0; i<history.size(); ++i)
            {
                orpheus::value_specifications::ValueBag copy = history[i].copy();
                copy.content()["satisfactionLevel"] = orpheus::value_specifications::ValueSpecification::Double(satisfaction);
                actions.push_back(copy);
            }
            
            /*
            //debugging
            std::cerr << "After:" << std::endl;
            for (std::size_t i=0; i<actions.size(); ++i)
            {
                std::cerr << "(" << actions[i].content()["realtimestamp"]->asLongLong() << "," << actions[i].content()["satisfactionLevel"]->asDouble() << ") ";
            }
            std::cerr << std::endl;
            */
            
            return true;
        }
    }
    
    return false;
}

}
}
