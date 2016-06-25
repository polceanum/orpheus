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

#ifndef ORPHEUS_COMMUNICATION_REQUEST_H
#define ORPHEUS_COMMUNICATION_REQUEST_H

#include "orpheus_export.h"

#include <boost/serialization/export.hpp>
#include <boost/serialization/shared_ptr.hpp>

#include <string>

namespace orpheus {
namespace communication {

class CommunicationManager;

class ORPHEUS_EXPORT request
{
public:
    request();
    virtual ~request(void);

    virtual void execute(boost::weak_ptr<CommunicationManager>, std::string remoteIp) = 0; //pure virtual
};

} } // end of namespace

// Serialization
namespace boost {
namespace serialization {

// serialization for class request
template<class Archive>
inline void serialize(Archive & ar, orpheus::communication::request & obj, const unsigned int file_version)
{
    //
}

} } // end of namespace

BOOST_SERIALIZATION_SHARED_PTR(orpheus::communication::request)

#endif
