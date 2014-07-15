/*
-----------------------------------------------------------------------------
Filename:    TutorialApplication.cpp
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
#include "bullet/Orphy2/TutorialApplication.h"

#include "Communication/communicationManager.h"

boost::shared_ptr<orpheus::perception::bullet_orphy2::BulletPerceptionVE> TutorialApplication::_orpheus;

//-------------------------------------------------------------------------------------
TutorialApplication::TutorialApplication(void)
{
}
//-------------------------------------------------------------------------------------
TutorialApplication::~TutorialApplication(void)
{
}

//-------------------------------------------------------------------------------------

void TutorialApplication::stepCallback()
{
    //_orpheus->step(0.0f, false);
    
    
}

void TutorialApplication::_runOrpheus()
{
    std::cerr << " HELLO !!! " << std::endl;
    std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
    
	while (true)
	{
        TutorialApplication::_orpheus->step(0.0f, false);
	}
}

void TutorialApplication::createCamera(void)
{
    // create the camera
    mCamera = mSceneMgr->createCamera("PlayerCam");
    
    // set its position, direction  
    mCamera->setPosition(Ogre::Vector3(0,10,500));
    mCamera->lookAt(Ogre::Vector3(0,0,0));
    
    // set the near clip distance
    mCamera->setNearClipDistance(5);
    
    mCameraMan = new OgreBites::SdkCameraMan(mCamera);   // create a default camera controller
}

void TutorialApplication::createViewports(void)
{
    // Create one viewport, entire window
    Ogre::Viewport* vp = mWindow->addViewport(mCamera);
    vp->setBackgroundColour(Ogre::ColourValue(0,0,0));
    // Alter the camera aspect ratio to match the viewport
    mCamera->setAspectRatio(Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));    
}

void TutorialApplication::createScene(void)
{
    // create your scene here :)
    
    mSceneMgr->setAmbientLight(Ogre::ColourValue(0.5, 0.5, 0.5));
    mSceneMgr->setShadowTechnique(Ogre::SHADOWTYPE_STENCIL_ADDITIVE);
    //mSceneMgr->setShadowTechnique(Ogre::SHADOWTYPE_TEXTURE_ADDITIVE);
    
 
    Ogre::Entity* entNinja = mSceneMgr->createEntity("Ninja", "Cat.mesh");
    //Ogre::Entity* entNinja = mSceneMgr->createEntity("Ninja", "Cat.MESH");
    Ogre::SceneNode* node = mSceneMgr->getRootSceneNode()->createChildSceneNode();
    entNinja->setCastShadows(true);
    
    node->attachObject(entNinja);
 
    Ogre::Plane plane(Ogre::Vector3::UNIT_Y, 0);
 
    Ogre::MeshManager::getSingleton().createPlane("ground", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, plane, 1500, 1500, 20, 20, true, 1, 5, 5, Ogre::Vector3::UNIT_Z);
 
    Ogre::Entity* entGround = mSceneMgr->createEntity("GroundEntity", "ground");
    mSceneMgr->getRootSceneNode()->createChildSceneNode()->attachObject(entGround);
 
    entGround->setMaterialName("Examples/Rockwall");
    entGround->setCastShadows(false);
 
    Ogre::Light* directionalLight = mSceneMgr->createLight("directionalLight");
    directionalLight->setType(Ogre::Light::LT_DIRECTIONAL);
    directionalLight->setDiffuseColour(Ogre::ColourValue(0.8, 0.8, 0.8));
    directionalLight->setSpecularColour(Ogre::ColourValue(0.8, 0.8, 0.8));
    directionalLight->setDirection(Ogre::Vector3( 0, -1, 1 )); 
    
    //-----------------
    _orpheus = boost::shared_ptr<orpheus::perception::bullet_orphy2::BulletPerceptionVE>(new orpheus::perception::bullet_orphy2::BulletPerceptionVE(5.5f));
    _orpheus->initialize();
    _orpheus->createScene();
    _orpheusThread = boost::shared_ptr<boost::thread>(new boost::thread(boost::bind(&TutorialApplication::_runOrpheus)));
}
