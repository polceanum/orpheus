#include "ModelTraining/trainingSession.h"

namespace orpheus
{
namespace model_training
{

TrainingSession::TrainingSession() : _sessionId(boost::uuids::random_generator()())
{
    _working = false;
    //_stepSize = 0.01f;
    _stepSize = 0.1f;
    _currentError = std::numeric_limits<float>::max();
    _modelsInitalized = false;
}

TrainingSession::~TrainingSession()
{
    destroy();
}


void TrainingSession::start()
{
    bool working = false;
	_mutex.lock();
        working = _working;
    _mutex.unlock();
    
    if (!working)
    {
        _working = true;
        _thread = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&TrainingSession::worker, shared_from_this())));
    }
    else
    {
        std::cerr << "Cannot start thread: already running" << std::endl;
    }
}

void TrainingSession::stop()
{
	_mutex.lock();
		_working = false;
	_mutex.unlock();
	if (_thread)
	{
		_thread->join();
	}
}

void TrainingSession::destroy()
{
	stop();
	for (int i=0; i<_models.size(); ++i)
	{
		_models[i]->erase();
	}
}

void TrainingSession::setStepSize(float s)
{
    _mutex.lock();
        _stepSize = s;
    _mutex.unlock();
}

bool TrainingSession::isRunning()
{
    bool running = true;
    if (_mutex.try_lock())
    {
        running = _working;
        _mutex.unlock();
    }
    return running;
}

void TrainingSession::addModel(boost::shared_ptr<orpheus::models::Model> model) //not thread safe !
{
    _models.push_back(model);
}

std::vector<boost::shared_ptr<orpheus::models::Model> > TrainingSession::getModelSet()
{
    std::vector<boost::shared_ptr<orpheus::models::Model> > result;
    _mutex.lock();
    for (int i=0; i<_models.size(); ++i)
    {
        result.push_back(_models[i]->copy());
    }
    _mutex.unlock();
    
    return result;
}

void TrainingSession::addEvidence(boost::shared_ptr<orpheus::metamodel::MentalImage> img)
{
    _mutex.lock();
        _evidenceQueue.push_back(img->copy());
    _mutex.unlock();
}

float TrainingSession::getCurrentError()
{
    float err = 0.0f;
    _mutex.lock();
        err = _currentError;
    _mutex.unlock();
    return err;
}

void TrainingSession::setId(boost::uuids::uuid id)
{
    _sessionId = id;
}

boost::uuids::uuid TrainingSession::getId()
{
    return _sessionId;
}

void TrainingSession::worker()
{
    if (!_modelsInitalized)
    {
        for (int i=0; i<_models.size(); ++i)
        {
            _models[i]->initialize();
        }
        _modelsInitalized = true;
    }
    
	while (true)
	{
        bool working = true;
        _mutex.lock();
            working = _working;
        _mutex.unlock();
        
		if(working)
		{
            boost::shared_ptr<orpheus::metamodel::MentalImage> imgBegin;
            boost::shared_ptr<orpheus::metamodel::MentalImage> imgEnd;
            
            _mutex.lock();
            
            //std::cerr << "_evidenceQueue.size(): " << _evidenceQueue.size() << std::endl;
            
            if (_evidenceQueue.size() > 1)
            {
                imgBegin = _evidenceQueue[0];
                imgEnd = _evidenceQueue[1];
                _evidenceQueue.erase(_evidenceQueue.begin());
            }
            _mutex.unlock();
            
            //-----------------------------------------------------------------------------------------------------------------------------//
            //TESTING !!!!!!!!!!!!!!!!!
            
            float cError = 0.0f;
            
            if (imgBegin && imgEnd)
            {
                boost::posix_time::time_duration msdiff = imgEnd->getZeroTime() - imgBegin->getZeroTime();
                float dt = msdiff.total_milliseconds()/1000.0f;
                
                boost::shared_ptr<orpheus::metamodel::MentalImage> modifiedImg = imgBegin->copy();
                
                //std::cerr << "imgBegin: " << boost::lexical_cast<std::string>(imgBegin->getZeroTime()) << " imgEnd: " << boost::lexical_cast<std::string>(imgEnd->getZeroTime()) << std::endl;
                dt = 0.1f;
                //std::cerr << "dt = " << dt << std::endl;
                
                //meh physics
                _models[0]->accessPermissions().grantAll(modifiedImg);
                _models[0]->step(dt, imgBegin, modifiedImg);
                
                boost::shared_ptr<orpheus::metamodel::MentalImage> remainingImg = imgBegin->plus(imgEnd->minus(modifiedImg));
                //boost::shared_ptr<orpheus::metamodel::MentalImage> remainingImg = imgEnd->copy();
                
                for (int i=1; i<_models.size(); ++i)
                {
                    //while (!_mutex.try_lock()); //removed for continuity, but it's not thread safe, so it should be fixed somehow
                    _models[i]->learn(imgBegin, remainingImg);
                    //_models[i]->learn(imgBegin, imgEnd);

                    //evaluate
                    cError += _models[i]->getPredictionError();
                    
                    _models[i]->step(dt, imgBegin, modifiedImg);
                    remainingImg = imgBegin->plus(imgEnd->minus(modifiedImg));
                    //_mutex.unlock();
                }
                
                _mutex.lock();
                    _currentError = cError;
                _mutex.unlock();
                //std::cerr << "Session error: " << cError << std::endl;
            }
            //-----------------------------------------------------------------------------------------------------------------------------//
		}
		else
		{
			break; //stops thread
		}
        
        //boost::this_thread::sleep(boost::posix_time::milliseconds(5)); //a lot of time to spend... fix later
        boost::this_thread::sleep_for(boost::chrono::milliseconds(5));
	}
}

}
}
