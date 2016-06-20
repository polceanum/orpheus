//-------------------------------------------------------------------------//
// This file is a part of  ORPHEUS:                                        //
//                         Reasoning and                                   //
//                         Prediction with                                 //
//                         Heterogeneous                                   //
//                        rEpresentations                                  //
//                         Using                                           //
//                         Simulation                                      //
//                                                                         //
// Copyright (C) 2013-2015 Mihai Polceanu <polceanu@enib.fr>               //
// Copyright (C) 2013-2015 CERV: European Center for Virtual Reality, FR   //
//                                                                         //
// ORPHEUS is free software; you can redistribute it and/or                //
// modify it under the terms of the GNU Lesser General Public              //
// License as published by the Free Software Foundation; either            //
// version 2.1 of the License, or (at your option) any later version.      //
//                                                                         //
// ORPHEUS is distributed in the hope that it will be useful,              //
// but WITHOUT ANY WARRANTY; without even the implied warranty of          //
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU        //
// Lesser General Public License for more details.                         //
//                                                                         //
// You should have received a copy of the GNU Lesser General Public        //
// License along with ORPHEUS; if not, see <http://www.gnu.org/licenses/>. //
//-------------------------------------------------------------------------//

#include "Orpheus/Communication/tcp_client.h"

#include "Orpheus/Communication/request.h"

namespace orpheus {
namespace communication {

tcp_client::tcp_client(boost::asio::io_service& io_service) : _connection(boost::shared_ptr<tcp_connection>(new tcp_connection(io_service))), _resolver(io_service)
{
    
}

tcp_client::~tcp_client()
{

}

void tcp_client::connect(const std::string& host, const std::string& port)
{
    _host = host;
    _port = port;

    // Resolve the host name into an IP address.
    boost::asio::ip::tcp::resolver::query query(_host, _port);
    boost::asio::ip::tcp::resolver::iterator endpoint_iterator = _resolver.resolve(query);

    // Start an asynchronous connect operation.
    boost::asio::async_connect(_connection->socket(), endpoint_iterator, boost::bind(&tcp_client::handle_connect, this, boost::asio::placeholders::error));
}

bool tcp_client::is_connected()
{
    return _connection->socket().is_open();
}

void tcp_client::reconnect()
{
    connect(_host, _port);
}

void tcp_client::disconnect()
{
    boost::system::error_code error;
    _connection->socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, error);
    _connection->socket().close();
}

void tcp_client::sendRequest(boost::shared_ptr<const request> req)
{
    if (is_connected())
    {
        _connection->async_write(req, boost::bind(&tcp_client::handle_write, this, boost::asio::placeholders::error, _connection));
    }
    else
    {
        std::cerr << "Cannot send request: client not connected to " << getHost() << ":" << getPort() << std::endl;
    }
}

/// Handle completion of a connect operation.
void tcp_client::handle_connect(const boost::system::error_code& e)
{
    if (!e)
    {
        // Successfully established connection.

        //Send the list of stocks to the
        // client. The connection::async_write() function will automatically
        // serialize the data structure for us.
        //conn->async_write(stocks_, boost::bind(&server::handle_write, this, boost::asio::placeholders::error, conn));
        std::cerr << "connected !" << std::endl;
    }
    else
    {
        // An error occurred. Log it and return. Since we are not starting a new
        // operation the io_service will run out of work to do and the client will
        // exit.
        std::cerr << "tcp_client: " << e.message() << std::endl;
    }
}

// Handle completion of a write operation.
void tcp_client::handle_write(const boost::system::error_code& e, boost::shared_ptr<tcp_connection> conn)
{
    // Nothing to do. The socket will be closed automatically when the last
    // reference to the connection object goes away.
}

} } // end of namespace
