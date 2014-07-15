#ifndef ORPHEUS_METAMODEL_OBJECT
#define ORPHEUS_METAMODEL_OBJECT

#include <boost/shared_ptr.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>

#include "btBulletDynamicsCommon.h"

#include <string>

namespace orpheus
{
namespace metamodel
{

class PerceptualObject
{
public:
	PerceptualObject();
	virtual ~PerceptualObject();
	
    boost::uuids::uuid id;
    
    std::string sh; //shape -- TODO replace the data type to something more complete -- currently just a tag
    btVector3 shSize; //different stuff depending on shape
    float mass;
    btVector3 pos; //position
    btQuaternion rot; //rotation
    btVector3 lvel; //linear velocity
    btVector3 avel; //angular velocity
    
    //PerceptualObject copy();
    std::string toString();
    void fromString(const std::string &);
    
    float differenceTo(const PerceptualObject&) const;
	
protected:
	
private:
};

}
}

#endif
