# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")

SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
    /usr/include/python2.7
)

LINK_DIRECTORIES(
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
)

LINK_LIBRARIES(
    #-- BULLET --#
    #OpenGLSupport
    #bulletopenglsupport
    BulletDynamics
    BulletSoftBody
    BulletCollision
    BulletWorldImporter
    BulletFileLoader
    LinearMath

    #-- OpenGL --#
    glut
    GL
    GLU

    #-- BOOST --#
    boost_system
    boost_thread

    #-- Python Module Wrapper --#
    boost_python-py27
    python2.7
)

IF (WIN32)
	ADD_LIBRARY(ORPHEUS SHARED
        
        #Communication package
        ./src/Communication/communicationManager.cpp
        ./src/Communication/tcp_connection.cpp
        ./src/Communication/tcp_server.cpp
        ./src/Communication/tcp_client.cpp
        ./src/Communication/request.cpp
        
        #GoalSystem package
        ./src/GoalSystem/goal.cpp
        
        #Models package
        ./src/Models/model.cpp
        ./src/Models/modelPythonWrapper.cpp
        ./src/Models/modelPermissions.cpp
        #
        ./src/Models/Physics/bulletSimulation.cpp
        
        #ModelAssignment package
        ./src/ModelAssignment/modelAssignment.cpp
        
        #ModelTraining package
        ./src/ModelTraining/modelTrainer.cpp
        ./src/ModelTraining/trainingSession.cpp
        ./src/ModelTraining/modelFactory.cpp

        #Metamodel package
        ./src/Metamodel/perceptualImage.cpp
        ./src/Metamodel/perceptualObject.cpp

        #SimulationEngine package
        ./src/SimulationEngine/simulationEngine.cpp
        ./src/SimulationEngine/simulation.cpp
        ./src/SimulationEngine/simulationLocal.cpp
        ./src/SimulationEngine/simulationRemote.cpp
        ./src/SimulationEngine/simulationLocalStrange.cpp
        ./src/SimulationEngine/simulationController.cpp
        
        #Serialization package
        #./src/Serialization/smartWorldImporter.cpp

        #Tools
        ./src/Tools/base64.cpp
        #./src/Tools/floatPrecision.cpp

        #ValueSpecifications package
        ./src/ValueSpecifications/valueSpecification.cpp
        ./src/ValueSpecifications/boolSpecification.cpp
        ./src/ValueSpecifications/intSpecification.cpp
        ./src/ValueSpecifications/longLongSpecification.cpp
        ./src/ValueSpecifications/floatSpecification.cpp
        ./src/ValueSpecifications/doubleSpecification.cpp
        ./src/ValueSpecifications/stringSpecification.cpp
        ./src/ValueSpecifications/valueBag.cpp
        
        ./src/main.cpp
        
        ${BULLET_PHYSICS_SOURCE_DIR}/build/bullet.rc
	)
	
	IF (WIN32)
		IF (NOT INTERNAL_CREATE_DISTRIBUTABLE_MSVC_PROJECTFILES)
			IF (CMAKE_CL_64)
				ADD_CUSTOM_COMMAND(
					TARGET AppForkLiftDemo
					POST_BUILD
					COMMAND ${CMAKE_COMMAND} ARGS -E copy_if_different ${BULLET_PHYSICS_SOURCE_DIR}/glut64.dll ${CMAKE_CURRENT_BINARY_DIR}
				)
			ELSE(CMAKE_CL_64)
				ADD_CUSTOM_COMMAND(
					TARGET AppForkLiftDemo
					POST_BUILD
					COMMAND ${CMAKE_COMMAND} ARGS -E copy_if_different ${BULLET_PHYSICS_SOURCE_DIR}/GLUT32.DLL ${CMAKE_CURRENT_BINARY_DIR}
				)
			ENDIF(CMAKE_CL_64)
		ENDIF (NOT INTERNAL_CREATE_DISTRIBUTABLE_MSVC_PROJECTFILES)
	ENDIF(WIN32)
	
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
        ./include/Models/modelPythonWrapper.h
        ./src/Models/modelPythonWrapper.cpp
        ./include/Models/modelPermissions.h
        ./src/Models/modelPermissions.cpp
        #
        ./include/Models/Physics/bulletSimulation.h
        ./src/Models/Physics/bulletSimulation.cpp
        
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
        
        #Serialization package
        #./src/Serialization/smartWorldImporter.cpp

        #Tools
        ./include/Tools/base64.h
        ./src/Tools/base64.cpp
        #./src/Tools/floatPrecision.cpp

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
