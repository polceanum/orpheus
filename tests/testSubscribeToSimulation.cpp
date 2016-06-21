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

#include <Orpheus/Communication/communicationManager.h>
#include <Orpheus/SimulationEngine/simulationEngine.h>
#include <Orpheus/SimulationEngine/simulationLocal.h>
#include <Orpheus/Metamodel/mentalImage.h>
#include <Orpheus/Communication/requests/request_subscribeToSimulation.h>

using namespace orpheus::communication;
using namespace orpheus::simulation_engine;
using namespace orpheus::metamodel;

int main(int argc,char** argv)
{
    // We have two servers: Bob and Alice
    boost::shared_ptr<CommunicationManager> bob = CommunicationManager::getInstance("Bob"); //start server Bob
    boost::shared_ptr<CommunicationManager> alice = CommunicationManager::getInstance("Alice"); //start server Alice
    
    // Even if in this case Bob has direct access to the mental simulation, he subscribes to Alice to get the mental images from that simulation
    boost::shared_ptr<request_subscribeToSimulation> req = boost::shared_ptr<request_subscribeToSimulation>(new request_subscribeToSimulation());
    req->port = bob->getServer()->getPort(); // add Bob's server port (IP is inferred automatically)
    req->simIndex = 0; // get simulation index 0
    bob->getClient("127.0.0.1", alice->getServer()->getPort())->sendRequest(req);

    boost::this_thread::sleep_for(boost::chrono::milliseconds(1000));
    
    // We create a local mental simulation
    boost::shared_ptr<MentalImage> img = boost::shared_ptr<MentalImage>(new MentalImage());
    boost::shared_ptr<SimulationLocal> sim = boost::shared_ptr<SimulationLocal>(new SimulationLocal(img));
    sim->setMaxRunTime(1.0); //run for 1 virtual second
    sim->setStepSize(0.01); //step size of 10 milliseconds
    sim->setDebugProcessingTimeOutput(true); //output real computation time of simulation
    sim->setSubscriberFeedInterval(0); //send as soon as image is produced
    sim->start();
    SimulationEngine::getInstance()->addSimulation(sim);

    while (true)
    {
        boost::shared_ptr<MentalImage> img = bob->getMailbox()->readNextSubscriptionMentalImage();
        if (img)
        {
            std::cerr << "Bob: received MentalImage with virtual time: " << img->getCurrentVirtualTime() << std::endl;
        }
        boost::this_thread::sleep_for(boost::chrono::milliseconds(1));
    }

    return 0;
}

