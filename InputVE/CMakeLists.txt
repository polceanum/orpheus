# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

set(CMAKE_BUILD_TYPE Debug)

set (CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm -lpthread")

SET(ORPHEUS_DIR "/home/mihai/Work/ORPHEUS/ORPHEUS")
SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")
SET(ODE_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/ode/ode-0.12")
SET(IRRLICHT_DIR "/home/mihai/Work/libs/irrlicht-1.8")
#SET(OGRE_DIR "/home/mihai/Work/libs/ogre-1.9.0/ogre")


ADD_DEFINITIONS(-DdSINGLE)

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

#include("/home/mihai/Work/libs/dlib-18.7/dlib/cmake")

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./include
    ${ORPHEUS_DIR}/include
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
    ${ORPHEUS_DIR}/../qtcreator-main-build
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
    
    #-- ORPHEUS --#
    ORPHEUS
    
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
    #dlib
)

IF (WIN32)
	ADD_EXECUTABLE(orpheus-perception
        
        ################# test environments #################
        #./src/bullet/bulletPerceptionVE_simple.cpp
        
        #./src/bullet/bulletPerceptionVE_statemachine.cpp
        
        #./src/bullet/Orphy/bulletPerceptionVE_orphy.cpp
        #./src/bullet/Orphy/agent.cpp
        #./src/bullet/Orphy/orphyCat.cpp
        #./src/bullet/Orphy/bird.cpp
        #./src/bullet/Orphy/food.cpp

        #./src/bullet/Orphy2/BaseApplication.cpp
        #./src/bullet/Orphy2/TutorialApplication.cpp
        #./src/bullet/Orphy2/orphyRenderer.cpp
        #./src/bullet/Orphy2/bulletPerceptionVE_orphy2.cpp
        #./src/bullet/Orphy2/agent2.cpp
        #./src/bullet/Orphy2/orphyCat2.cpp
        #./src/bullet/Orphy2/bird2.cpp
        #./src/bullet/Orphy2/food2.cpp
        
        #./src/bullet/bulletPerceptionVE_testCLATemporal.cpp

        ./src/bullet/Orphy3/orphyRenderer.cpp
        ./src/bullet/Orphy3/bulletPerceptionVE_orphy3.cpp
        ./src/bullet/Orphy3/agent3.cpp
        ./src/bullet/Orphy3/orphyCat3.cpp
        ./src/bullet/Orphy3/bird3.cpp
        ./src/bullet/Orphy3/food3.cpp
        ./src/bullet/Orphy3/catchGoal.cpp

        #./src/ode/odePerceptionVE.cpp

        ./src/bullet/bulletPerceptionVE_testKRLS.cpp
        #####################################################
        
        ./src/mainWindow.cpp
        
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
        
        ################# test environments #################
        #./src/bullet/bulletPerceptionVE_simple.cpp
        
        #./src/bullet/bulletPerceptionVE_statemachine.cpp
        
        #./src/bullet/Orphy/bulletPerceptionVE_orphy.cpp
        #./src/bullet/Orphy/agent.cpp
        #./src/bullet/Orphy/orphyCat.cpp
        #./src/bullet/Orphy/bird.cpp
        #./src/bullet/Orphy/food.cpp

        #./src/bullet/Orphy2/BaseApplication.cpp
        #./src/bullet/Orphy2/TutorialApplication.cpp
        #./src/bullet/Orphy2/orphyRenderer.cpp
        #./src/bullet/Orphy2/bulletPerceptionVE_orphy2.cpp
        #./src/bullet/Orphy2/agent2.cpp
        #./src/bullet/Orphy2/orphyCat2.cpp
        #./src/bullet/Orphy2/bird2.cpp
        #./src/bullet/Orphy2/food2.cpp
        #./src/bullet/Orphy2/catController.cpp
        
        #./src/bullet/bulletPerceptionVE_testCLATemporal.cpp
        
        ./include/bullet/Orphy3/orphyRenderer.h
        ./src/bullet/Orphy3/orphyRenderer.cpp
        ./include/bullet/Orphy3/bulletPerceptionVE_orphy3.h
        ./src/bullet/Orphy3/bulletPerceptionVE_orphy3.cpp
        ./include/bullet/Orphy3/agent3.h
        ./src/bullet/Orphy3/agent3.cpp
        ./include/bullet/Orphy3/orphyCat3.h
        ./src/bullet/Orphy3/orphyCat3.cpp
        ./include/bullet/Orphy3/bird3.h
        ./src/bullet/Orphy3/bird3.cpp
        ./include/bullet/Orphy3/food3.h
        ./src/bullet/Orphy3/food3.cpp
        ./include/bullet/Orphy3/catchGoal.h
        ./src/bullet/Orphy3/catchGoal.cpp

        #./src/ode/odePerceptionVE.cpp

        #./src/bullet/bulletPerceptionVE_testKRLS.cpp
        #####################################################
        
        ./src/mainWindow.cpp
	)
ENDIF()
