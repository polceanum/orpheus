#include "Communication/communicationManager.h"

namespace orpheus
{
namespace communication
{

std::map<std::string, boost::shared_ptr<CommunicationManager> > CommunicationManager::_instances;
boost::asio::io_service CommunicationManager::_io_service;

CommunicationManager::CommunicationManager()
{
	_server = boost::shared_ptr<tcp_server>(new tcp_server(_io_service, "8090"));
}

CommunicationManager::~CommunicationManager()
{
	
}

boost::shared_ptr<CommunicationManager> CommunicationManager::getInstance(std::string aid)
{
	std::map<std::string, boost::shared_ptr<CommunicationManager> >::iterator inst = _instances.find(aid);
	if (inst != _instances.end())
	{
		return inst->second;
	}
	
	boost::shared_ptr<CommunicationManager> cmgr = boost::shared_ptr<CommunicationManager>(new CommunicationManager());
	cmgr->getServer()->setManager(cmgr);
	_instances[aid] = cmgr;
	return cmgr;
}

boost::shared_ptr<tcp_server> CommunicationManager::getServer()
{
	return _server;
}

boost::shared_ptr<tcp_client> CommunicationManager::getClient(std::string host, std::string port, bool autoConnect)
{
	std::map<std::string, boost::shared_ptr<tcp_client> >::iterator c = _clients.find(host+":"+port);
	
	if (c != _clients.end())
	{
        if (!(c->second)->is_connected())
        {
            (c->second)->reconnect();
        }
		return c->second;
	}
	
    if (autoConnect)
    {
        boost::shared_ptr<tcp_client> client = boost::shared_ptr<tcp_client>(new tcp_client(_io_service));
        client->connect(host, port);
        _clients[host+":"+port] = client;
        
        return client;
    }
    
    return boost::shared_ptr<tcp_client>();
}

void CommunicationManager::destroyClient(boost::shared_ptr<tcp_client> client)
{
    std::map<std::string, boost::shared_ptr<tcp_client> >::iterator c = _clients.find(client->getHost()+":"+client->getPort());
    
    if (c != _clients.end())
	{
        if ((c->second)->is_connected())
        {
            (c->second)->disconnect();
        }
		_clients.erase(c);
	}
}

}
}
