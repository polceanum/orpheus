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

#include "Orpheus/Communication/tcp_server.h"

#include "Orpheus/Communication/communicationManager.h"
#include "Orpheus/Communication/request.h"

namespace orpheus {
namespace communication {

tcp_server::tcp_server(std::string name, boost::asio::io_service& io_service, const std::string& port) : _name(name), _acceptor(io_service)
{
    unsigned short originalPort = boost::lexical_cast<unsigned short>(port);
    unsigned short cPort = originalPort;
    bool success = false;
    
    while (!success)
    {
        try
        {
            if (_acceptor.is_open())
            {
                _acceptor.close();
            }
            boost::asio::ip::tcp::endpoint ep(boost::asio::ip::tcp::v4(), cPort);
            _acceptor.open(ep.protocol());
            _acceptor.bind(ep);
            _acceptor.listen();
        
            start_accept();
        
            _thread = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&boost::asio::io_service::run, &io_service)));

            _port = boost::lexical_cast<std::string>(cPort);

            success = true;

            std::string onlineMsg = "ORPHEUS communication server '" + _name + "' online on port " + _port;

            std::cerr << std::string(onlineMsg.size(), '-') << std::endl;
            std::cerr << onlineMsg << std::endl;
            std::cerr << std::string(onlineMsg.size(), '-') << std::endl;
            
        }
        catch (std::exception& e)
        {
            std::cerr << "TCP Server :: Thread exception on port " << cPort << " :: " << e.what() << std::endl;
        }
        
        cPort++;
        
        if (cPort-originalPort > 9)
        {
            std::cerr << "TCP Server :: 9 Ports exhausted :: giving up..." << std::endl;
            break;
        }
    }
}

tcp_server::~tcp_server()
{

}

void tcp_server::setManager(boost::weak_ptr<CommunicationManager> mgr)
{
    _manager = mgr;
}

void tcp_server::start_accept()
{
    // Start an accept operation for a new connection.
    boost::shared_ptr<tcp_connection> new_conn(new tcp_connection(_acceptor.get_io_service()));
    _acceptor.async_accept(new_conn->socket(), boost::bind(&tcp_server::handle_accept, this, boost::asio::placeholders::error, new_conn));
}

// Handle completion of a accept operation.
void tcp_server::handle_accept(const boost::system::error_code& e, boost::shared_ptr<tcp_connection> conn)
{
    if (!e)
    {
        // Successfully accepted a new connection.
        // Start operation to read the list
        // of stocks. The connection::async_read() function will automatically
        // decode the data that is read from the underlying socket.

        _connections.push_back(conn);

        conn->setServer(shared_from_this());
        conn->start_read();
    }

    start_accept();
}

void tcp_server::receive(boost::shared_ptr<request> r, std::string remoteIp)
{
    r->execute(_manager, remoteIp);
}


void tcp_server::disconnectAllClients()
{
    for (size_t i=0; i<_connections.size(); ++i)
    {
        boost::system::error_code error;
        _connections[i]->socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, error);
        _connections[i]->socket().close();
    }
    _connections.clear();
}


} } // end of namespace
