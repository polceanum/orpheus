#include "Metamodel/perceptualImage.h"

#include "Tools/base64.h"
#include <boost/tokenizer.hpp>
#include <boost/uuid/uuid_io.hpp>         // streaming operators etc.

namespace orpheus
{
namespace metamodel
{

PerceptualImage::PerceptualImage()
{
	_zeroTime = boost::posix_time::microsec_clock::local_time(); //default
    _passedMillis = 0l;
}

PerceptualImage::~PerceptualImage()
{
    _objectVector.clear();
    _objectMap.clear();
    _passedMillis = 0l;
}

void PerceptualImage::setZeroTime(boost::posix_time::ptime time)
{
    _zeroTime = time;
}

boost::posix_time::ptime PerceptualImage::getZeroTime() const
{
    return _zeroTime;
}

void PerceptualImage::advanceVirtualTime(long long millis)
{
    _passedMillis += millis;
}

long long PerceptualImage::getPassedMillis()
{
    return _passedMillis;
}

long long PerceptualImage::getCurrentVirtualTime() const
{
    boost::posix_time::time_duration passed = boost::posix_time::milliseconds(_passedMillis);
    boost::posix_time::ptime now = _zeroTime+passed;
    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
    long long nowMillis = (now - epoch).total_milliseconds();
    
    return nowMillis;
}

void PerceptualImage::addObject(PerceptualObject po)
{
    //_objects.push_back(po);
    _objectVector.push_back(po.id);
    _objectMap[po.id] = po;
}

void PerceptualImage::removeObject(boost::uuids::uuid id)
{
    for (int i=0; i<_objectVector.size(); ++i)
    {
        if (_objectVector[i] == id)
        {
            _objectVector.erase(_objectVector.begin()+i);
            break;
        }
    }
    
    _objectMap.erase(id);
}

PerceptualObject& PerceptualImage::accessObject(std::size_t index)
{
    return _objectMap.at(_objectVector[index]);
}

PerceptualObject& PerceptualImage::accessObject(boost::uuids::uuid id)
{
    return _objectMap.at(id);
}

const PerceptualObject& PerceptualImage::getObject(std::size_t index) const
{
    return _objectMap.at(_objectVector[index]);
}

const PerceptualObject& PerceptualImage::getObject(boost::uuids::uuid id) const
{
    return _objectMap.at(id);
}

bool PerceptualImage::contains(boost::uuids::uuid id) const
{
    std::map<boost::uuids::uuid, PerceptualObject>::const_iterator it;
    it = _objectMap.find(id);
    if (it != _objectMap.end())
    {
        return true;
    }
    
    return false;
}

std::size_t PerceptualImage::size() const
{
    return _objectVector.size();
}

boost::shared_ptr<PerceptualImage> PerceptualImage::plus(boost::shared_ptr<const PerceptualImage> img) const
{
    boost::shared_ptr<PerceptualImage> result = boost::shared_ptr<PerceptualImage>(new PerceptualImage());
    
    for (std::size_t i=0; i<_objectVector.size(); ++i)
    {
        PerceptualObject obj;
        const orpheus::metamodel::PerceptualObject &first = getObject(i);
        const orpheus::metamodel::PerceptualObject &second = img->getObject(i);
        
        obj.pos = (first.pos+second.pos);
        obj.rot = (first.rot*second.rot).normalized();
        obj.lvel = (first.lvel+second.lvel);
        obj.avel = (first.avel+second.avel);
        
        result->addObject(obj);
    }
    
    return result;
}

boost::shared_ptr<PerceptualImage> PerceptualImage::minus(boost::shared_ptr<const PerceptualImage> img) const
{
    boost::shared_ptr<PerceptualImage> result = boost::shared_ptr<PerceptualImage>(new PerceptualImage());
    
    for (std::size_t i=0; i<_objectVector.size(); ++i)
    {
        PerceptualObject obj;
        const orpheus::metamodel::PerceptualObject &first = getObject(i);
        const orpheus::metamodel::PerceptualObject &second = img->getObject(i);
        
        obj.pos = (first.pos-second.pos);
        obj.rot = (first.rot*(second.rot.inverse())).normalized();
        obj.lvel = (first.lvel-second.lvel);
        obj.avel = (first.avel-second.avel);
        
        result->addObject(obj);
    }
    
    return result;
}

std::string PerceptualImage::toString()
{
    std::string serialImg = "PerceptualImage";
    
    serialImg += ":"+base64_encode(boost::lexical_cast<std::string>(getZeroTime())); //TODO change the actual way this time is transmitted, now it looks smth like: 2014-Feb-14 15:06:23.269240 which is not very generic
    
    for (std::size_t i=0; i<_objectVector.size(); ++i)
    {
        serialImg += ":"+_objectMap.at(_objectVector[i]).toString();
    }
    return base64_encode(serialImg);
}

boost::shared_ptr<PerceptualImage> PerceptualImage::fromString(std::string str)
{
    boost::shared_ptr<PerceptualImage> pim = boost::shared_ptr<PerceptualImage>(new PerceptualImage());
    
    const std::string &decodedString = base64_decode(str);
    boost::char_separator<char> sep(":");
    boost::tokenizer<boost::char_separator<char> > tokens(decodedString, sep);
    for (boost::tokenizer<boost::char_separator<char> >::iterator tok_iter = tokens.begin(); tok_iter!=tokens.end(); ++tok_iter)
    {
        const std::string tok = *tok_iter;
        if (tok == "PerceptualImage")
        {
            ++tok_iter;
            
            const std::string tok2 = *tok_iter;
            pim->setZeroTime(boost::lexical_cast<boost::posix_time::ptime>(base64_decode(tok2)));
            
            continue;
        }
        
        PerceptualObject po;
        po.fromString(tok);
        pim->_objectVector.push_back(po.id);
        pim->_objectMap[po.id] = po;
    }
    
    return pim;
}

/*
void print()
{
    std::string pr = "";
    pr += "PerceptualImage: " + 
}
*/

//test
void PerceptualImage::printDiffTo(boost::shared_ptr<const PerceptualImage> img) const
{
    if (_objectVector.size() != img->_objectVector.size())
    {
        std::cerr << "inequal number of objects (" << _objectVector.size() << " vs " << img->_objectVector.size() << ")" << std::endl;
    }
    else
    {
        for (std::size_t i=0; i<_objectVector.size(); ++i)
        {
            //btVector3 thisPos = _objectMap.at(_objectVector[i]).pos;
            //btVector3 thatPos = img->_objectMap.at(img->_objectVector[i]).pos;
            //btVector3 diff = thisPos-thatPos;
            
            btVector3 thisVel = _objectMap.at(_objectVector[i]).lvel;
            btVector3 thatVel = img->_objectMap.at(img->_objectVector[i]).lvel;
            btVector3 diff = thisVel-thatVel;
            std::cerr << "Diff " << i << ": " << diff.x() << " " << diff.y() << " " << diff.z() << " Speed(this): " << thisVel.x() << " " << thisVel.y() << " " << thisVel.z() << std::endl;
        }
    }
}

void PerceptualImage::printCorrespondenceTo(boost::shared_ptr<const PerceptualImage> img) const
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
    
    std::cerr << "cMatrix:" << std::endl;
    for (int i=0; i<size(); ++i)
    {
        for (int j=0; j<img->size(); ++j)
        {
            if (match[i] == j)
            {
                std::cerr << "X";
            }
            else
            {
                std::cerr << ".";
            }
        }
        std::cerr << " (" << matchDist[i] << ")" << std::endl;
    }
    std::cerr << std::endl;
}

std::vector<boost::uuids::uuid> PerceptualImage::adjustToCorrespondWith(boost::shared_ptr<const PerceptualImage> img)
{
    if (size() == 0) return std::vector<boost::uuids::uuid>();
    
    std::vector<int> goodIndexes;
    
    for (size_t i=0; i<img->size(); ++i)
    {
        if (!contains(img->getObject(i).id))
        {
            goodIndexes.push_back(i);
        }
    }
    
    if (goodIndexes.size() == 0) return std::vector<boost::uuids::uuid>();
    
    float cMatrix[size()][goodIndexes.size()];
    int match[size()];
    float matchDist[size()];
    
    for (size_t i=0; i<size(); ++i)
    {
        float minDist = -1;
        for (int j=0; j<goodIndexes.size(); ++j)
        {
            cMatrix[i][j] = this->getObject(i).differenceTo(img->getObject(goodIndexes[j]));
            if ((minDist < 0) || (cMatrix[i][j] < minDist))
            {
                match[i] = j;
                minDist = cMatrix[i][j];
                matchDist[i] = cMatrix[i][j];
            }
        }
    }
    
    //mean
    float mean = 0.0f;
    for (size_t i=0; i<size(); ++i)
    {
        mean += matchDist[i];
    }
    mean /= size();
    
    //variance
    float variance = 0.0f;
    for (size_t i=0; i<size(); ++i)
    {
        float dif = matchDist[i]-mean;
        variance += dif*dif;
    }
    variance /= size();
    
    bool duplicate[size()];
    for (size_t i=0; i<size(); ++i)
    {
        duplicate[i] = false;
    }
    for (size_t i=0; i<size()-1; ++i)
    {
        for (size_t j=i+1; j<size(); ++j)
        {
            if (match[i] == match[j])
            {
                duplicate[i] = true;
                duplicate[j] = true;
            }
        }
    }
    
    std::vector<boost::uuids::uuid> transferred;
    //standard deviation
    float sigma = sqrt(variance);
    //float threshold = mean+2*sigma;
    float threshold = mean+sigma;
    
    for (size_t i=0; i<size(); ++i)
    {
        if (!duplicate[i] && (matchDist[i] < threshold))
        {
            boost::uuids::uuid replacement = img->getObject(goodIndexes[match[i]]).id;
            replaceObjectId(i, replacement);
            transferred.push_back(replacement);
        }
    }
    
    return transferred;
}

void PerceptualImage::replaceObjectId(int index, boost::uuids::uuid replacement)
{
    boost::uuids::uuid origId = _objectVector[index];
    PerceptualObject origObj = _objectMap[origId];
    
    origObj.id = replacement;
    
    _objectVector[index] = replacement;
    _objectMap.erase(replacement);
    _objectMap[replacement] = origObj;
}

bool PerceptualImage::hasDuplicates()
{
    for (int i=0; i<_objectVector.size()-1; ++i)
    {
        for (int j=i+1; j<_objectVector.size(); ++j)
        {
            if (_objectVector[i] == _objectVector[j])
            {
                return true;
            }
        }
    }
    return false;
}

/*
//test
void PerceptualImage::printObjIDs()
{
    for (int i=0; i<size(); ++i)
    {
        std::cerr << getObject(i).id << std::endl;
    }
}
*/

boost::shared_ptr<PerceptualImage> PerceptualImage::copy() const //TODO: unnecessary copies are made when the object is returned. fix this later
{
    boost::shared_ptr<PerceptualImage> pim = boost::shared_ptr<PerceptualImage>(new PerceptualImage());
    
    /*
    for (int i=0; i<this->_objectVector.size(); ++i)
    {
        PerceptualObject newPo = this->_objectVector[i].copy();
        pim->_objectVector.push_back(newPo);
        pim->_objectMap[newPo.id] = newPo;
    }
    */
    
    pim->_zeroTime = _zeroTime;
    pim->_passedMillis = _passedMillis;
    
    pim->_objectVector = _objectVector;
    pim->_objectMap = _objectMap;
    
    return pim;
}

}
}
