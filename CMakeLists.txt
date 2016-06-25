# Windows compilation hasn't really been tested.


cmake_minimum_required(VERSION 2.8)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3")

# You shouldn't have to modify anything below this line 
########################################################

LINK_DIRECTORIES(
    ${BOOST_LIB}
)

IF (BUILD_FOR_ROBOT) # Aldebaran Nao
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m32")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
    add_definitions(-DEIGEN_DONT_VECTORIZE)
    add_definitions(-DEIGEN_DISABLE_UNALIGNED_ARRAY_ASSERT)
    
    LINK_DIRECTORIES(
        ${BOOST_LIB}
        ${NAO_LIB}
    )
    
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system
        boost_thread
        boost_serialization
        
        #-- dynamic linking --#
        dl
    )
ELSEIF(WIN32)
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system-vc140-mt-1_59
        boost_thread-vc140-mt-1_59
        boost_serialization-vc140-mt-1_59
    )
    add_definitions(-DBOOST_ALL_DYN_LINK)
    
    add_definitions(-DBUILD_SHARED_LIBS=TRUE)
ELSE() # Linux
    set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")
    
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system
        boost_thread
        boost_serialization
        
        #-- dynamic linking --#
        dl
    )
ENDIF()

INCLUDE_DIRECTORIES(
    ./include
    
    ${BOOST_INC}
    ${EIGEN_INC}
)


ADD_LIBRARY(ORPHEUS SHARED
    
    # Communication package
    ./src/Communication/communicationManager.cpp
    ./src/Communication/tcp_server.cpp
    ./src/Communication/tcp_client.cpp
    ./src/Communication/tcp_connection.cpp
    ./src/Communication/subscriptionManager.cpp
    ./src/Communication/mailbox.cpp
    ./src/Communication/request.cpp
    ./src/Communication/requests/request_test.cpp
    ./src/Communication/requests/request_subscribeToSimulation.cpp
    ./src/Communication/requests/request_sendMentalImage.cpp
    
    # GoalSystem package
    ./src/GoalSystem/goal.cpp
    
    # Models package
    ./src/Models/model.cpp
    ./src/Models/modelPermissions.cpp
    
    # ModelAssignment package
    ./src/ModelAssignment/modelAssignment.cpp
    
    # ModelTraining package
    ./src/ModelTraining/modelTrainer.cpp
    ./src/ModelTraining/trainingSession.cpp
    ./src/ModelTraining/modelFactory.cpp
    ./src/ModelTraining/modelCaching.cpp

    # Metamodel package
    ./src/Metamodel/mentalImage.cpp
    ./src/Metamodel/mentalEntity.cpp

    # SimulationEngine package
    ./src/SimulationEngine/simulationEngine.cpp
    ./src/SimulationEngine/simulation.cpp
    ./src/SimulationEngine/simulationLocal.cpp
    ./src/SimulationEngine/simulationRemote.cpp
    ./src/SimulationEngine/simulationLocalStrange.cpp
    ./src/SimulationEngine/simulationController.cpp
    ./src/SimulationEngine/simulationControllerSingle.cpp
    ./src/SimulationEngine/simulationControllerMulti.cpp
    ./src/SimulationEngine/actionSynthesizer.cpp
    ./src/SimulationEngine/synthesizerPolicy.cpp
    ./src/SimulationEngine/synthesizerPolicyDefault.cpp
    
    # ValueSpecifications package1
    ./src/ValueSpecifications/valueSpecification.cpp
    ./src/ValueSpecifications/boolSpecification.cpp
    ./src/ValueSpecifications/intSpecification.cpp
    ./src/ValueSpecifications/longLongSpecification.cpp
    ./src/ValueSpecifications/floatSpecification.cpp
    ./src/ValueSpecifications/doubleSpecification.cpp
    ./src/ValueSpecifications/stringSpecification.cpp
    ./src/ValueSpecifications/valueBag.cpp
    
    ./src/main.cpp
)

#--------------------------------------------------#

IF (BUILD_FOR_ROBOT) # Aldebaran Nao
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system
        boost_thread
        boost_serialization
        
        ORPHEUS
    )
ELSEIF(WIN32)
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system-vc140-mt-1_59
        boost_thread-vc140-mt-1_59
        boost_serialization-vc140-mt-1_59
        
        ORPHEUS
    )
    
    LINK_DIRECTORIES(
        ${BOOST_LIB}
        ${ORPHEUS_LIB}
    )
    
    add_definitions(-DBOOST_ALL_DYN_LINK)
ELSE() # Linux
    LINK_LIBRARIES(
        #-- BOOST --#
        boost_system
        boost_thread
        boost_serialization
        
        ORPHEUS
    )
ENDIF()

ADD_EXECUTABLE(testCommunication
    ./tests/testCommunication.cpp
)

ADD_EXECUTABLE(testSubscribeToSimulation
    ./tests/testSubscribeToSimulation.cpp
)

target_link_libraries(testCommunication ORPHEUS)
target_link_libraries(testSubscribeToSimulation ORPHEUS)
