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

#ifndef ORPHEUS_COMMUNICATION_SUBSCRIPTIONMANAGER
#define ORPHEUS_COMMUNICATION_SUBSCRIPTIONMANAGER

#include "orpheus_export.h"
#include "Orpheus/Metamodel/mentalImage.h"

#include "Orpheus/Communication/tcp_client.h"

#include <boost/thread/thread.hpp>

namespace orpheus {
namespace communication {

class ORPHEUS_EXPORT SubscriptionManager
{
public:
    SubscriptionManager();
    virtual ~SubscriptionManager();

    //visualization
    void addSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client);
    bool hasSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client);
    void removeSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client);
    void transferSubscriptionsFrom(boost::shared_ptr<SubscriptionManager> mgr);

    void feedImageToSubscribers(boost::shared_ptr<orpheus::metamodel::MentalImage>);
    
protected:

private:
    std::vector<boost::shared_ptr<orpheus::communication::tcp_client> > _subscribers;
    boost::mutex _subscriptionMutex;
    
};

} } // end of namespace

#endif