#include "Metamodel/perceptualObject.h"

#include "boost/lexical_cast.hpp"
#include "boost/uuid/uuid_io.hpp"
#include <boost/tokenizer.hpp>
#include "Tools/base64.h"

namespace orpheus
{
namespace metamodel
{

PerceptualObject::PerceptualObject() : id(boost::uuids::random_generator()())
{
    sh = "";
    shSize = btVector3(1.0f, 1.0f, 1.0f);
    mass = 1.0f;
    pos = btVector3(0.0f, 0.0f, 0.0f);
    rot = btQuaternion(0.0f, 0.0f, 0.0f, 1.0f);
    lvel = btVector3(0.0f, 0.0f, 0.0f);
    avel = btVector3(0.0f, 0.0f, 0.0f);
}

PerceptualObject::~PerceptualObject()
{
    
}

std::string PerceptualObject::toString()
{
    std::string serialObj = "";
    serialObj += boost::lexical_cast<std::string>(id)+":";
    serialObj += sh+":";
    serialObj += boost::lexical_cast<std::string>(shSize.x())+":"+boost::lexical_cast<std::string>(shSize.y())+":"+boost::lexical_cast<std::string>(shSize.z())+":";
    serialObj += boost::lexical_cast<std::string>(mass)+":";
    serialObj += boost::lexical_cast<std::string>(pos.x())+":"+boost::lexical_cast<std::string>(pos.y())+":"+boost::lexical_cast<std::string>(pos.z())+":";
    serialObj += boost::lexical_cast<std::string>(rot.x())+":"+boost::lexical_cast<std::string>(rot.y())+":"+boost::lexical_cast<std::string>(rot.z())+":"+boost::lexical_cast<std::string>(rot.w())+":";
    serialObj += boost::lexical_cast<std::string>(lvel.x())+":"+boost::lexical_cast<std::string>(lvel.y())+":"+boost::lexical_cast<std::string>(lvel.z())+":";
    serialObj += boost::lexical_cast<std::string>(avel.x())+":"+boost::lexical_cast<std::string>(avel.y())+":"+boost::lexical_cast<std::string>(avel.z());
    return base64_encode(serialObj);
}

void PerceptualObject::fromString(const std::string &str)
{
    const std::string &decodedString = base64_decode(str);
    //std::cerr << "((" << decodedString << "))" << std::endl;
    boost::char_separator<char> sep(":");
    boost::tokenizer<boost::char_separator<char> > tokens(decodedString, sep);
    int slot = 0;
    for (boost::tokenizer<boost::char_separator<char> >::iterator tok_iter = tokens.begin(); tok_iter!=tokens.end(); ++tok_iter)
    {
        const std::string tok = *tok_iter;
        //std::cerr << "slot: " << slot << " val: [" << tok << "]" << std::endl;
        switch(slot)
        {
            case 0:  boost::uuids::string_generator gen; id=gen(tok); break;
            case 1:  sh=(tok.c_str()); break;
            case 2:  shSize.setX(atof(tok.c_str())); break;
            case 3:  shSize.setY(atof(tok.c_str())); break;
            case 4:  shSize.setZ(atof(tok.c_str())); break;
            case 5:  mass=(atof(tok.c_str())); break;
            case 6:  pos.setX(atof(tok.c_str())); break;
            case 7:  pos.setY(atof(tok.c_str())); break;
            case 8:  pos.setZ(atof(tok.c_str())); break;
            case 9:  rot.setX(atof(tok.c_str())); break;
            case 10: rot.setY(atof(tok.c_str())); break;
            case 11: rot.setZ(atof(tok.c_str())); break;
            case 12: rot.setW(atof(tok.c_str())); break;
            case 13: lvel.setX(atof(tok.c_str())); break;
            case 14: lvel.setY(atof(tok.c_str())); break;
            case 15: lvel.setZ(atof(tok.c_str())); break;
            case 16: avel.setX(atof(tok.c_str())); break;
            case 17: avel.setY(atof(tok.c_str())); break;
            case 18: avel.setZ(atof(tok.c_str())); break;
        }

        slot++;
    }
}

float PerceptualObject::differenceTo(const PerceptualObject & po) const
{
    /*
    float diff = 0.0f;
    diff += (this->pos - po.pos).length();
    //diff += (this->rot - po.rot).length();
    diff += (this->lvel - po.lvel).length();
    //diff += (this->avel - po.avel).length();
    */
    
    float d1 = (this->pos - po.pos).length();
    float d2 = (this->lvel - po.lvel).length();
    
    float diff = sqrt(d1*d1 + d2*d2);
    //float diff = d1;
    
    if (this->sh != po.sh)
    {
        diff += 1000.0f;
    }
    
    return diff;
}

/*
PerceptualObject PerceptualObject::copy()
{
    PerceptualObject po;
    po.id = this->id;
    po.pos = this->pos;
    po.rot = this->rot;
    po.lvel = this->lvel;
    po.avel = this->avel;
    return po;
}
*/
}
}
