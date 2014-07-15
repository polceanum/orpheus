#include "ModelAssignment/modelAssignment.h"

#include "Models/Physics/bulletSimulation.h"
//#include "Models/ReactiveBehavior/NonLearningBoids/bird.h"
//#include "Models/ReactiveBehavior/NonLearningBoids/orphyCat.h"
#include "Models/ReactiveBehavior/NonLearningBoids2/bird2.h"
#include "Models/ReactiveBehavior/NonLearningBoids2/orphyCat2.h"

namespace orpheus
{
namespace model_assignment
{

boost::shared_ptr<ModelAssignment> ModelAssignment::_instance;

ModelAssignment::~ModelAssignment()
{
    
}

boost::shared_ptr<ModelAssignment> ModelAssignment::getInstance()
{
    if (!_instance)
	{
		_instance = boost::shared_ptr<ModelAssignment>(new ModelAssignment());
	}
	
	return _instance;
}

void ModelAssignment::learnObjectModelAssociations(std::vector<boost::uuids::uuid> transferred, boost::shared_ptr<orpheus::simulation_engine::Simulation> sim)
{
    for (size_t i=0; i<transferred.size(); ++i)
    {
        //for now do direct association
        boost::shared_ptr<orpheus::models::Model> model = sim->getModelsFor(transferred[i]);
        if (model)
        {
            _idToModel[transferred[i]] = model->copy();
        }
        else
        {
            _idToModel[transferred[i]] = boost::shared_ptr<orpheus::models::Model>(); //null
        }
    }
}

void ModelAssignment::assignModelsToSimulation(boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim) //TODO: to be changed to generic Simulation
{
    boost::shared_ptr<orpheus::metamodel::PerceptualImage> img = sim->getPerceptualImage();
    
    //create physics model
    boost::shared_ptr<orpheus::models::BulletSimulation> physics = boost::shared_ptr<orpheus::models::BulletSimulation>(new orpheus::models::BulletSimulation());
    physics->accessPermissions().grantAll(img);
    //physics->accessParameters()["gravity"] = -10+((float)rand()/RAND_MAX)*20;
    physics->applyParameters();
    sim->addModel(physics);
    
    for (size_t i=1; i<img->size(); ++i)
    {
        //test for the cat
        if (/*i>0 &&*/ img->getObject(i).sh == "SPHERE")
        {
            //boost::shared_ptr<orpheus::models::Model> orphy = boost::shared_ptr<orpheus::models::reactive_behaviors::OrphyCat>(new orpheus::models::reactive_behaviors::OrphyCat());
            boost::shared_ptr<orpheus::models::Model> orphy = boost::shared_ptr<orpheus::models::reactive_behaviors2::OrphyCat>(new orpheus::models::reactive_behaviors2::OrphyCat());
            orphy->accessPermissions().grantPermission(img->getObject(i).id);
            sim->addModel(orphy);
            continue;
        }
        
        if (/*i>0 &&*/ img->getObject(i).sh == "BOX")
        {
            continue;
        }
        
        if (img->getObject(i).sh == "CYLINDERY")
        {
            continue;
        }
        
        if (/*i>0 &&*/ img->getObject(i).sh == "CAPSULEZ")
        {
            //boost::shared_ptr<orpheus::models::Model> bird = boost::shared_ptr<orpheus::models::reactive_behaviors::Bird>(new orpheus::models::reactive_behaviors::Bird());
            boost::shared_ptr<orpheus::models::Model> bird = boost::shared_ptr<orpheus::models::reactive_behaviors2::Bird>(new orpheus::models::reactive_behaviors2::Bird());
            bird->accessPermissions().grantPermission(img->getObject(i).id);
            sim->addModel(bird);
            continue;
        }
        
        if (/*i>0 &&*/ img->getObject(i).sh == "CONE")
        {
            
            continue;
        }
        
        std::cerr << "unknown shape ?? " << img->getObject(i).sh  << std::endl;
        
        std::map<boost::uuids::uuid, boost::shared_ptr<orpheus::models::Model> >::iterator it = _idToModel.find(img->getObject(i).id);
        
        if (it != _idToModel.end())
        {
            boost::shared_ptr<orpheus::models::Model> model = (it->second);
            if (model)
            {
                model = model->copy();
                model->accessPermissions().grantPermission(img->getObject(i).id);
                sim->addModel(model);
                //std::cerr << "Transfered model !" << std::endl;
            }
            else
            {
                //std::cerr << "Transfered null model !" << std::endl;
            }
        }
        else
        {
            //
            //std::cerr << "Put random model... ";
            
            
            float rnd = _dist();
            
            if (rnd < 0.5f)
            {
                //put no model
                //std::cerr << "Choice: none" << std::endl;
            }
            else
            {
                //bird test
                //boost::shared_ptr<orpheus::models::reactive_behaviors::Bird> bird = boost::shared_ptr<orpheus::models::reactive_behaviors::Bird>(new orpheus::models::reactive_behaviors::Bird());
                /*
                boost::shared_ptr<orpheus::models::reactive_behaviors2::Bird> bird = boost::shared_ptr<orpheus::models::reactive_behaviors2::Bird>(new orpheus::models::reactive_behaviors2::Bird());
                bird->accessPermissions().grantPermission(img->getObject(i).id);
                sim->addModel(bird);
                */
                //std::cerr << "Choice: Bird" << std::endl;
            }
        }
    }
}

/*
std::vector<boost::uuids::uuid> ModelAssignment::adjustToCorrespondWith(boost::shared_ptr<const ModelAssignment> img)
{
    float cMatrix[size()][img->size()];
    int match[size()];
    float matchDist[size()];
    
    for (int i=0; i<size(); ++i)
    {
        float minDist = -1;
        for (int j=0; j<img->size(); ++j)
        {
            cMatrix[i][j] = this->getObject(i).differenceTo(img->getObject(j));
            if ((minDist < 0) || (cMatrix[i][j] < minDist))
            {
                match[i] = j;
                minDist = cMatrix[i][j];
                matchDist[i] = cMatrix[i][j];
            }
        }
    }
    
    //mean
    float meanDifference = 0.0f;
    for (int i=0; i<size(); ++i)
    {
        meanDifference += matchDist[i];
    }
    meanDifference /= size();
    
    //variation
    float variation = 0.0f;
    for (int i=0; i<size(); ++i)
    {
        float diftomean = matchDist[i]-meanDifference;
        variation += (diftomean*diftomean);
    }
    variation /= size();
    
    //standard deviation
    float sigma = sqrt(variation);
    float trustedThreshold = meanDifference+2*sigma;
    
    bool duplicate[size()];
    for (int i=0; i<size(); ++i) duplicate[i] = false;
    int duplicates = 0;
    for (int i=0; i<size()-1; ++i)
    {
        for (int j=i+1; j<size(); ++j)
        {
            if (match[i] == match[j])
            {
                duplicates++;
                duplicate[i] = true;
            }
            
        }
    }
    //std::cerr << "Duplicates: " << duplicates << std::endl;
    
    std::vector<boost::uuids::uuid> transferedIDs;
    //transfer object IDs
    int nrObjsMatched = 0;
    for (int i=0; i<size(); ++i)
    {
        if (!duplicate[i] && (matchDist[i] < trustedThreshold))
        {
            //std::cerr << match[i] << "/" << img->size() << std::endl;
            replaceObjectId(i, img->getObject(match[i]).id);
            nrObjsMatched++;
            transferedIDs.push_back(img->getObject(match[i]).id);
        }
    }
    std::cerr << "matched " << nrObjsMatched << "/" << size() << " objects" << std::endl;
    
    return transferedIDs;
}
*/

ModelAssignment::ModelAssignment() : _generator(time(0)), _dist(_generator)
{
	
}

}
}
