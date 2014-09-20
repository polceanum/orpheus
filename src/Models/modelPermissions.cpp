#include "Models/modelPermissions.h"

#include "Metamodel/perceptualImage.h"

namespace orpheus
{
namespace models
{

ModelPermissions::ModelPermissions()
{
	
}

ModelPermissions::~ModelPermissions()
{
	
}

void ModelPermissions::grantAll(boost::shared_ptr<orpheus::metamodel::PerceptualImage> img)
{
    for (size_t i=0; i<img->size(); ++i)
    {
        _allowedObjects[img->getObject(i).id] = true;
    }
}

void ModelPermissions::grantPermission(boost::uuids::uuid id)
{
    _allowedObjects[id] = true;
}

void ModelPermissions::denyPermission(boost::uuids::uuid id)
{
    std::map<boost::uuids::uuid, bool>::iterator it=_allowedObjects.find(id);
    if (it != _allowedObjects.end())
    {
        _allowedObjects.erase(it);
    }
}

void ModelPermissions::clearAll()
{
    _allowedObjects.clear();
}

bool ModelPermissions::hasPermission(boost::uuids::uuid id)
{
    std::map<boost::uuids::uuid, bool>::iterator it=_allowedObjects.find(id);
    if (it != _allowedObjects.end())
    {
        return true;
    }
    return false;
}

std::vector<boost::uuids::uuid> ModelPermissions::getPermissionList()
{
    std::vector<boost::uuids::uuid> ret;
    for(std::map<boost::uuids::uuid, bool>::iterator it = _allowedObjects.begin(); it != _allowedObjects.end(); ++it)
    {
        ret.push_back(it->first);
    }
    return ret;
}

}
}
