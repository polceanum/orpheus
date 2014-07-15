#include "Communication/communicationManager.h"

int main(int argc,char** argv)
{
	std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
    
	while (true)
	{
		sleep(1);
	}
}

