#include "ModelTraining/modelTrainer.h"

#include <boost/uuid/uuid_io.hpp>

#include "ValueSpecifications/valueSpecification.h"
//#include "Models/Physics/bulletSimulation.h"
//#include "Models/CLATemporal/claTemporal.h"
//#include "Models/KRLS/krls.h"
#include "ModelTraining/modelFactory.h"

namespace orpheus
{
namespace model_training
{

boost::shared_ptr<ModelTrainer> ModelTrainer::_instance;

ModelTrainer::ModelTrainer() //private
{
    //testing
    //boost::shared_ptr<TrainingSession> sess = boost::shared_ptr<TrainingSession>(new TrainingSession());
    
    //boost::shared_ptr<orpheus::models::Model> physics = ModelFactory::getInstance()->createModel("BulletPhysics"); //boost::shared_ptr<orpheus::models::BulletSimulation>(new orpheus::models::BulletSimulation());
    //sess->addModel(physics);
    /*
    boost::shared_ptr<orpheus::models::CLATemporal> claTemporalx = boost::shared_ptr<orpheus::models::CLATemporal>(new orpheus::models::CLATemporal());
    claTemporalx->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vx");
    sess->addModel(claTemporalx);
    
    boost::shared_ptr<orpheus::models::CLATemporal> claTemporaly = boost::shared_ptr<orpheus::models::CLATemporal>(new orpheus::models::CLATemporal());
    claTemporaly->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vy");
    sess->addModel(claTemporaly);
    
    boost::shared_ptr<orpheus::models::CLATemporal> claTemporalz = boost::shared_ptr<orpheus::models::CLATemporal>(new orpheus::models::CLATemporal());
    claTemporalz->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vz");
    sess->addModel(claTemporalz);
    */
    
    /*
    boost::shared_ptr<orpheus::models::Model> krlsX = ModelFactory::getInstance()->createModel("KRLS"); //boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    krlsX->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vx");
    sess->addModel(krlsX);
    
    boost::shared_ptr<orpheus::models::Model> krlsY = ModelFactory::getInstance()->createModel("KRLS"); //boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    krlsY->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vy");
    sess->addModel(krlsY);
    
    boost::shared_ptr<orpheus::models::Model> krlsZ = ModelFactory::getInstance()->createModel("KRLS"); //boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    krlsZ->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vz");
    sess->addModel(krlsZ);
    */
    
    //boost::shared_ptr<orpheus::models::Model> fann = ModelFactory::getInstance()->createModel("OFANN"); //boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    //sess->addModel(fann);
    
    //boost::shared_ptr<orpheus::models::Model> otl = ModelFactory::getInstance()->createModel("OOTL"); //boost::shared_ptr<orpheus::models::KRLSController>(new orpheus::models::KRLSController());
    //sess->addModel(otl);
    
    //sess->start();
    //addSession(sess);
}

ModelTrainer::~ModelTrainer()
{
    
}

std::vector<boost::shared_ptr<orpheus::models::Model> > ModelTrainer::getBestTrainedModelSet()
{
    return _sessions[0]->getModelSet(); // :)
}

void ModelTrainer::addEvidence(boost::shared_ptr<orpheus::metamodel::MentalImage> img)
{
    _evidenceMutex.lock();
        _evidence.push_back(img);
    _evidenceMutex.unlock();
}

boost::shared_ptr<ModelTrainer> ModelTrainer::getInstance()
{
	if (!_instance)
	{
		_instance = boost::shared_ptr<ModelTrainer>(new ModelTrainer());
        
        //start garbage collector
        _instance->_garbageMan = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&ModelTrainer::_collectGarbage, _instance)));
        _instance->_evidenceMan = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&ModelTrainer::_manageEvidence, _instance)));
	}
	
	return _instance;
}

void ModelTrainer::addSession(boost::shared_ptr<TrainingSession> sess)
{
    _sessionMutex.lock();
    
	for (int i=0; i<_sessions.size(); ++i)
	{
		if (_sessions[i] == sess)
		{
			std::cerr << "Trying to add already existing session, skipping." << std::endl;
			return;
		}
	}
	
    _sessions.push_back(sess);
    
    _sessionMutex.unlock();
}

void ModelTrainer::removeSession(std::size_t index)
{
    if (_sessions.size()==0) std::cerr << "Requested session removal, but no sessions exist. Crashing..." << std::endl;
    _garbageMutex.lock();
        _garbage.push_back(_sessions[index]);
    _garbageMutex.unlock();
    
	_sessions.erase(_sessions.begin()+index);
}

void ModelTrainer::removeSession(boost::shared_ptr<TrainingSession> sess)
{
    for (int i=0; i<_sessions.size(); ++i)
    {
        if (_sessions[i] == sess)
        {
            _garbageMutex.lock();
                _garbage.push_back(_sessions[i]);
            _garbageMutex.unlock();
            
            _sessions.erase(_sessions.begin()+i);
            return;
        }
    }
}

void ModelTrainer::removeSession(boost::uuids::uuid id)
{
    for (int i=0; i<_sessions.size(); ++i)
    {
        if (_sessions[i]->getId() == id)
        {
            _garbageMutex.lock();
                _garbage.push_back(_sessions[i]);
            _garbageMutex.unlock();
            
            _sessions.erase(_sessions.begin()+i);
            return;
        }
    }
}

boost::shared_ptr<TrainingSession> ModelTrainer::accessSession(std::size_t index)
{
    return _sessions[index];
}

boost::shared_ptr<TrainingSession> ModelTrainer::accessSession(boost::uuids::uuid id)
{
    for (int i=0; i<_sessions.size(); ++i)
    {
        if (_sessions[i]->getId() == id)
        {
            return _sessions[i];
        }
    }
    std::cerr << "Session " << id << " not found !" << std::endl;
    return boost::shared_ptr<TrainingSession>();
}

std::size_t ModelTrainer::size()
{
	return _sessions.size();
}

void ModelTrainer::_manageEvidence()
{
    while (true)
    {
        if (_evidenceMutex.try_lock())
        {
            if (_evidence.size() > 0)
            {
                _sessionMutex.lock();
                for (int i=0; i<_sessions.size(); ++i)
                {
                    _sessions[i]->addEvidence(_evidence[0]);
                }
                _sessionMutex.unlock();
                _evidence.erase(_evidence.begin());
            }
            _evidenceMutex.unlock();
        }
        //boost::this_thread::sleep(boost::posix_time::milliseconds(10));
        boost::this_thread::sleep_for(boost::chrono::milliseconds(10));
    }
}

void ModelTrainer::_collectGarbage()
{
    while (true)
    {
        if (_garbageMutex.try_lock())
        {
            if (_garbage.size() > 0)
            {
                _garbage[0]->destroy();
                _garbage.erase(_garbage.begin());
            }
            _garbageMutex.unlock();
        }
        //boost::this_thread::sleep(boost::posix_time::milliseconds(10));
        boost::this_thread::sleep_for(boost::chrono::milliseconds(10));
    }
}

}
}
