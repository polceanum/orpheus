#ifndef ORPHEUS_TCP_CLIENT_H
#define ORPHEUS_TCP_CLIENT_H

#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/asio.hpp>

#include "Communication/tcp_connection.h"

namespace orpheus
{
namespace communication
{

class tcp_client
{
public:
	tcp_client(boost::asio::io_service& io_service);
	virtual ~tcp_client(void);
	
	void connect(std::string host, std::string port);
	
	void send(std::string msg);
	
	void async_send(std::string msg);
	
    bool is_connected();
    
    void reconnect();
    
	void disconnect();
    
    std::string getHost();
    std::string getPort();

private:
	boost::shared_ptr<tcp_connection> _connection;
    std::string _host;
    std::string _port;
};

}
}

#endif
