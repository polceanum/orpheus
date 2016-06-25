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

#ifndef ORPHEUS_TCP_SERVER_H
#define ORPHEUS_TCP_SERVER_H

#include "orpheus_export.h"
#include "Orpheus/Communication/tcp_connection.h" // Must come before boost/serialization headers.
#include "Orpheus/Communication/request.h"

#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/thread/thread.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/enable_shared_from_this.hpp>

#include <iostream>
#include <vector>

namespace orpheus {
namespace communication {

class CommunicationManager;

class ORPHEUS_EXPORT tcp_server : public boost::enable_shared_from_this<tcp_server>
{
public:
    tcp_server(std::string name, boost::asio::io_service& io_service, const std::string& port);
    virtual ~tcp_server(void);

    inline std::string getPort() { return _port; }

    void setManager(boost::weak_ptr<CommunicationManager> mgr);

    void start_accept();
    
    // Handle completion of a accept operation.
    void handle_accept(const boost::system::error_code& e, boost::shared_ptr<tcp_connection> conn);

    // Handle completion of a read operation.
    void handle_read(const boost::system::error_code& e);

    // Receive a polymorphic request from client
    void receive(boost::shared_ptr<request>, std::string remoteIp);

    // Close all incoming connections
    void disconnectAllClients();

private:
    // weak pointer to parent (communication manager)
    boost::weak_ptr<CommunicationManager> _manager;

    // The acceptor object used to accept incoming socket connections.
    boost::asio::ip::tcp::acceptor _acceptor;

    std::vector<boost::shared_ptr<tcp_connection> > _connections;

    // server port
    std::string _port;

    // server thread
    boost::shared_ptr<boost::thread> _thread;

    // server name
    std::string _name;
};

} } // end of namespace

#endif
