#include "ode/odePerceptionVE.h"

#include "ode/icosahedron_geom.h"
#include "Metamodel/perceptualImage.h"
#include "SimulationEngine/simulationEngine.h"
#include "SimulationEngine/simulationLocal.h"

#include "Models/Physics/bulletSimulation.h"

#include <boost/shared_ptr.hpp>

namespace orpheus
{
namespace perception
{

namespace ode_simple
{


static void nearCallback (void *data, dGeomID o1, dGeomID o2)
{
    assert(o1);
    assert(o2);
    
    if (dGeomIsSpace(o1) || dGeomIsSpace(o2))
    {
        fprintf(stderr,"testing space %p %p\n", o1,o2);
        // colliding a space with something
        dSpaceCollide2(o1,o2,data,&nearCallback);
        // Note we do not want to test intersections within a space,
        // only between spaces.
        return;
    }
    
    const int N = 32;
    dContact contact[N];
    int n = dCollide (o1,o2,N,&(contact[0].geom),sizeof(dContact));
    if (n > 0) 
    {
        for (int i=0; i<n; i++) 
        {
            contact[i].surface.mode = dContactBounce | dContactSoftCFM; //dContactSoftERP | dContactSoftCFM | dContactApprox1;
            contact[i].surface.mu = dInfinity; //100.0;
            contact[i].surface.mu2 = dInfinity;
            //contact[i].surface.soft_erp = 0.96;
            //contact[i].surface.soft_cfm = 0.02;
            contact[i].surface.soft_cfm = 0.0;
            contact[i].surface.bounce_vel = 0.0;
            contact[i].surface.bounce_vel = 0.01;
            dJointID c = dJointCreateContact (world,contactgroup,&contact[i]);
            dJointAttach (c,
            dGeomGetBody(contact[i].geom.g1),
            dGeomGetBody(contact[i].geom.g2));
        }
    }
}


// start simulation - set viewpoint

static void start()
{
    dAllocateODEDataForThread(dAllocateMaskAll);
    
    static float xyz[3] = { 0, 50, 24};
    static float hpr[3] = { -90.0f, -27.0f, 0.0f};
    dsSetViewpoint (xyz,hpr);
}

// called when a key pressed
static void command (int cmd)
{
    if (cmd == 'b')
    {
        if (STACKCNT < MAX_COUNT)
        {
            dMass m;
            stackbodies[STACKCNT] = dBodyCreate(world);
            dMassSetBox (&m, 1.0, cubedimX, cubedimY, cubedimZ);
            dBodySetMass(stackbodies[STACKCNT],&m);
            
            stackgeoms[STACKCNT] = dCreateBox(0, cubedimX, cubedimY, cubedimZ);
            dGeomSetBody(stackgeoms[STACKCNT], stackbodies[STACKCNT]);
            dBodySetPosition(stackbodies[STACKCNT], dRandReal()*20-1,dRandReal()*20-1,dRandReal()+20);
            dSpaceAdd(space, stackgeoms[STACKCNT]);
            STACKCNT++;
        }
    }
}

void drawGeom (dGeomID g)
{
    const dReal *pos = dGeomGetPosition(g);
    const dReal *R   = dGeomGetRotation(g);
    
    int type = dGeomGetClass (g);
    if (type == dBoxClass)
    {
        dVector3 sides;
        dGeomBoxGetLengths (g, sides);
        dsDrawBox (pos,R,sides);
    }
    
    if (type == dCylinderClass)
    {
        dReal r,l;
        dGeomCylinderGetParams(g, &r, &l);
        dsDrawCylinder (pos, R, l, r);
    }
}

// simulation loop
static void simLoop (int pause)
{
    int i;
    
    double simstep = 0.002; // 2ms simulation steps
    double dt = dsElapsedTime();
    int nrofsteps = (int) ceilf(dt/simstep);
    for (i=0; i<nrofsteps && !pause; i++)
    {
        dSpaceCollide (space,0,&nearCallback);
        dWorldQuickStep (world, simstep);
        dJointGroupEmpty (contactgroup);
    }
    
    dsSetColor (1,1,1);
    for (i=0; i<STACKCNT; i++)
    {
        drawGeom(stackgeoms[i]);
    }
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::time_duration msdiff = now - _lastNow;
    if ((msdiff.total_milliseconds()/1000.0f) > _odePerceptionDelay)
    {
        buildPerception();
        _lastNow = now;
    }
}

dsFunctions* initializeODE(float perceptionDelay)
{
    _odePerceptionDelay = perceptionDelay;
    
    dMass m;
    
    // setup pointers to drawstuff callback functions
    dsFunctions* fn = new dsFunctions;
    fn->version = DS_VERSION;
    fn->start = &start;
    fn->step = &simLoop;
    fn->command = &command;
    fn->stop = 0;
    fn->path_to_textures = DRAWSTUFF_TEXTURE_PATH;
    
    // create world
    dInitODE2(0);
    world = dWorldCreate();
    space = dHashSpaceCreate (0);
    contactgroup = dJointGroupCreate (0);
    dWorldSetGravity (world,0,0,-10.0);
    dWorldSetQuickStepNumIterations (world, 20);
    
    
    
    for (int i=0; i<STACKCNT; i++)
    {
        stackbodies[i] = dBodyCreate(world);
        dMassSetBox (&m, 1.0, cubedimX, cubedimY, cubedimZ);
        dBodySetMass(stackbodies[i],&m);
        
        stackgeoms[i] = dCreateBox(0, cubedimX, cubedimY, cubedimZ);
        dGeomSetBody(stackgeoms[i], stackbodies[i]);
        dBodySetPosition(stackbodies[i], 0,0,4+4*i);
        dSpaceAdd(space, stackgeoms[i]);
    }
    
    groundgeom = dCreatePlane(space, 0,0,1,0);
	
	return fn;
}

void buildPerception()
{
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> img = boost::shared_ptr<orpheus::metamodel::PerceptualImage>(new orpheus::metamodel::PerceptualImage());
    
    {
        //testing
        orpheus::metamodel::PerceptualObject pobj;
        //convert to bullet system
        pobj.pos = btVector3(0, 0, 0);
        pobj.rot = btQuaternion(1, 0, 0, 0);
        pobj.lvel = btVector3(0, 0, 0);
        pobj.avel = btVector3(0, 0, 0);
        img->addObject(pobj);
    }
    
    int i;
	if (world)
	{
        for (i=0; i<STACKCNT; ++i)
		{
            const dReal *pos = dBodyGetPosition(stackbodies[i]);
            const dReal *rot = dBodyGetQuaternion(stackbodies[i]);
            const dReal *lvel = dBodyGetLinearVel(stackbodies[i]);
            const dReal *avel = dBodyGetAngularVel(stackbodies[i]);
            //std::cerr << "ode pos: " << pos[0] << " " << pos[2] << " " << pos[1] << " " << pos[3] << std::endl;
            
            orpheus::metamodel::PerceptualObject pobj;
            //convert to bullet system
            
            pobj.pos = btVector3((float)pos[0], (float)pos[2], (float)-pos[1]);
            btQuaternion odeQuat(rot[3], rot[0], rot[1], rot[2]);
            pobj.rot = btQuaternion(btVector3(odeQuat.getAxis().x(), odeQuat.getAxis().z(), -odeQuat.getAxis().y()), odeQuat.getAngle());
            pobj.lvel = btVector3((float)lvel[0], (float)lvel[2], (float)(-lvel[1]));
            pobj.avel = btVector3((float)avel[0], (float)avel[2], (float)(-avel[1]));
            img->addObject(pobj);
		}
	}
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Perceiving: " << nowMillis << std::endl;
    img->setZeroTime(now);
    
    //TEST
    /*
    boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
    if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > 0)
    {
        sim->transferSubscriptionsFrom(orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(0));
        
        //when making the difference, you could advance the simulation a little, to match the actual time to the current perception !!
        //orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(0)->buildPerceptualImage()->printDiffTo(img);
        
        orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(0);
    }
    orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
    sim->setMaxRunTime(1.0f);
    sim->start();
    */
    
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> > sims;
    for (int i=0; i<3; ++i)
    {
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        
        //create physics model
        boost::shared_ptr<orpheus::models::BulletSimulation> physics = boost::shared_ptr<orpheus::models::BulletSimulation>(new orpheus::models::BulletSimulation());
        physics->accessPermissions().grantAll(img);
        sim->addModel(physics);
        
        if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > i)
        {
            sim->transferSubscriptionsFrom(orpheus::simulation_engine::SimulationEngine::getInstance()->accessSimulation(i));
        }
        
        sims.push_back(sim);
    }
    
    for (int i=0; i<3; ++i)
    {
        if (orpheus::simulation_engine::SimulationEngine::getInstance()->size() > 0)
        {
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(0);
        }
    }
    
    for (int i=0; i<3; ++i)
    {
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sims[i]);
        sims[i]->setMaxRunTime(1.0f);
        sims[i]->start();
    }
    
    //std::cerr << "perception tick !" << std::endl;
}

}

}
}
