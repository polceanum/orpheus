#include "SimulationEngine/simulationRemote.h"

#include "Communication/communicationManager.h"

#include "Tools/base64.h"

#include <boost/uuid/uuid_io.hpp>
#include <boost/tokenizer.hpp>

namespace orpheus
{
namespace simulation_engine
{

SimulationRemote::SimulationRemote(boost::shared_ptr<orpheus::metamodel::MentalImage> img, std::string ip, std::string port) : Simulation(), _host(ip), _port(port)
{
    _slaveClient = orpheus::communication::CommunicationManager::getInstance(_host+":"+_port)->getClient(ip, port);
    _simulationImage = img->copy();
    _goalAchieved = false;
    _working = false;
}

SimulationRemote::~SimulationRemote()
{
    
}

void SimulationRemote::start()
{
	boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    _simulationImage->setZeroTime(now);
    
    /*
    //devel stuff
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Will send remote simulation with timestamp: " << nowMillis << std::endl;
    */
    
    std::string requestString = "Request:BindStrangeSimulation";
    requestString += "."+boost::lexical_cast<std::string>(_simulationId);
    requestString += "."+_simulationImage->toString();
    
    _working = true;
    
    _slaveClient->send(requestString+":"+orpheus::communication::CommunicationManager::getInstance(_host+":"+_port)->getServer()->getPort()+"\n");
}

void SimulationRemote::stop()
{
	
}

void SimulationRemote::destroy()
{
	
}

void SimulationRemote::setMaxRunTime(float seconds)
{
    
}

float SimulationRemote::getMaxRunTime()
{
    return 0.0f; //dummy
}

void SimulationRemote::setZeroTime(boost::posix_time::ptime time)
{
    _simulationImage->setZeroTime(time);
}

void SimulationRemote::setStepSize(float s)
{
    
}

boost::shared_ptr<orpheus::metamodel::MentalImage> SimulationRemote::getMentalImage()
{
    boost::shared_ptr<orpheus::metamodel::MentalImage> img = _simulationImage->copy();
    
    return img;
}

float SimulationRemote::getTotalRunTime()
{
    return 0.0f;//_totalRunTime;
}

bool SimulationRemote::isRunning()
{
    return _working;
}

void SimulationRemote::setSimulationController(boost::shared_ptr<SimulationController> sc)
{
    //_simulationController = sc;
}

std::vector<orpheus::value_specifications::ValueBag> SimulationRemote::getSimulationControllerHistory()
{
    return _parameterHistory;
}

void SimulationRemote::setGoal(boost::shared_ptr<orpheus::goal_system::Goal> goal)
{
    _goal = goal;
}

boost::shared_ptr<orpheus::goal_system::Goal> SimulationRemote::accessGoal()
{
    return _goal;
}

boost::shared_ptr<orpheus::models::Model> SimulationRemote::getModelsFor(boost::uuids::uuid id) //not thread safe !
{
    return boost::shared_ptr<orpheus::models::Model>();
}

void SimulationRemote::setFinished()
{
    _working = false;
    
    //devel stuff
    /*
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Received simulation result at time: " << nowMillis << " -- " << getId() << std::endl;
    */
}

void SimulationRemote::setGoalAchieved(bool g)
{
    _goal->setSatisfaction((g)?1.0f:0.0f); //TODO: improve later
}

void SimulationRemote::deserializeSimulationControllerHistory(std::string &str)
{
    std::vector<orpheus::value_specifications::ValueBag> params;
    
    const std::string &decodedString = base64_decode(str);
    boost::char_separator<char> sep(":");
    boost::tokenizer<boost::char_separator<char> > tokens(decodedString, sep);
    for (boost::tokenizer<boost::char_separator<char> >::iterator tok_iter = tokens.begin(); tok_iter!=tokens.end(); ++tok_iter)
    {
        const std::string token = (*tok_iter);
        
        params.push_back(orpheus::value_specifications::ValueBag::fromString(token));
    }
    
    _parameterHistory = params;
}

}
}
