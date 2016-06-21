# Windows compilation hasn't really been tested.


cmake_minimum_required(VERSION 2.8)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3")

# You shouldn't have to modify anything below this line 
########################################################

IF (BUILD_FOR_ROBOT) # Aldebaran Nao

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m32")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
add_definitions(-DEIGEN_DONT_VECTORIZE)
add_definitions(-DEIGEN_DISABLE_UNALIGNED_ARRAY_ASSERT)

INCLUDE_DIRECTORIES(
    ./include
    
    #-- Eigen3 headers are required. Assuming we have them somewhere accessible like /usr/local/include --#
    ${BOOST_INC}
    ${EIGEN_INC}
)

LINK_DIRECTORIES(
    #wheee nothing ! :P
    
    ${BOOST_LIB}
    ${NAO_LIB}
)

LINK_LIBRARIES(
    #-- BOOST --#
    boost_system
    boost_thread
    
    #-- dynamic linking --#
    dl
)
ELSE()

set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")

INCLUDE_DIRECTORIES(
    ./include
    
    #-- Eigen3 headers are required. Assuming we have them somewhere accessible like /usr/local/include --#
)

LINK_DIRECTORIES(
    #wheee nothing ! :P
)

LINK_LIBRARIES(
    #-- BOOST --#
    boost_system
    boost_thread
    boost_serialization
    
    #-- dynamic linking --#
    dl
)
ENDIF()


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

LINK_LIBRARIES(
    #-- BOOST --#
    boost_system
    boost_thread
    boost_serialization
    
    ORPHEUS
)

ADD_EXECUTABLE(testCommunication
    ./tests/testCommunication.cpp
)

ADD_EXECUTABLE(testSubscribeToSimulation
    ./tests/testSubscribeToSimulation.cpp
)
