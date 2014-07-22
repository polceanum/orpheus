#ifndef ORPHEUS_MODELASSIGNMENT
#define ORPHEUS_MODELASSIGNMENT

#include <boost/shared_ptr.hpp>
#include <boost/random.hpp>
#include <vector>
#include <map>

#include "SimulationEngine/simulationLocal.h"
#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace model_assignment
{

//     <<Singleton>>
class ModelAssignment
{
public:
	virtual ~ModelAssignment();
    
    static boost::shared_ptr<ModelAssignment> getInstance();
    
    virtual void learnObjectModelAssociations(std::vector<boost::uuids::uuid>, boost::shared_ptr<orpheus::simulation_engine::Simulation>);
    virtual void assignModelsToSimulation(boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>); //TODO: to be changed to generic Simulation
	
protected:
	
private:
    ModelAssignment();
    static boost::shared_ptr<ModelAssignment> _instance;
    
    std::map<boost::uuids::uuid, boost::shared_ptr<orpheus::models::Model> > _idToModel;
    
    boost::mt19937 _generator;

    float _dist()
    {
        boost::random::uniform_real_distribution<> dist(0.0f, 1.0f);
        return dist(_generator);
    }
    
};

}
}

#endif
