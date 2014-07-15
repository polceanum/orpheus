#ifndef ODE_PERCEPTION_VE_H
#define ODE_PERCEPTION_VE_H

#include <ode/ode.h>
//#include <drawstuff/drawstuff.h>
#include "drawstuff/drawstuff.h"



namespace orpheus
{
namespace perception
{

namespace ode_simple
{

#ifndef DRAWSTUFF_TEXTURE_PATH
    #define DRAWSTUFF_TEXTURE_PATH "/home/mihai/Work/libs/ode/ode-0.12/drawstuff/textures"
#endif

#ifdef _MSC_VER
#pragma warning(disable:4244 4305)  // for VC++, no precision loss complaints
#endif

// select correct drawing functions

#ifdef dDOUBLE
#define dsDrawBox dsDrawBoxD
#define dsDrawSphere dsDrawSphereD
#define dsDrawCylinder dsDrawCylinderD
#define dsDrawCapsule dsDrawCapsuleD
#define dsDrawConvex dsDrawConvexD
#endif

// some constants

#define NUM 100			// max number of objects
#define DENSITY (5.0)		// density of all objects
#define GPB 3			// maximum number of geometries per body
#define MAX_CONTACTS 16          // maximum number of contact points per body
#define MAX_FEEDBACKNUM 20
#define GRAVITY         REAL(10.0)
#define USE_GEOM_OFFSET 1

// dynamics and collision objects

struct MyObject
{
	dBodyID body;			// the body
	dGeomID geom[GPB];		// geometries representing this body
};

static int num=0;		// number of objects in simulation
static int nextobj=0;		// next object to recycle if num==NUM
static dWorldID world;
static dSpaceID space;
static MyObject obj[NUM];
static dJointGroupID contactgroup;
static int selected = -1;	// selected object
static int show_aabb = 0;	// show geom AABBs?
static int show_contacts = 0;	// show contact points?
static int random_pos = 1;	// drop objects from random position?
static int write_world = 0;
static int show_body = 1;

struct MyFeedback
{
	dJointFeedback fb;
	bool first;
};

static int doFeedback=0;
static MyFeedback feedbacks[MAX_FEEDBACKNUM];
static int fbnum=0;

// this is called by dSpaceCollide when two objects in space are
// potentially colliding.
static void nearCallback (void *data, dGeomID o1, dGeomID o2);

// start simulation - set viewpoint
static void start();

char locase (char c);

// called when a key pressed
static void command (int cmd);

// draw a geom
void drawGeom (dGeomID g, const dReal *pos, const dReal *R, int show_aabb);

// simulation loop
static void simLoop (int pause);

//initialize
dsFunctions* initializeODE(float);

void buildPerception();

static float _odePerceptionDelay;

}

}
}

#endif
