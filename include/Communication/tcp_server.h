#ifndef ORPHEUS_TCP_SERVER_H
#define ORPHEUS_TCP_SERVER_H

#include <string>
#include <boost/bind.hpp>
#include <boost/thread/thread.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/asio.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/enable_shared_from_this.hpp>

#include "Communication/tcp_connection.h"
#include "Communication/request.h"

namespace orpheus
{
namespace communication
{

class CommunicationManager;

class tcp_server : public boost::enable_shared_from_this<tcp_server>
{
public:
	tcp_server(boost::asio::io_service& io_service, std::string port);
	virtual ~tcp_server(void);
	
	void postMessage(std::string); //synchronized, receives message which also contains expeditor
    
    void disconnectAllClients();
	
	std::string getLastMessage(); //TODO change this
	
	std::string getPort();
	
	void setManager(boost::weak_ptr<CommunicationManager>);

private:
	void start_accept();
	void handle_accept(boost::shared_ptr<tcp_connection> new_connection, const boost::system::error_code& error);
	
	void handle_request(boost::shared_ptr<request>);
	
	boost::weak_ptr<CommunicationManager> _manager;
	boost::asio::ip::tcp::acceptor _acceptor;
	boost::shared_ptr<boost::thread> _thread;
	std::vector<boost::weak_ptr<tcp_connection> > _connections;
	boost::mutex _messagePostMutex;
	//std::map<boost::weak_ptr<tcp_connection>, std::vector<std::string> > _mailBox;
	std::vector<std::string> _mailBox;
	std::string _port;
};

}
}

#endif
