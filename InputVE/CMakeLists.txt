# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

set(CMAKE_BUILD_TYPE Debug)

set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")

SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")
SET(ODE_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/ode/ode-0.12")
SET(IRRLICHT_DIR "/home/mihai/Work/libs/irrlicht-1.8")
#SET(OGRE_DIR "/home/mihai/Work/libs/ogre-1.9.0/ogre")


ADD_DEFINITIONS(-DdSINGLE)

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

include("/home/mihai/Work/libs/dlib-18.7/dlib/cmake")

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./include
        ../include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
        ${ODE_PHYSICS_SOURCE_DIR}/include
        ${IRRLICHT_DIR}/include
        #${OGRE_DIR}/include
        #${OGRE_DIR}/OgreMain/include
        #${OGRE_DIR}/Samples/Common/include -lX11 -lXxf86vm -lpthread
        #${OGRE_DIR}/Components/Overlay/include
        /usr/include/OIS

        /usr/include/python2.7
)

LINK_DIRECTORIES(
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
        ${ODE_PHYSICS_SOURCE_DIR}/ode/src/.libs
        ${ODE_PHYSICS_SOURCE_DIR}/drawstuff/src/.libs
        ${IRRLICHT_DIR}/lib/Linux
        #${OGRE_DIR}/lib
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
        #boost_system-mt
        #boost_thread-mt
        boost_system
        boost_thread
        
        #-- ODE --#
        ode
        drawstuff
        fast
        
        #-- IRRLICHT --#
        Irrlicht

        #-- OGRE --#
        #OgreMain
        #OgreOverlay
        #OIS

        #-- Python Module Wrapper --#
        #boost_python-mt-py27
        boost_python-py27
        python2.7

        #-- dlib --#
        dlib
)

IF (WIN32)
	ADD_EXECUTABLE(orpheus-perception

        #Communication package
        ../src/Communication/communicationManager.cpp
        ../src/Communication/tcp_connection.cpp
        ../src/Communication/tcp_server.cpp
        ../src/Communication/tcp_client.cpp
        ../src/Communication/request.cpp
        
        #GoalSystem package
        ../src/GoalSystem/goal.cpp
        
        #Models package
        ../src/Models/model.cpp
        ../src/Models/modelPythonWrapper.cpp
        ../src/Models/modelPermissions.cpp
        #
        ../src/Models/Physics/bulletSimulation.cpp
        #
        ../src/Models/StateMachine/smController.cpp
        #
        ../src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        #
        ../src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        #
        ../src/Models/CLATemporal/claTemporal.cpp
        #
        ../src/Models/KRLS/krls.cpp
        
        #ModelAssignment package
        ../src/ModelAssignment/modelAssignment.cpp
        
        #ModelTraining package
        ../src/ModelTraining/modelTrainer.cpp
        ../src/ModelTraining/trainingSession.cpp

        #Metamodel package
        ../src/Metamodel/perceptualImage.cpp
        ../src/Metamodel/perceptualObject.cpp

        #SimulationEngine package
        ../src/SimulationEngine/simulationEngine.cpp
        ../src/SimulationEngine/simulation.cpp
        ../src/SimulationEngine/simulationLocal.cpp
        ../src/SimulationEngine/simulationRemote.cpp
        ../src/SimulationEngine/simulationLocalStrange.cpp
        ../src/SimulationEngine/simulationController.cpp
        
        #Serialization package
        #../src/Serialization/smartWorldImporter.cpp

        #Tools
        ../src/Tools/base64.cpp
        #../src/Tools/floatPrecision.cpp

        #ValueSpecifications package
        ../src/ValueSpecifications/valueSpecification.cpp
        ../src/ValueSpecifications/boolSpecification.cpp
        ../src/ValueSpecifications/intSpecification.cpp
        ../src/ValueSpecifications/longLongSpecification.cpp
        ../src/ValueSpecifications/floatSpecification.cpp
        ../src/ValueSpecifications/doubleSpecification.cpp
        ../src/ValueSpecifications/stringSpecification.cpp
        ../src/ValueSpecifications/valueBag.cpp
        
        ./src/mainWindow.cpp
        
        ################# test environments #################
        ./src/bullet/bulletPerceptionVE_simple.cpp
        
        ./src/bullet/bulletPerceptionVE_statemachine.cpp
        
        ./src/bullet/Orphy/bulletPerceptionVE_orphy.cpp
        ./src/bullet/Orphy/agent.cpp
        ./src/bullet/Orphy/orphyCat.cpp
        ./src/bullet/Orphy/bird.cpp
        ./src/bullet/Orphy/food.cpp

        #./src/bullet/Orphy2/BaseApplication.cpp
        #./src/bullet/Orphy2/TutorialApplication.cpp
        ./src/bullet/Orphy2/orphyRenderer.cpp
        ./src/bullet/Orphy2/bulletPerceptionVE_orphy2.cpp
        ./src/bullet/Orphy2/agent2.cpp
        ./src/bullet/Orphy2/orphyCat2.cpp
        ./src/bullet/Orphy2/bird2.cpp
        ./src/bullet/Orphy2/food2.cpp
        
        ./src/bullet/bulletPerceptionVE_testCLATemporal.cpp

        ./src/bullet/Orphy3/orphyRenderer.cpp
        ./src/bullet/Orphy3/bulletPerceptionVE_orphy3.cpp
        ./src/bullet/Orphy3/agent3.cpp
        ./src/bullet/Orphy3/orphyCat3.cpp
        ./src/bullet/Orphy3/bird3.cpp
        ./src/bullet/Orphy3/food3.cpp

        ./src/ode/odePerceptionVE.cpp

        ./src/bullet/bulletPerceptionVE_testKRLS.cpp
        #####################################################
        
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
	ADD_EXECUTABLE(orpheus-perception

        #Communication package
        ../src/Communication/communicationManager.cpp
        ../src/Communication/tcp_connection.cpp
        ../src/Communication/tcp_server.cpp
        ../src/Communication/tcp_client.cpp
        ../src/Communication/request.cpp
        
        #GoalSystem package
        ../src/GoalSystem/goal.cpp
        
        #Models package
        ../src/Models/model.cpp
        ../src/Models/modelPythonWrapper.cpp
        ../src/Models/modelPermissions.cpp
        #
        ../src/Models/Physics/bulletSimulation.cpp
        #
        ../src/Models/StateMachine/smController.cpp
        #
        ../src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        #
        ../src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        #
        ../src/Models/CLATemporal/claTemporal.cpp
        #
        ../src/Models/KRLS/krls.cpp
        
        #ModelAssignment package
        ../src/ModelAssignment/modelAssignment.cpp
        
        #ModelTraining package
        ../src/ModelTraining/modelTrainer.cpp
        ../src/ModelTraining/trainingSession.cpp

        #Metamodel package
        ../src/Metamodel/perceptualImage.cpp
        ../src/Metamodel/perceptualObject.cpp

        #SimulationEngine package
        ../src/SimulationEngine/simulationEngine.cpp
        ../src/SimulationEngine/simulation.cpp
        ../src/SimulationEngine/simulationLocal.cpp
        ../src/SimulationEngine/simulationRemote.cpp
        ../src/SimulationEngine/simulationLocalStrange.cpp
        ../src/SimulationEngine/simulationController.cpp
        
        #Serialization package
        #../src/Serialization/smartWorldImporter.cpp

        #Tools
        ../src/Tools/base64.cpp
        #../src/Tools/floatPrecision.cpp
        
        #ValueSpecifications package
        ../src/ValueSpecifications/valueSpecification.cpp
        ../src/ValueSpecifications/boolSpecification.cpp
        ../src/ValueSpecifications/intSpecification.cpp
        ../src/ValueSpecifications/longLongSpecification.cpp
        ../src/ValueSpecifications/floatSpecification.cpp
        ../src/ValueSpecifications/doubleSpecification.cpp
        ../src/ValueSpecifications/stringSpecification.cpp
        ../src/ValueSpecifications/valueBag.cpp

        ./src/mainWindow.cpp
        
        ################# test environments #################
        ./src/bullet/bulletPerceptionVE_simple.cpp
        
        ./src/bullet/bulletPerceptionVE_statemachine.cpp
        
        ./src/bullet/Orphy/bulletPerceptionVE_orphy.cpp
        ./src/bullet/Orphy/agent.cpp
        ./src/bullet/Orphy/orphyCat.cpp
        ./src/bullet/Orphy/bird.cpp
        ./src/bullet/Orphy/food.cpp

        #./src/bullet/Orphy2/BaseApplication.cpp
        #./src/bullet/Orphy2/TutorialApplication.cpp
        ./src/bullet/Orphy2/orphyRenderer.cpp
        ./src/bullet/Orphy2/bulletPerceptionVE_orphy2.cpp
        ./src/bullet/Orphy2/agent2.cpp
        ./src/bullet/Orphy2/orphyCat2.cpp
        ./src/bullet/Orphy2/bird2.cpp
        ./src/bullet/Orphy2/food2.cpp

        ./src/bullet/bulletPerceptionVE_testCLATemporal.cpp

        ./src/bullet/Orphy3/orphyRenderer.cpp
        ./src/bullet/Orphy3/bulletPerceptionVE_orphy3.cpp
        ./src/bullet/Orphy3/agent3.cpp
        ./src/bullet/Orphy3/orphyCat3.cpp
        ./src/bullet/Orphy3/bird3.cpp
        ./src/bullet/Orphy3/food3.cpp
        
        ./src/ode/odePerceptionVE.cpp

        ./src/bullet/bulletPerceptionVE_testKRLS.cpp
        #####################################################
	)
ENDIF()
