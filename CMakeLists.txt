# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")

SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

include("/home/mihai/Work/libs/dlib-18.7/dlib/cmake")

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
    bulletopenglsupport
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

    #-- dlib --#
    dlib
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
        #
        ./src/Models/StateMachine/smController.cpp
        #
        ./src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        #
        ./src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        #
        ./src/Models/CLATemporal/claTemporal.cpp
        #
        ./src/Models/KRLS/krls.cpp
        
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
        #
        ./src/Models/StateMachine/smController.cpp
        #
        ./src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        #
        ./src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ./src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        #
        ./src/Models/CLATemporal/claTemporal.cpp
        #
        ./src/Models/KRLS/krls.cpp
        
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
	)
ENDIF()
