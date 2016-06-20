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

#include "Orpheus/Communication/tcp_connection.h"

#include "Orpheus/Communication/tcp_server.h"

#include <iostream>

namespace orpheus {
namespace communication {

// Handle completion of a read operation.
void tcp_connection::handle_read(const boost::system::error_code& e)
{
    if (!e)
    {
        boost::shared_ptr<tcp_server> serv = _server.lock();
        if (serv)
        {
            serv->receive(_requestData, _socket.remote_endpoint().address().to_string());
        }
        else
        {
            std::cerr << "tcp_connection: Server reference lost." << std::endl;
        }

        start_read();
    }
    else
    {
        // An error occurred.
        std::cerr << "tcp_connection: " << e.message() << std::endl;
    }
}

} } // end of namespace
