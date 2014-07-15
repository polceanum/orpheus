#ifndef ODE_PERCEPTION_VE_H
#define ODE_PERCEPTION_VE_H

#include <ode/odeconfig.h>
#include <assert.h>
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#include <ode/ode.h>
#include <drawstuff/drawstuff.h>
#include "ode/texturepath.h"

#include "boost/date_time/posix_time/posix_time.hpp"


#ifdef _MSC_VER
#pragma warning(disable:4244 4305)  // for VC++, no precision loss complaints
#endif


namespace orpheus
{
namespace perception
{

namespace ode_simple
{

#ifdef dDOUBLE
#define dsDrawBox dsDrawBoxD
#define dsDrawCylinder dsDrawCylinderD
#endif


// dynamics and collision objects (chassis, 3 wheels, environment)

static dWorldID world;
static dSpaceID space;

static int STACKCNT=10;
static const int MAX_COUNT=100;

static double cubedimX=2.0;
static double cubedimY=2.0;
static double cubedimZ=2.0;

static dGeomID  groundgeom;
static dBodyID  stackbodies[MAX_COUNT];
static dGeomID  stackgeoms[MAX_COUNT];

static dJointGroupID contactgroup;

static void nearCallback (void *data, dGeomID o1, dGeomID o2);

static void start();

static void command (int cmd);

void drawGeom (dGeomID g);

static void simLoop (int pause);

//initialize
dsFunctions* initializeODE(float);

void buildPerception();

static float _odePerceptionDelay;

static boost::posix_time::ptime _lastNow = boost::posix_time::microsec_clock::local_time();

}

}
}

#endif
