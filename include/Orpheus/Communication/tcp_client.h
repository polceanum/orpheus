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

#ifndef ORPHEUS_TCP_CLIENT_H
#define ORPHEUS_TCP_CLIENT_H

#include "orpheus_export.h"
#include "Orpheus/Communication/tcp_connection.h" // Must come before boost/serialization headers.
#include "Orpheus/Communication/request.h"

#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include <boost/serialization/vector.hpp>

#include <iostream>
#include <vector>

namespace orpheus {
namespace communication {

class ORPHEUS_EXPORT tcp_client
{
public:
    tcp_client(boost::asio::io_service& io_service);
    virtual ~tcp_client(void);

    void connect(const std::string& host, const std::string& port);
    bool is_connected();
    void reconnect();
    void disconnect();

    // Send polymorphic request
    void sendRequest(boost::shared_ptr<const request> req);

    inline std::string getHost() { return _host; }
    inline std::string getPort() { return _port; }
    
    // Handle completion of a connect operation.
    void handle_connect(const boost::system::error_code& e);

    // Handle completion of a write operation.
    void handle_write(const boost::system::error_code& e, boost::shared_ptr<tcp_connection> conn);

private:
    // The connection to the server.
    boost::shared_ptr<tcp_connection> _connection;

    boost::asio::ip::tcp::resolver _resolver;
    std::string _host;
    std::string _port;
};

} } // end of namespace

#endif
