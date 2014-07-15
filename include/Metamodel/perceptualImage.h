#ifndef ORPHEUS_METAMODEL_PERCEPTUALIMAGE
#define ORPHEUS_METAMODEL_PERCEPTUALIMAGE

#include <boost/shared_ptr.hpp>
#include "boost/date_time/posix_time/posix_time.hpp"
#include <vector>
#include <map>

#include "Metamodel/perceptualObject.h"

namespace orpheus
{
namespace metamodel
{

class PerceptualImage
{
public:
	PerceptualImage();
	virtual ~PerceptualImage();
    
    void setZeroTime(boost::posix_time::ptime);
    boost::posix_time::ptime getZeroTime() const;
    void advanceVirtualTime(long long millis);
    long long getPassedMillis();
    long long getCurrentVirtualTime() const;
    
    void addObject(PerceptualObject);
    void removeObject(boost::uuids::uuid);
    
    PerceptualObject& accessObject(std::size_t);
    PerceptualObject& accessObject(boost::uuids::uuid);
    const PerceptualObject& getObject(std::size_t) const;
    const PerceptualObject& getObject(boost::uuids::uuid) const;
    
    bool contains(boost::uuids::uuid) const;
    
    std::size_t size() const;
    
    boost::shared_ptr<PerceptualImage> plus(boost::shared_ptr<const PerceptualImage>) const;
    boost::shared_ptr<PerceptualImage> minus(boost::shared_ptr<const PerceptualImage>) const;
    
    //void print();
    
    //test difference
    void printDiffTo(boost::shared_ptr<const PerceptualImage>) const;
    void printCorrespondenceTo(boost::shared_ptr<const PerceptualImage>) const;
    
    std::vector<boost::uuids::uuid> adjustToCorrespondWith(boost::shared_ptr<const PerceptualImage> img); //returns list of transfered ids
    
    void replaceObjectId(int index, boost::uuids::uuid replacement);
    
    bool hasDuplicates(); //sanity check !
    
    boost::shared_ptr<PerceptualImage> copy() const;
    
    std::string toString();
    static boost::shared_ptr<PerceptualImage> fromString(std::string);
	
protected:
	
private:
    
    //std::vector<btTransform> _objects;
    std::vector<boost::uuids::uuid> _objectVector;
    std::map<boost::uuids::uuid, PerceptualObject> _objectMap;
    boost::posix_time::ptime _zeroTime; //real time to which the first state of the image corresponds
    long long _passedMillis; //number of virtual milliseconds that have passed for this image to arrive in its current state
};

}
}

#endif
