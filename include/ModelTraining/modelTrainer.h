#ifndef ORPHEUS_MODELTRAINER
#define ORPHEUS_MODELTRAINER

#include <boost/shared_ptr.hpp>
#include <vector>
#include <map>

#include "Models/model.h"
#include "Metamodel/mentalImage.h"
#include "ModelTraining/trainingSession.h"
#include <boost/thread.hpp>

namespace orpheus
{
namespace model_training
{

//     <<Singleton>>
class ModelTrainer
{
public:
	virtual ~ModelTrainer();
	
	void addSession(boost::shared_ptr<TrainingSession>);
	void removeSession(std::size_t);
    void removeSession(boost::shared_ptr<TrainingSession>);
    void removeSession(boost::uuids::uuid);
    boost::shared_ptr<TrainingSession> accessSession(std::size_t);
    boost::shared_ptr<TrainingSession> accessSession(boost::uuids::uuid);
	std::size_t size();
    
    void addEvidence(boost::shared_ptr<orpheus::metamodel::MentalImage>, orpheus::value_specifications::ValueBag&);
    
    std::vector<boost::shared_ptr<orpheus::models::Model> > getBestTrainedModelSet();
    
	static boost::shared_ptr<ModelTrainer> getInstance();
	
protected:
	
private:
	ModelTrainer();
	static boost::shared_ptr<ModelTrainer> _instance;
	
    boost::mutex _sessionMutex;
	std::vector<boost::shared_ptr<TrainingSession> > _sessions;
    
    //evidence management
    boost::shared_ptr<boost::thread> _evidenceMan;
    boost::mutex _evidenceMutex;
    std::vector<boost::shared_ptr<orpheus::metamodel::MentalImage> > _evidence;
    std::vector<orpheus::value_specifications::ValueBag> _evidenceParams;
    void _manageEvidence();
    
    //garbage collection
    boost::shared_ptr<boost::thread> _garbageMan;
    boost::mutex _garbageMutex;
    std::vector<boost::shared_ptr<TrainingSession> > _garbage;
    void _collectGarbage();
};

}
}

#endif
