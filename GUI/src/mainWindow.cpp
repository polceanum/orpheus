#include "displayEngine.h"
#include "GlutStuff.h"
#include "btBulletDynamicsCommon.h"
#include "LinearMath/btHashMap.h"

#include "Communication/communicationManager.h"

//test
#include "SimulationEngine/simulationLocal.h"

#include <unistd.h>

int main(int argc,char** argv)
{
	if (argc < 3)
	{
		std::cerr << "Usage: orpheusGUI ip port\n Example: ./orpheusGUI 127.0.0.1 8090 [#sim]" << std::endl;
		return 0;
	}
    
    std::string simNumber = "0";
    if (argc == 4)
    {
        simNumber = argv[3];
    }
	
	std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
	
    /*
	orpheus::models::BulletSimulation ccdDemo;
	ccdDemo.initialize();
	ccdDemo.setSimulationSpeed(1.f);
	//ccdDemo.createScene();
    */
    
    orpheus::gui::DisplayEngine guiEngine;
    guiEngine.initialize();
    guiEngine.createScene();
	
    orpheus::communication::CommunicationManager::getInstance(id)->getClient(argv[1], argv[2])->send("Request:SimulationStateSubscribe."+simNumber+":"+orpheus::communication::CommunicationManager::getInstance(id)->getServer()->getPort()+"\n");
    
    /*
	
	//fetch requested simulation
	std::string message = "";
	while (message == "")
	{
		message = orpheus::communication::CommunicationManager::getInstance(id)->getServer()->getLastMessage();
		sleep(1);
	}
    */
	//ccdDemo.fromString(message);
	
    std::string windowTitle = "ORPHEUS Simulation "+simNumber+" Viewer";
	return glutmain(argc, argv,300,300,windowTitle.c_str(),&guiEngine);
}

