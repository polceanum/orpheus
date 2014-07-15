/*
-----------------------------------------------------------------------------
Filename:    TutorialApplication.h
-----------------------------------------------------------------------------

This source file is part of the
   ___                 __    __ _ _    _ 
  /___\__ _ _ __ ___  / / /\ \ (_) | _(_)
 //  // _` | '__/ _ \ \ \/  \/ / | |/ / |
/ \_// (_| | | |  __/  \  /\  /| |   <| |
\___/ \__, |_|  \___|   \/  \/ |_|_|\_\_|
      |___/                              
      Tutorial Framework
      http://www.ogre3d.org/tikiwiki/
-----------------------------------------------------------------------------
*/
#ifndef __TutorialApplication_h_
#define __TutorialApplication_h_

#include "BaseApplication.h"

#include "boost/shared_ptr.hpp"
#include "boost/thread.hpp"
#include "bullet/Orphy2/bulletPerceptionVE_orphy2.h"

class TutorialApplication : public BaseApplication
{
public:
    TutorialApplication(void);
    virtual ~TutorialApplication(void);

    virtual void stepCallback();
    
protected:
    virtual void createScene(void);
    virtual void createCamera(void);
    virtual void createViewports(void);
    
    boost::shared_ptr<boost::thread> _orpheusThread;
    static void _runOrpheus();
    static boost::shared_ptr<orpheus::perception::bullet_orphy2::BulletPerceptionVE> _orpheus;
};

#endif // #ifndef __TutorialApplication_h_
