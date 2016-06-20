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

#include "Orpheus/Communication/requests/request_subscribeToSimulation.h"
BOOST_CLASS_EXPORT(orpheus::communication::request_subscribeToSimulation)

#include "Orpheus/Communication/communicationManager.h"
#include "Orpheus/SimulationEngine/simulationEngine.h"

#include <iostream>

namespace orpheus {
namespace communication {

request_subscribeToSimulation::request_subscribeToSimulation() : simIndex(0)
{
    
}

request_subscribeToSimulation::~request_subscribeToSimulation(void)
{

}

void request_subscribeToSimulation::execute(boost::weak_ptr<CommunicationManager> mgr, std::string remoteIp)
{
    std::cerr << "request_subscribeToSimulation::execute(): " << remoteIp << ":" << port << " sim " << simIndex << std::endl;
    
    boost::shared_ptr<CommunicationManager> manager = mgr.lock();
    if (manager)
    {
    	orpheus::simulation_engine::SimulationEngine::getInstance()->addSubscriber(simIndex, manager->getClient(remoteIp, port));
    }
}

} } // end of namespace
