#include "bullet/Orphy3/orphyRenderer.h"

#include "bullet/Orphy3/bulletPerceptionVE_orphy3.h"

/** Example 001 HelloWorld

This Tutorial shows how to set up the IDE for using the Irrlicht Engine and how
to write a simple HelloWorld program with it. The program will show how to use
the basics of the VideoDriver, the GUIEnvironment, and the SceneManager.
Microsoft Visual Studio is used as an IDE, but you will also be able to
understand everything if you are using a different one or even another
operating system than windows.

You have to include the header file <irrlicht.h> in order to use the engine. The
header file can be found in the Irrlicht Engine SDK directory \c include. To let
the compiler find this header file, the directory where it is located has to be
specified. This is different for every IDE and compiler you use. Let's explain
shortly how to do this in Microsoft Visual Studio:

- If you use Version 6.0, select the Menu Extras -> Options.
  Select the directories tab, and select the 'Include' Item in the combo box.
  Add the \c include directory of the irrlicht engine folder to the list of
  directories. Now the compiler will find the Irrlicht.h header file. We also
  need the irrlicht.lib to be found, so stay in that dialog, select 'Libraries'
  in the combo box and add the \c lib/VisualStudio directory.
  \image html "vc6optionsdir.jpg"
  \image latex "vc6optionsdir.jpg"
  \image html "vc6include.jpg"
  \image latex "vc6include.jpg"

- If your IDE is Visual Studio .NET, select Tools -> Options.
  Select the projects entry and then select VC++ directories. Select 'show
  directories for include files' in the combo box, and add the \c include
  directory of the irrlicht engine folder to the list of directories. Now the
  compiler will find the Irrlicht.h header file. We also need the irrlicht.lib
  to be found, so stay in that dialog, select 'show directories for Library
  files' and add the \c lib/VisualStudio directory.
  \image html "vcnetinclude.jpg"
  \image latex "vcnetinclude.jpg"

That's it. With your IDE set up like this, you will now be able to develop
applications with the Irrlicht Engine.

Lets start!

After we have set up the IDE, the compiler will know where to find the Irrlicht
Engine header files so we can include it now in our code.
*/
#include "irrlicht.h"

/*
In the Irrlicht Engine, everything can be found in the namespace 'irr'. So if
you want to use a class of the engine, you have to write irr:: before the name
of the class. For example to use the IrrlichtDevice write: irr::IrrlichtDevice.
To get rid of the irr:: in front of the name of every class, we tell the
compiler that we use that namespace from now on, and we will not have to write
irr:: anymore.
*/
using namespace irr;

/*
There are 5 sub namespaces in the Irrlicht Engine. Take a look at them, you can
read a detailed description of them in the documentation by clicking on the top
menu item 'Namespace List' or by using this link:
http://irrlicht.sourceforge.net/docu/namespaces.html
Like the irr namespace, we do not want these 5 sub namespaces now, to keep this
example simple. Hence, we tell the compiler again that we do not want always to
write their names.
*/
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

/*
To be able to use the Irrlicht.DLL file, we need to link with the Irrlicht.lib.
We could set this option in the project settings, but to make it easy, we use a
pragma comment lib for VisualStudio. On Windows platforms, we have to get rid
of the console window, which pops up when starting a program with main(). This
is done by the second pragma. We could also use the WinMain method, though
losing platform independence then.
*/
#ifdef _IRR_WINDOWS_
#pragma comment(lib, "Irrlicht.lib")
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif

namespace orpheus
{
namespace perception
{

namespace bullet_orphy3
{

class MyEventReceiver : public IEventReceiver
{
public:
    // This is the one method that we have to implement
    virtual bool OnEvent(const SEvent& event)
    {
        // Remember whether each key is down or up
        if (event.EventType == irr::EET_KEY_INPUT_EVENT)
            KeyIsDown[event.KeyInput.Key] = event.KeyInput.PressedDown;

        return false;
    }

    // This is used to check whether a key is being held down
    virtual bool IsKeyDown(EKEY_CODE keyCode) const
    {
        return KeyIsDown[keyCode];
    }
    
    MyEventReceiver()
    {
        for (u32 i=0; i<KEY_KEY_CODES_COUNT; ++i)
            KeyIsDown[i] = false;
    }

private:
    // We use this array to store the current state of each key
    bool KeyIsDown[KEY_KEY_CODES_COUNT];
};

OrphyRenderer::OrphyRenderer()
{
    
}

OrphyRenderer::~OrphyRenderer()
{
    
}

/*
This is the main method. We can now use main() on every platform.
*/
int OrphyRenderer::run()
{
	/*
	The most important function of the engine is the createDevice()
	function. The IrrlichtDevice is created by it, which is the root
	object for doing anything with the engine. createDevice() has 7
	parameters:

	- deviceType: Type of the device. This can currently be the Null-device,
	   one of the two software renderers, D3D8, D3D9, or OpenGL. In this
	   example we use EDT_SOFTWARE, but to try out, you might want to
	   change it to EDT_BURNINGSVIDEO, EDT_NULL, EDT_DIRECT3D8,
	   EDT_DIRECT3D9, or EDT_OPENGL.

	- windowSize: Size of the Window or screen in FullScreenMode to be
	   created. In this example we use 640x480.

	- bits: Amount of color bits per pixel. This should be 16 or 32. The
	   parameter is often ignored when running in windowed mode.

	- fullscreen: Specifies if we want the device to run in fullscreen mode
	   or not.

	- stencilbuffer: Specifies if we want to use the stencil buffer (for
	   drawing shadows).

	- vsync: Specifies if we want to have vsync enabled, this is only useful
	   in fullscreen mode.

	- eventReceiver: An object to receive events. We do not want to use this
	   parameter here, and set it to 0.

	Always check the return value to cope with unsupported drivers,
	dimensions, etc.
	*/
    
    // create device
    MyEventReceiver receiver;
	IrrlichtDevice *device = createDevice( video::EDT_OPENGL, dimension2d<u32>(640, 480), 16, false, true, false, &receiver);

	if (!device)
		return 1;

	/*
	Set the caption of the window to some nice text. Note that there is an
	'L' in front of the string. The Irrlicht Engine uses wide character
	strings when displaying text.
	*/
	device->setWindowCaption(L"Orphy the cat");

	/*
	Get a pointer to the VideoDriver, the SceneManager and the graphical
	user interface environment, so that we do not always have to write
	device->getVideoDriver(), device->getSceneManager(), or
	device->getGUIEnvironment().
	*/
	IVideoDriver* driver = device->getVideoDriver();
	ISceneManager* smgr = device->getSceneManager();
	IGUIEnvironment* guienv = device->getGUIEnvironment();

	/*
	We add a hello world label to the window, using the GUI environment.
	The text is placed at the position (10,10) as top left corner and
	(260,22) as lower right corner.
	*/
    /*
	guienv->addStaticText(L"Hello World! This is the Irrlicht Software renderer!",
		rect<s32>(10,10,260,22), true);
    */
	/*
	To show something interesting, we load a Quake 2 model and display it.
	We only have to get the Mesh from the Scene Manager with getMesh() and add
	a SceneNode to display the mesh with addAnimatedMeshSceneNode(). We
	check the return value of getMesh() to become aware of loading problems
	and other errors.

	Instead of writing the filename sydney.md2, it would also be possible
	to load a Maya object file (.obj), a complete Quake3 map (.bsp) or any
	other supported file format. By the way, that cool Quake 2 model
	called sydney was modelled by Brian Collins.
	*/
	//IMesh* mesh = smgr->getMesh("media/humbird/HUMBIRD.3DS");
    
    
	/*
	To look at the mesh, we place a camera into 3d space at the position
	(0, 30, -40). The camera looks from there to (0,5,0), which is
	approximately the place where our md2 model is.
	*/
	ICameraSceneNode* camera = smgr->addCameraSceneNodeFPS(0, 100.0f, 0.05f);
    camera->setFarValue(10000.0f); // this increase a shadow visible range.
    device->getCursorControl()->setVisible(false);
    
    {
        ISceneNode* node = smgr->addLightSceneNode(0, core::vector3df(50,1000,1000), video::SColorf(1.0f, 0.6f, 0.7f, 1.0f), 800.0f);
        smgr->setAmbientLight(video::SColorf(0.3f, 0.3f, 0.3f, 1.0f)); 
    }
    
    {
        driver->setTextureCreationFlag(video::ETCF_CREATE_MIP_MAPS, false);
        
        scene::ISceneNode* skydome=smgr->addSkyDomeSceneNode(driver->getTexture("media/skydome.jpg"),16,8,0.95f,2.0f);
    
        driver->setTextureCreationFlag(video::ETCF_CREATE_MIP_MAPS, true);
    }

	/*
	Ok, now we have set up the scene, lets draw everything: We run the
	device in a while() loop, until the device does not want to run any
	more. This would be when the user closes the window or presses ALT+F4
	(or whatever keycode closes a window).
	*/
    
    BulletPerceptionVE ccdDemo(0.0f); //perception delay
    ccdDemo.initialize();
    ccdDemo.createScene();
    
    int nrOfBirds = 1;
    int nrOfFood = 0;
    int nrOfObstacles = 0;
    
    std::vector<IMeshSceneNode*> objects;
    
    //------------------------------------------------------------------------------------//
    {
        //ground
        IMeshSceneNode* node = smgr->addCubeSceneNode(1.0f);
        node->setScale(vector3df(500, 50, 500));
        node->setPosition(vector3df(0.0, -24.0f, 0.0f));
        
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialFlag(EMF_ANTI_ALIASING, true);
            node->setMaterialTexture( 0, driver->getTexture("media/Green_Grass_Texture_01_by_goodtextures.jpg") );
            node->getMaterial(0).getTextureMatrix(0).setTextureScale(100, 100);
        }
        
        node->setAutomaticCulling(EAC_OFF);
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    {
        //cat
        IMesh* mesh = smgr->getMesh("media/cat/cat.obj");
        if (!mesh)
        {
            device->drop();
            return 1;
        }
        
        IMeshSceneNode* node = smgr->addMeshSceneNode( mesh );
        
        if (node)
        {
            node->setScale(vector3df(2, 2, 2));
            
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture( 0, driver->getTexture("media/cat/cat_diff.tga") );
            node->setMaterialTexture( 1, driver->getTexture("media/cat/cat_spec.tga") );
            node->setMaterialTexture( 2, driver->getTexture("media/cat/cat_norm.tga") );
            
            
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
            
        }
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    for (int i=0; i<nrOfBirds; ++i)
    {
        IMesh* mesh = smgr->getMesh("media/humbird/HUMBIRD.3DS");
        if (!mesh)
        {
            device->drop();
            return 1;
        }
        
        IMeshSceneNode* node = smgr->addMeshSceneNode( mesh );
        
        if (node)
        {
            node->setScale(vector3df(20, 20, 20));
            //node->setRotation(vector3df(0.0f, 180.0f, 0.0f));
            
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture( 0, driver->getTexture("media/humbird/humbird.jpg") );
            
            /*
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
            */
        }
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    for (int i=0; i<nrOfObstacles; ++i)
    {
        IMeshSceneNode* node = smgr->addCubeSceneNode(1.0f);
        node->setScale(vector3df(5, 20, 5));
        
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialFlag(EMF_ANTI_ALIASING, true);
            node->setMaterialTexture( 0, driver->getTexture("media/wall.bmp") );
            node->getMaterial(0).getTextureMatrix(0).setTextureScale(3, 10);
            
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
        }
        
        node->setAutomaticCulling(EAC_OFF);
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    
    int viewType = 1;
    
	while(device->run())
	{
        if (receiver.IsKeyDown(KEY_F1))
        {
            viewType = 1;
        }
        else if (receiver.IsKeyDown(KEY_F2))
        {
            viewType = 2;
        }
        else if (receiver.IsKeyDown(KEY_F3))
        {
            viewType = 3;
        }
            
        
        ccdDemo.step(0.0f, false);
        
        for (int i=1; i<objects.size(); ++i)
        {
            btCollisionObject* obj = ccdDemo.getDynamicsWorld()->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
            
            btVector3 pos = body->getWorldTransform().getOrigin();
            pos.setX(-pos.x());
            //std::cerr << "sh=" << body->getCollisionShape()->getName() << " pos: " << pos.x() << " " << pos.y() << " " << pos.z() << std::endl;
            btQuaternion rot = body->getWorldTransform().getRotation();
            
            IMeshSceneNode* node = objects[i];
            
            quaternion q = quaternion(rot.x(), rot.y(), rot.z(), rot.w());
            q.normalize();
            vector3df vrot;
            q.toEuler(vrot);
            double origRot = vrot.Y+1.57;
            vrot = vrot * 180.0f/3.1415f;
            if (i >= 2 && i<2+nrOfBirds)
            {
                vrot.Y += 180.0f;
            }
            
            node->setRotation(vrot);
            node->setPosition(vector3df(pos.x(), pos.y(), pos.z()));
            
            if (viewType == 1)
            {
                camera->setPosition( vector3df(40, 30, 0) );
                camera->setRotation( vector3df(30, 270, 0) );
            }
            else if (viewType == 2)
            {
                if (i == 1)
                {
                    //vector3df diff(20*cos(-origRot), 2, 20*sin(-origRot));
                    //std::cerr << "[" << origRot << "] " << diff.X << " " << diff.Y << " " << diff.Z << std::endl;
                    //camera->setPosition(vector3df(pos.x()+diff.X, pos.y()+diff.Y, pos.z()+diff.Z));
                    //vrot.Y = 180.0f;
                    //camera->setRotation(vrot);
                    
                    vector3df npos = node->getPosition();
                    npos.Z = npos.Z - 20;
                    npos.Y += 2;
                    camera->setRotation( vector3df(0,0,0) );
                    camera->setPosition( npos );
                    
                    // cos x   -sin x
                    // sin x    cos x
                }
            }
            else if (viewType == 3)
            {
                //free nav
            }
        }

        driver->beginScene(true, true, SColor(255,240,240,240));
        
		smgr->drawAll();
		guienv->drawAll();
        
        driver->drawStencilShadow();

		driver->endScene();
	}

	/*
	After we are done with the render loop, we have to delete the Irrlicht
	Device created before with createDevice(). In the Irrlicht Engine, you
	have to delete all objects you created with a method or function which
	starts with 'create'. The object is simply deleted by calling ->drop().
	See the documentation at irr::IReferenceCounted::drop() for more
	information.
	*/
	device->drop();

	return 0;
}

}
}
}

/*
That's it. Compile and run.
**/
