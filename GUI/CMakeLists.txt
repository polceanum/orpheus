# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
        ./include
	../include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
)

LINK_DIRECTORIES(
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
)

LINK_LIBRARIES(
	#OpenGLSupport
        bulletopenglsupport
	BulletDynamics
	BulletSoftBody
	BulletCollision
	BulletWorldImporter
	BulletFileLoader
	LinearMath
	glut
	GL
	GLU
	boost_system-mt
	boost_thread-mt
)

IF (WIN32)
	ADD_EXECUTABLE(orpheusGUI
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
        ../src/Models/modelPermissions.cpp
        ../src/Models/Physics/bulletSimulation.cpp
        ../src/Models/StateMachine/smController.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        
        #ModelAssignment package
        ../src/ModelAssignment/modelAssignment.cpp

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
                ./src/displayEngine.cpp
		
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
	ADD_EXECUTABLE(orpheusGUI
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
        ../src/Models/modelPermissions.cpp
        ../src/Models/Physics/bulletSimulation.cpp
        ../src/Models/StateMachine/smController.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/agent.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/bird.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/food.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids/orphyCat.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/agent2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/bird2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/food2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.cpp
        ../src/Models/ReactiveBehavior/NonLearningBoids2/visionTest2.cpp
        
        #ModelAssignment package
        ../src/ModelAssignment/modelAssignment.cpp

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
                ./src/displayEngine.cpp
	)
ENDIF()
