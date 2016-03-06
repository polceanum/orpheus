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
    
    #-- dynamic linking --#
    dl
)
ENDIF()

IF (WIN32)
	ADD_LIBRARY(ORPHEUS SHARED
        
        #Communication package
        ./include/Communication/communicationManager.h
        ./src/Communication/communicationManager.cpp
        ./include/Communication/tcp_connection.h
        ./src/Communication/tcp_connection.cpp
        ./include/Communication/tcp_server.h
        ./src/Communication/tcp_server.cpp
        ./include/Communication/tcp_client.h
        ./src/Communication/tcp_client.cpp
        ./include/Communication/request.h
        ./src/Communication/request.cpp
        
        #GoalSystem package
        ./include/GoalSystem/goal.h
        ./src/GoalSystem/goal.cpp
        
        #Models package
        ./include/Models/model.h
        ./src/Models/model.cpp
        ./include/Models/modelPermissions.h
        ./src/Models/modelPermissions.cpp
        
        #ModelAssignment package
        ./include/ModelAssignment/modelAssignment.h
        ./src/ModelAssignment/modelAssignment.cpp
        
        #ModelTraining package
        ./include/ModelTraining/modelTrainer.h
        ./src/ModelTraining/modelTrainer.cpp
        ./include/ModelTraining/trainingSession.h
        ./src/ModelTraining/trainingSession.cpp
        ./include/ModelTraining/modelFactory.h
        ./src/ModelTraining/modelFactory.cpp
        ./include/ModelTraining/modelCaching.h
        ./src/ModelTraining/modelCaching.cpp

        #Metamodel package
        ./include/Metamodel/mentalImage.h
        ./src/Metamodel/mentalImage.cpp
        ./include/Metamodel/mentalEntity.h
        ./src/Metamodel/mentalEntity.cpp

        #SimulationEngine package
        ./include/SimulationEngine/simulationEngine.h
        ./src/SimulationEngine/simulationEngine.cpp
        ./include/SimulationEngine/simulation.h
        ./src/SimulationEngine/simulation.cpp
        ./include/SimulationEngine/simulationLocal.h
        ./src/SimulationEngine/simulationLocal.cpp
        ./include/SimulationEngine/simulationRemote.h
        ./src/SimulationEngine/simulationRemote.cpp
        ./include/SimulationEngine/simulationLocalStrange.h
        ./src/SimulationEngine/simulationLocalStrange.cpp
        ./include/SimulationEngine/simulationController.h
        ./src/SimulationEngine/simulationController.cpp
        ./include/SimulationEngine/simulationControllerSingle.h
        ./src/SimulationEngine/simulationControllerSingle.cpp
        ./include/SimulationEngine/simulationControllerMulti.h
        ./src/SimulationEngine/simulationControllerMulti.cpp
        ./include/SimulationEngine/actionSynthesizer.h
        ./src/SimulationEngine/actionSynthesizer.cpp
        ./include/SimulationEngine/synthesizerPolicy.h
        ./src/SimulationEngine/synthesizerPolicy.cpp
        ./include/SimulationEngine/synthesizerPolicyDefault.h
        ./src/SimulationEngine/synthesizerPolicyDefault.cpp
        
        #Tools
        ./include/Tools/base64.h
        ./src/Tools/base64.cpp

        #ValueSpecifications package
        ./include/ValueSpecifications/valueSpecification.h
        ./src/ValueSpecifications/valueSpecification.cpp
        ./include/ValueSpecifications/boolSpecification.h
        ./src/ValueSpecifications/boolSpecification.cpp
        ./include/ValueSpecifications/intSpecification.h
        ./src/ValueSpecifications/intSpecification.cpp
        ./include/ValueSpecifications/longLongSpecification.h
        ./src/ValueSpecifications/longLongSpecification.cpp
        ./include/ValueSpecifications/floatSpecification.h
        ./src/ValueSpecifications/floatSpecification.cpp
        ./include/ValueSpecifications/doubleSpecification.h
        ./src/ValueSpecifications/doubleSpecification.cpp
        ./include/ValueSpecifications/stringSpecification.h
        ./src/ValueSpecifications/stringSpecification.cpp
        ./include/ValueSpecifications/valueBag.h
        ./src/ValueSpecifications/valueBag.cpp
        
        ./src/main.cpp
	)
	
ELSE()
	ADD_LIBRARY(ORPHEUS SHARED
	
        #Communication package
        ./include/Communication/communicationManager.h
        ./src/Communication/communicationManager.cpp
        ./include/Communication/tcp_connection.h
        ./src/Communication/tcp_connection.cpp
        ./include/Communication/tcp_server.h
        ./src/Communication/tcp_server.cpp
        ./include/Communication/tcp_client.h
        ./src/Communication/tcp_client.cpp
        ./include/Communication/request.h
        ./src/Communication/request.cpp
        
        #GoalSystem package
        ./include/GoalSystem/goal.h
        ./src/GoalSystem/goal.cpp
        
        #Models package
        ./include/Models/model.h
        ./src/Models/model.cpp
        ./include/Models/modelPermissions.h
        ./src/Models/modelPermissions.cpp
        
        #ModelAssignment package
        ./include/ModelAssignment/modelAssignment.h
        ./src/ModelAssignment/modelAssignment.cpp
        
        #ModelTraining package
        ./include/ModelTraining/modelTrainer.h
        ./src/ModelTraining/modelTrainer.cpp
        ./include/ModelTraining/trainingSession.h
        ./src/ModelTraining/trainingSession.cpp
        ./include/ModelTraining/modelFactory.h
        ./src/ModelTraining/modelFactory.cpp
        ./include/ModelTraining/modelCaching.h
        ./src/ModelTraining/modelCaching.cpp

        #Metamodel package
        ./include/Metamodel/mentalImage.h
        ./src/Metamodel/mentalImage.cpp
        ./include/Metamodel/mentalEntity.h
        ./src/Metamodel/mentalEntity.cpp

        #SimulationEngine package
        ./include/SimulationEngine/simulationEngine.h
        ./src/SimulationEngine/simulationEngine.cpp
        ./include/SimulationEngine/simulation.h
        ./src/SimulationEngine/simulation.cpp
        ./include/SimulationEngine/simulationLocal.h
        ./src/SimulationEngine/simulationLocal.cpp
        ./include/SimulationEngine/simulationRemote.h
        ./src/SimulationEngine/simulationRemote.cpp
        ./include/SimulationEngine/simulationLocalStrange.h
        ./src/SimulationEngine/simulationLocalStrange.cpp
        ./include/SimulationEngine/simulationController.h
        ./src/SimulationEngine/simulationController.cpp
        ./include/SimulationEngine/simulationControllerSingle.h
        ./src/SimulationEngine/simulationControllerSingle.cpp
        ./include/SimulationEngine/simulationControllerMulti.h
        ./src/SimulationEngine/simulationControllerMulti.cpp
        ./include/SimulationEngine/actionSynthesizer.h
        ./src/SimulationEngine/actionSynthesizer.cpp
        ./include/SimulationEngine/synthesizerPolicy.h
        ./src/SimulationEngine/synthesizerPolicy.cpp
        ./include/SimulationEngine/synthesizerPolicyDefault.h
        ./src/SimulationEngine/synthesizerPolicyDefault.cpp
        
        #Tools
        ./include/Tools/base64.h
        ./src/Tools/base64.cpp

        #ValueSpecifications package
        ./include/ValueSpecifications/valueSpecification.h
        ./src/ValueSpecifications/valueSpecification.cpp
        ./include/ValueSpecifications/boolSpecification.h
        ./src/ValueSpecifications/boolSpecification.cpp
        ./include/ValueSpecifications/intSpecification.h
        ./src/ValueSpecifications/intSpecification.cpp
        ./include/ValueSpecifications/longLongSpecification.h
        ./src/ValueSpecifications/longLongSpecification.cpp
        ./include/ValueSpecifications/floatSpecification.h
        ./src/ValueSpecifications/floatSpecification.cpp
        ./include/ValueSpecifications/doubleSpecification.h
        ./src/ValueSpecifications/doubleSpecification.cpp
        ./include/ValueSpecifications/stringSpecification.h
        ./src/ValueSpecifications/stringSpecification.cpp
        ./include/ValueSpecifications/valueBag.h
        ./src/ValueSpecifications/valueBag.cpp
        
        ./src/main.cpp
	)
ENDIF()
