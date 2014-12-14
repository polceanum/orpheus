#ifndef ORPHEUS_METAMODEL_OBJECT
#define ORPHEUS_METAMODEL_OBJECT

#include <boost/shared_ptr.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>

//#include "btBulletDynamicsCommon.h"
#include <eigen3/Eigen/Geometry>

#include <string>

namespace orpheus
{
namespace metamodel
{

class MentalEntity
{
public:
	MentalEntity();
	virtual ~MentalEntity();
	
    boost::uuids::uuid id;
    
    std::string sh; //shape -- TODO replace the data type to something more complete -- currently just a tag
    Eigen::Vector3d shSize; //different stuff depending on shape
    double mass;
    Eigen::Vector3d pos; //position
    Eigen::Quaterniond rot; //rotation
    Eigen::Vector3d lvel; //linear velocity
    Eigen::Vector3d avel; //angular velocity
    Eigen::Vector3d force; //force
    Eigen::Vector3d torque; //torque
    
    //MentalEntity copy();
    std::string toString();
    void fromString(const std::string &);
    
    double differenceTo(const MentalEntity&) const;
	
protected:
	
private:
};

}
}

#endif
