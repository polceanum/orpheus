#ifndef ORPHEUS_MODEL_PERMISSIONS_H
#define ORPHEUS_MODEL_PERMISSIONS_H

#include <vector>
#include <string>
#include <map>
#include <boost/uuid/uuid.hpp>
#include <boost/shared_ptr.hpp>

namespace orpheus
{
namespace metamodel
{
class PerceptualImage;
}
namespace models
{

class ModelPermissions
{
public:
	ModelPermissions();
	virtual ~ModelPermissions();
	
    void grantAll(boost::shared_ptr<orpheus::metamodel::PerceptualImage>);
    void grantPermission(boost::uuids::uuid);
    void denyPermission(boost::uuids::uuid);
    void clearAll();
    
    bool hasPermission(boost::uuids::uuid);
    
    std::vector<boost::uuids::uuid> getPermissionList();
    
protected:
	
private:
    std::map<boost::uuids::uuid, bool> _allowedObjects;
};

}
}

#endif
