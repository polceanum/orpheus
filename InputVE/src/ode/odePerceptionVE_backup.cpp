#include "ode/odePerceptionVE.h"

#include "ode/icosahedron_geom.h"
#include "Metamodel/perceptualImage.h"
#include "SimulationEngine/simulationEngine.h"
#include "SimulationEngine/simulationLocal.h"

#include <boost/shared_ptr.hpp>

namespace orpheus
{
namespace perception
{

namespace ode_simple
{



static void nearCallback (void *data, dGeomID o1, dGeomID o2)
{
	int i;
	// if (o1->body && o2->body) return;

	// exit without doing anything if the two bodies are connected by a joint
	dBodyID b1 = dGeomGetBody(o1);
	dBodyID b2 = dGeomGetBody(o2);
	if (b1 && b2 && dAreConnectedExcluding (b1,b2,dJointTypeContact)) return;

	dContact contact[MAX_CONTACTS];   // up to MAX_CONTACTS contacts per box-box
	for (i=0; i<MAX_CONTACTS; i++)
	{
		contact[i].surface.mode = dContactBounce | dContactSoftCFM;
		contact[i].surface.mu = dInfinity;
		contact[i].surface.mu2 = 0;
		contact[i].surface.bounce = 0.1;
		contact[i].surface.bounce_vel = 0.1;
		contact[i].surface.soft_cfm = 0.01;
	}
	
	if (int numc = dCollide (o1, o2, MAX_CONTACTS, &contact[0].geom, sizeof(dContact)))
	{
		dMatrix3 RI;
		dRSetIdentity (RI);
		const dReal ss[3] = {0.02,0.02,0.02};
		
		for (i=0; i<numc; i++)
		{
			dJointID c = dJointCreateContact (world,contactgroup,contact+i);
			dJointAttach (c,b1,b2);
			
			if (show_contacts) dsDrawBox (contact[i].geom.pos,RI,ss);

			if (doFeedback && (b1==obj[selected].body || b2==obj[selected].body))
			{
				if (fbnum<MAX_FEEDBACKNUM)
				{
					feedbacks[fbnum].first = b1==obj[selected].body;
					dJointSetFeedback (c,&feedbacks[fbnum++].fb);
				}
				else
				{
					fbnum++;
				}
			}
		}
	}
}

static void start()
{
	dAllocateODEDataForThread(dAllocateMaskAll);

    //static float xyz[3] = {2.1640f,-1.3079f,1.7600f};
	//static float hpr[3] = {125.5000f,-17.0000f,0.0000f};
    static float xyz[3] = {-0.22f,3.65f,-10.7600f};
	static float hpr[3] = {-90.0f,60.0f,0.0000f};
	dsSetViewpoint (xyz,hpr);
	printf ("To drop another object, press:\n");
	printf ("   b for box.\n");
	printf ("To select an object, press space.\n");
	printf ("To disable the selected object, press d.\n");
	printf ("To enable the selected object, press e.\n");
	printf ("To dump transformation data for the selected object, press p.\n");
	printf ("To toggle showing the geom AABBs, press a.\n");
	printf ("To toggle showing the contact points, press t.\n");
	printf ("To toggle dropping from random position/orientation, press r.\n");
	printf ("To save the current state to 'state.dif', press 1.\n");
	printf ("To show joint feedbacks of selected object, press f.\n");
}

char locase (char c)
{
	if (c >= 'A' && c <= 'Z') return c - ('a'-'A');
	else return c;
}

static void command (int cmd)
{
	size_t i;
	int j,k;
	dReal sides[3];
	dMass m;
	int setBody;

	cmd = locase (cmd);
	if (cmd == 'b')
	{
		setBody = 0;
		if (num < NUM)
		{
			i = num;
			num++;
		}
		else
		{
			i = nextobj;
			nextobj++;
			if (nextobj >= num) nextobj = 0;

			// destroy the body and geoms for slot i
			dBodyDestroy (obj[i].body);
			for (k=0; k < GPB; k++)
			{
				if (obj[i].geom[k]) dGeomDestroy (obj[i].geom[k]);
			}
			memset (&obj[i],0,sizeof(obj[i]));
		}

		obj[i].body = dBodyCreate (world);
		for (k=0; k<3; k++) sides[k] = 1.0;//dRandReal()*0.5+0.1;

		dMatrix3 R;
		if (random_pos) 
		{
			dBodySetPosition (obj[i].body,
			dRandReal()*20-1,dRandReal()+20,dRandReal()*20-1);
			dRFromAxisAndAngle (R,dRandReal()*2.0-1.0,dRandReal()*2.0-1.0,
			dRandReal()*2.0-1.0,dRandReal()*10.0-5.0);
		}
		else 
		{
			dReal maxheight = 0;
			for (k=0; k<num; k++) 
			{
				const dReal *pos = dBodyGetPosition (obj[k].body);
				if (pos[1] > maxheight) maxheight = pos[1];
			}
			dBodySetPosition (obj[i].body, 0,maxheight+5,0);
			dRSetIdentity (R);
			//dRFromAxisAndAngle (R,0,0,1,/*dRandReal()*10.0-5.0*/0);
		}
		dBodySetRotation (obj[i].body,R);
		dBodySetData (obj[i].body,(void*) i);

		if (cmd == 'b')
		{
			//dMassSetBox (&m,DENSITY,sides[0],sides[1],sides[2]);
            //obj[i].geom[0] = dCreateBox (space,sides[0],sides[1],sides[2]);
            dMassSetBox (&m,DENSITY,1.0f,1.0f,1.0f);
            obj[i].geom[0] = dCreateBox (space,1.0f,1.0f,1.0f);
		}

		if (!setBody)
		{
			for (k=0; k < GPB; k++)
			{
				if (obj[i].geom[k]) dGeomSetBody (obj[i].geom[k],obj[i].body);
			}
		}

		dBodySetMass (obj[i].body,&m);
	}

	if (cmd == ' ')
	{
		selected++;
		if (selected >= num) selected = 0;
		if (selected < 0) selected = 0;
	}
	else if (cmd == 'd' && selected >= 0 && selected < num)
	{
		dBodyDisable (obj[selected].body);
	}
	else if (cmd == 'e' && selected >= 0 && selected < num)
	{
		dBodyEnable (obj[selected].body);
	}
	else if (cmd == 'a')
	{
		show_aabb ^= 1;
	}
	else if (cmd == 't')
	{
		show_contacts ^= 1;
	}
	else if (cmd == 'r')
	{
		random_pos ^= 1;
	}
	else if (cmd == '1')
	{
		write_world = 1;
	}
	else if (cmd == 'p'&& selected >= 0)
	{
		const dReal* pos = dGeomGetPosition(obj[selected].geom[0]);
		const dReal* rot = dGeomGetRotation(obj[selected].geom[0]);
		printf("POSITION:\n\t[%f,%f,%f]\n\n",pos[0],pos[1],pos[2]);
		printf("ROTATION:\n\t[%f,%f,%f,%f]\n\t[%f,%f,%f,%f]\n\t[%f,%f,%f,%f]\n\n",
		rot[0],rot[1],rot[2],rot[3],
		rot[4],rot[5],rot[6],rot[7],
		rot[8],rot[9],rot[10],rot[11]);
	}
	else if (cmd == 'f' && selected >= 0 && selected < num)
	{
		if (dBodyIsEnabled(obj[selected].body))
		{
			doFeedback = 1;
		}
	}
}

void drawGeom (dGeomID g, const dReal *pos, const dReal *R, int show_aabb)
{
	int i;

	if (!g) return;
	if (!pos) pos = dGeomGetPosition (g);
	if (!R) R = dGeomGetRotation (g);

	int type = dGeomGetClass (g);
	if (type == dBoxClass)
	{
		dVector3 sides;
		dGeomBoxGetLengths (g,sides);
		//dsDrawBox (pos,R,sides);
	}
	if (show_body)
	{
		dBodyID body = dGeomGetBody(g);
		if (body)
		{
			const dReal *bodypos = dBodyGetPosition (body); 
			const dReal *bodyr = dBodyGetRotation (body); 
			dReal bodySides[3] = { 1.0, 1.0, 1.0 };
			dsSetColorAlpha(0,1,0,1);
			dsDrawBox(bodypos,bodyr,bodySides); 
		}
	}
	if (show_aabb)
	{
		// draw the bounding box for this geom
		dReal aabb[6];
		dGeomGetAABB (g,aabb);
		dVector3 bbpos;
		for (i=0; i<3; i++) bbpos[i] = 0.5*(aabb[i*2] + aabb[i*2+1]);
		dVector3 bbsides;
		for (i=0; i<3; i++) bbsides[i] = aabb[i*2+1] - aabb[i*2];
		dMatrix3 RI;
		dRSetIdentity (RI);
		dsSetColorAlpha (1,0,0,0.5);
		dsDrawBox (bbpos,RI,bbsides);
	}
}

static void simLoop (int pause)
{
    static boost::posix_time::ptime lastNow = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    
    boost::posix_time::time_duration msdiff = now - lastNow;
    
    lastNow = now;
    
    /*
    float xyz[3];
    float hpr[3];
    dsGetViewpoint(xyz, hpr);
    std::cerr << "xyz: " << xyz[0] << " " << xyz[1] << " " << xyz[2] <<std::endl;
    std::cerr << "hpr: " << hpr[0] << " " << hpr[1] << " " << hpr[2] <<std::endl;
    */
    
	dsSetColor (0,0,2);
	dSpaceCollide (space,0,&nearCallback);
	if (!pause)
    {
        float timeStep = (msdiff.total_milliseconds()/1000.0f);
        if (timeStep <= 0.0f) timeStep = 0.01f;
        //dWorldQuickStep(world, timeStep);
        dWorldStep(world, 0.01f);
        
        static float delay = 0.0f;
        delay += msdiff.total_milliseconds()/1000.0f;
        if (delay > _odePerceptionDelay)
        {
            std::cerr << delay << std::endl;
            buildPerception();
            delay-=_odePerceptionDelay;
        }
    }

	if (write_world)
	{
		FILE *f = fopen ("state.dif","wt");
		if (f)
		{
			dWorldExportDIF (world,f,"X");
			fclose (f);
		}
		write_world = 0;
	}

	if (doFeedback)
	{
		if (fbnum>MAX_FEEDBACKNUM)
		{
			printf("joint feedback buffer overflow!\n");
		}
		else
		{
			dVector3 sum = {0, 0, 0};
			printf("\n");
			for (int i=0; i<fbnum; i++)
			{
				dReal* f = feedbacks[i].first?feedbacks[i].fb.f1:feedbacks[i].fb.f2;
				printf("%f %f %f\n", f[0], f[1], f[2]);
				sum[0] += f[0];
				sum[1] += f[1];
				sum[2] += f[2];
			}
			printf("Sum: %f %f %f\n", sum[0], sum[1], sum[2]);
			dMass m;
			dBodyGetMass(obj[selected].body, &m);
			printf("Object G=%f\n", GRAVITY*m.mass);
		}
		doFeedback = 0;
		fbnum = 0;
	}

	// remove all contact joints
	dJointGroupEmpty (contactgroup);

	dsSetColor (1,1,0);
	dsSetTexture (DS_WOOD);
	for (int i=0; i<num; i++)
	{
		for (int j=0; j < GPB; j++)
		{
			if (i==selected)
			{
				dsSetColor (0,0.7,1);
			}
			else if (! dBodyIsEnabled (obj[i].body))
			{
				dsSetColor (1,0.8,0);
			}
			else
			{
				dsSetColor (1,1,0);
			}
			drawGeom (obj[i].geom[j],0,0,show_aabb);
		}
	}
}


dsFunctions* initializeODE(float perceptionDelay)
{
    _odePerceptionDelay = perceptionDelay;
    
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
	dWorldSetGravity (world,0,-GRAVITY,0);
	dWorldSetCFM (world,1e-5);
	dWorldSetAutoDisableFlag (world,1);

	#if 1
		dWorldSetAutoDisableAverageSamplesCount( world, 10 );
	#endif

	dWorldSetLinearDamping(world, 0.00001);
	dWorldSetAngularDamping(world, 0.005);
	dWorldSetMaxAngularSpeed(world, 200);

	dWorldSetContactMaxCorrectingVel (world,0.1);
	dWorldSetContactSurfaceLayer (world,0.001);
	dCreatePlane (space,0,1,0,0);
	memset (obj,0,sizeof(obj));
	
	return fn;
}

void buildPerception()
{
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> img = boost::shared_ptr<orpheus::metamodel::PerceptualImage>(new orpheus::metamodel::PerceptualImage());
    int i;
	if (world)
	{
        std::cerr << "num=" << num << std::endl;
		for (i=0; i<num; ++i)
		{
            const dReal *pos = dBodyGetPosition(obj[i].body);
            const dReal *rot = dBodyGetQuaternion(obj[i].body);
            const dReal *lvel = dBodyGetLinearVel(obj[i].body);
            const dReal *avel = dBodyGetAngularVel(obj[i].body);
            std::cerr << "ode pos: " << pos[0] << " " << pos[1] << " " << pos[2] << " " << pos[3] << std::endl;
            
            orpheus::metamodel::PerceptualObject pobj;
            pobj.pos = btVector3(pos[0], pos[1], pos[2]);
            pobj.rot = btQuaternion(rot[0], rot[1], rot[2], rot[3]);
            pobj.lvel = btVector3(lvel[0], lvel[1], lvel[2]);
            pobj.avel = btVector3(avel[0], avel[1], avel[2]);
            img->addObject(pobj);
            
            
		}
	}
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long nowMillis = (now - epoch).total_milliseconds();
    std::cerr << "Perceiving: " << nowMillis << std::endl;
    img->setZeroTime(now);
    
    //TEST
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
    
    //std::cerr << "perception tick !" << std::endl;
}

}

}
}
