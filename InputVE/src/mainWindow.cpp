#include "Communication/communicationManager.h"

#include <unistd.h>

//-----------------------//
//#define BULLET_SIMPLE
//#define BULLET_STATEMACHINE
//#define BULLET_ORPHY
//#define BULLET_ORPHY2
//#define ODE_SIMPLE
//#define BULLET_TESTCLATEMPORAL
#define BULLET_ORPHY3
//#define BULLET_TESTKRLS
//-----------------------//

#ifdef BULLET_SIMPLE
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/bulletPerceptionVE_simple.h"
#endif

#ifdef BULLET_STATEMACHINE
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/bulletPerceptionVE_statemachine.h"
#endif

#ifdef BULLET_ORPHY
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/Orphy/bulletPerceptionVE_orphy.h"
#endif

#ifdef BULLET_ORPHY2
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/Orphy2/orphyRenderer.h"
    #include "bullet/Orphy2/bulletPerceptionVE_orphy2.h"
    //#include "bullet/Orphy2/TutorialApplication.h"
#endif

#ifdef ODE_SIMPLE
    #include "ode/odePerceptionVE.h"
#endif

#ifdef BULLET_TESTCLATEMPORAL
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/bulletPerceptionVE_testCLATemporal.h"
#endif

#ifdef BULLET_ORPHY3
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/Orphy3/orphyRenderer.h"
    #include "bullet/Orphy3/bulletPerceptionVE_orphy3.h"
#endif

#ifdef BULLET_TESTKRLS
    #include "GlutStuff.h"
    #include "btBulletDynamicsCommon.h"
    #include "LinearMath/btHashMap.h"
    #include "bullet/bulletPerceptionVE_testKRLS.h"
#endif

int main(int argc,char** argv)
{
	std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
	
#ifdef BULLET_SIMPLE
    orpheus::perception::bullet_simple::BulletPerceptionVE ccdDemo(1.0f); //perception delay
    ccdDemo.initialize();
    ccdDemo.setSimulationSpeed(1.f);
    //ccdDemo.save();
    //ccdDemo.load("testFile.bullet");
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Test cubes",&ccdDemo);
#endif
    
#ifdef BULLET_STATEMACHINE
    orpheus::perception::bullet_statemachine::BulletPerceptionVE ccdDemo(10.0f); //perception delay
    ccdDemo.initialize();
    ccdDemo.setSimulationSpeed(1.f);
    //ccdDemo.save();
    //ccdDemo.load("testFile.bullet");
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Test state machine",&ccdDemo);
#endif
    
#ifdef BULLET_ORPHY
    orpheus::perception::bullet_orphy::BulletPerceptionVE ccdDemo(0.5f); //perception delay
    ccdDemo.initialize();
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Orphy the cat 1.0",&ccdDemo);
#endif
    
#ifdef BULLET_ORPHY2
    bool prettyGraphics = false;
    if (prettyGraphics)
    {
        orpheus::perception::bullet_orphy2::OrphyRenderer ccdDemo;
        return ccdDemo.run();
    }
    else
    {
        orpheus::perception::bullet_orphy2::BulletPerceptionVE ccdDemo(0.5f); //perception delay
        ccdDemo.initialize();
        ccdDemo.createScene();
        
        return glutmain(argc, argv,1024,600,"ORPHEUS :: Orphy the cat 2.0",&ccdDemo);
    }
    
    //friggin ogre...
    /*
    TutorialApplication app;

    try
    {
        app.go();
    }
    catch( Ogre::Exception& e )
    {
        std::cerr << "An exception has occured: " << e.getFullDescription().c_str() << std::endl;
    }
    */
#endif
    
#ifdef ODE_SIMPLE
    // run simulation
    dsSimulationLoop (argc,argv,1024,600,orpheus::perception::ode_simple::initializeODE(1.0f)); //perception delay
    
    dJointGroupDestroy (orpheus::perception::ode_simple::contactgroup);
    dSpaceDestroy (orpheus::perception::ode_simple::space);
    dWorldDestroy (orpheus::perception::ode_simple::world);
    dCloseODE();
    return 0;
#endif
    
#ifdef BULLET_TESTCLATEMPORAL
    orpheus::perception::bullet_testCLATemporal::BulletPerceptionVE ccdDemo(0.05f); //perception delay
    ccdDemo.initialize();
    ccdDemo.setSimulationSpeed(1.f);
    //ccdDemo.save();
    //ccdDemo.load("testFile.bullet");
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Test CLA Temporal",&ccdDemo);
#endif
    
#ifdef BULLET_ORPHY3
    bool prettyGraphics = false;
    if (prettyGraphics)
    {
        orpheus::perception::bullet_orphy3::OrphyRenderer ccdDemo;
        return ccdDemo.run();
    }
    else
    {
        orpheus::perception::bullet_orphy3::BulletPerceptionVE ccdDemo(0.0f); //perception delay
        ccdDemo.initialize();
        ccdDemo.createScene();
        
        return glutmain(argc, argv,1024,600,"ORPHEUS :: Orphy the cat 3.0",&ccdDemo);
    }
#endif
    
#ifdef BULLET_TESTKRLS
    orpheus::perception::bullet_testKRLS::BulletPerceptionVE ccdDemo(0.05f); //perception delay
    ccdDemo.initialize();
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Test KRLS",&ccdDemo);
#endif
}

