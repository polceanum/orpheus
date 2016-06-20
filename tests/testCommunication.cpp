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
#include <Orpheus/Communication/requests/request_test.h>

int main(int argc,char** argv)
{
    boost::shared_ptr<orpheus::communication::CommunicationManager> bob = orpheus::communication::CommunicationManager::getInstance("Bob"); //start server Bob
    boost::shared_ptr<orpheus::communication::CommunicationManager> alice = orpheus::communication::CommunicationManager::getInstance("Alice"); //start server Alice
    
    //orpheus::communication::request req;
    boost::shared_ptr<orpheus::communication::request_test> req = boost::shared_ptr<orpheus::communication::request_test>(new orpheus::communication::request_test());
    int nr = 0;
    
    for (int i=0; i<43; ++i)
    {
        req->msg = "hello world "+boost::lexical_cast<std::string>(nr);
        std::cerr << "msg = " << req->msg << std::endl;
        bob->getClient("127.0.0.1", alice->getServer()->getPort())->sendRequest(req);
        boost::this_thread::sleep_for(boost::chrono::milliseconds(10));
        std::cerr << "---" << std::endl;
        nr++;
    }
    
    boost::this_thread::sleep_for(boost::chrono::milliseconds(1000));

    return 0;
}

