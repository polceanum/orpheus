#include "Communication/tcp_client.h"

namespace orpheus
{
namespace communication
{

tcp_client::tcp_client(boost::asio::io_service& io_service)
{
	_connection = tcp_connection::create(io_service);
}

tcp_client::~tcp_client()
{

}

void tcp_client::connect(std::string host, std::string port)
{
    _host = host;
    _port = port;
	_connection->establish(host, port);
}

void tcp_client::send(std::string msg)
{
    _connection->start_write(msg);
}

void tcp_client::async_send(std::string msg)
{
	_connection->start_async_write(msg);
}

bool tcp_client::is_connected()
{
    return _connection->is_open();
}

void tcp_client::reconnect()
{
    connect(_host, _port);
}

void tcp_client::disconnect()
{
	_connection->close();
}

std::string tcp_client::getHost()
{
    return _host;
}

std::string tcp_client::getPort()
{
    return _port;
}

}
}
