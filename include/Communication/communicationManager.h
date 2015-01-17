#ifndef ORPHEUS_COMMUNICATION_MANAGER_H
#define ORPHEUS_COMMUNICATION_MANAGER_H

#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/asio.hpp>

#include "Communication/tcp_client.h"
#include "Communication/tcp_server.h"

namespace orpheus
{
namespace communication
{

class CommunicationManager //multiton
{
public:
	virtual ~CommunicationManager(void);

	static boost::shared_ptr<CommunicationManager> getInstance(std::string aid);
	
	boost::shared_ptr<tcp_server> getServer();
	boost::shared_ptr<tcp_client> getClient(std::string host, std::string port, bool autoConnect=true);
    void destroyClient(boost::shared_ptr<tcp_client>);
	
private:
	CommunicationManager();
	
	static std::map<std::string, boost::shared_ptr<CommunicationManager> > _instances;
	static boost::asio::io_service _io_service;
	
	boost::shared_ptr<tcp_server> _server;
	std::map<std::string, boost::shared_ptr<tcp_client> > _clients;
};

}
}

#endif
