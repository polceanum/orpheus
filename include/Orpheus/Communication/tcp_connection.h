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

#ifndef ORPHEUS_TCP_CONNECTION_HPP
#define ORPHEUS_TCP_CONNECTION_HPP

#include "orpheus_export.h"
#include "Orpheus/Communication/request.h"

#include <boost/asio.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/tuple/tuple.hpp>
#include <boost/weak_ptr.hpp>

#include <iomanip>
#include <string>
#include <sstream>
#include <vector>

namespace orpheus {
namespace communication {

class tcp_server;

// The connection class provides serialization primitives on top of a socket.
/**
 * Each message sent using this class consists of:
 * @li An 8-byte header containing the length of the serialized data in
 * hexadecimal.
 * @li The serialized data.
 */

class ORPHEUS_EXPORT tcp_connection
{
public:

    // Constructor.
    tcp_connection(boost::asio::io_service& io_service) : _socket(io_service)
    {
        
    }

    virtual ~tcp_connection(void)
    {
        //destructor
    }

    // Get the underlying socket. Used for making a connection or for accepting
    // an incoming connection.
    boost::asio::ip::tcp::socket& socket()
    {
        return _socket;
    }

    void start_read()
    {
        async_read(_requestData, boost::bind(&tcp_connection::handle_read, this, boost::asio::placeholders::error));
    }

    // Asynchronously write a data structure to the socket.
    template <typename T, typename Handler>
    void async_write(const T& t, Handler handler)
    {
        // Serialize the data first so we know how large it is.
        std::ostringstream archive_stream;
        boost::archive::text_oarchive archive(archive_stream);
        archive << t;
        _outbound_data = archive_stream.str();

        // Format the header.
        std::ostringstream header_stream;
        header_stream << std::setw(header_length) << std::hex << _outbound_data.size();
        if (!header_stream || header_stream.str().size() != header_length)
        {
            // Something went wrong, inform the caller.
            boost::system::error_code error(boost::asio::error::invalid_argument);
            _socket.get_io_service().post(boost::bind(handler, error));
            return;
        }
        _outbound_header = header_stream.str();

        // Write the serialized data to the socket. We use "gather-write" to send
        // both the header and the data in a single write operation.
        std::vector<boost::asio::const_buffer> buffers;
        buffers.push_back(boost::asio::buffer(_outbound_header));
        buffers.push_back(boost::asio::buffer(_outbound_data));
        boost::asio::async_write(_socket, buffers, handler);
    }

    // Asynchronously read a data structure from the socket.
    template <typename T, typename Handler>
    void async_read(T& t, Handler handler)
    {
        // Issue a read operation to read exactly the number of bytes in a header.
        void (tcp_connection::*f)(const boost::system::error_code&, T&, boost::tuple<Handler>) = &tcp_connection::handle_read_header<T, Handler>;
        boost::asio::async_read(_socket, boost::asio::buffer(_inbound_header), boost::bind(f, this, boost::asio::placeholders::error, boost::ref(t), boost::make_tuple(handler)));
    }

    // Handle a completed read of a message header. The handler is passed using
    // a tuple since boost::bind seems to have trouble binding a function object
    // created using boost::bind as a parameter.
    template <typename T, typename Handler>
    void handle_read_header(const boost::system::error_code& e, T& t, boost::tuple<Handler> handler)
    {
        if (e)
        {
            boost::get<0>(handler)(e);
        }
        else
        {
            // Determine the length of the serialized data.
            std::istringstream is(std::string(_inbound_header, header_length));
            std::size_t inbound_data_size = 0;
            if (!(is >> std::hex >> inbound_data_size))
            {
                // Header doesn't seem to be valid. Inform the caller.
                boost::system::error_code error(boost::asio::error::invalid_argument);
                boost::get<0>(handler)(error);
                return;
            }

            // Start an asynchronous call to receive the data.
            _inbound_data.resize(inbound_data_size);
            void (tcp_connection::*f)(const boost::system::error_code&, T&, boost::tuple<Handler>) = &tcp_connection::handle_read_data<T, Handler>;
            boost::asio::async_read(_socket, boost::asio::buffer(_inbound_data), boost::bind(f, this, boost::asio::placeholders::error, boost::ref(t), handler));
        }
    }

    // Handle a completed read of message data.
    template <typename T, typename Handler>
    void handle_read_data(const boost::system::error_code& e, T& t, boost::tuple<Handler> handler)
    {
        if (e)
        {
            boost::get<0>(handler)(e);
        }
        else
        {
            // Extract the data structure from the data just received.
            try
            {
                std::string archive_data(&_inbound_data[0], _inbound_data.size());
                std::istringstream archive_stream(archive_data);
                boost::archive::text_iarchive archive(archive_stream);
                archive >> t;
            }
            catch (std::exception& e)
            {
                // Unable to decode data.
                boost::system::error_code error(boost::asio::error::invalid_argument);
                boost::get<0>(handler)(error);
                return;
            }

            // Inform caller that data has been received ok.
            boost::get<0>(handler)(e);
        }
    }

    void handle_read(const boost::system::error_code& e);

    inline void setServer(boost::shared_ptr<tcp_server> s) { _server = s; }

private:
    // The underlying socket.
    boost::asio::ip::tcp::socket _socket;

    // The size of a fixed length header.
    enum { header_length = 8 };

    // Holds an outbound header.
    std::string _outbound_header;

    // Holds the outbound data.
    std::string _outbound_data;

    // Holds an inbound header.
    char _inbound_header[header_length];

    // Holds the inbound data.
    std::vector<char> _inbound_data;

    // Polymorphic request data
    boost::shared_ptr<request> _requestData;

    //server to which this is connected
    boost::weak_ptr<tcp_server> _server;
};

} } // end of namespace

#endif
