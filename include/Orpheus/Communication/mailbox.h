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

#ifndef ORPHEUS_COMMUNICATION_MAILBOX
#define ORPHEUS_COMMUNICATION_MAILBOX

#include "orpheus_export.h"

#include <boost/thread/thread.hpp>

namespace orpheus {

namespace metamodel {
    class MentalImage;
}

namespace communication {

class ORPHEUS_EXPORT Mailbox
{
public:
    Mailbox();
    virtual ~Mailbox();

    // Subscription MentalImage compartment
    void postSubscriptionMentalImage(boost::shared_ptr<orpheus::metamodel::MentalImage> img);
    boost::shared_ptr<orpheus::metamodel::MentalImage> readNextSubscriptionMentalImage(); // returns next MI in line and removes it from the mailbox
    inline void setSubscriptionMentalImageCapacity(size_t c) { _subscriptionMentalImageCapacity = c; }
    
protected:

private:
    // Subscription MentalImage compartment
    std::vector<boost::shared_ptr<orpheus::metamodel::MentalImage> > _subscriptionMentalImages;
    boost::mutex _subscriptionMentalImageMutex;
    size_t _subscriptionMentalImageCapacity;
    
};

} } // end of namespace

#endif