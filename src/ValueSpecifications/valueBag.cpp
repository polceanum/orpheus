#include "ValueSpecifications/valueBag.h"

#include "Tools/base64.h"
#include <boost/tokenizer.hpp>

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

ValueBag::ValueBag()
{
    
}

ValueBag::~ValueBag()
{
    
}

//serialization purpose
std::string ValueBag::toString()
{
    std::string str = "";
    
    std::map<std::string, boost::shared_ptr<ValueSpecification> >::iterator it;
    for (it = _contents.begin(); it != _contents.end(); ++it)
    {
        if (it != _contents.begin())
        {
            str += ":";
        }
        std::string vs = base64_encode(it->first)+":"+((it->second)->toString());
        str += base64_encode(vs);
    }
    
    return base64_encode(str);
}

ValueBag ValueBag::fromString(std::string str)
{
    ValueBag bag;
    
    const std::string &decodedString = base64_decode(str);
    boost::char_separator<char> sep(":");
    boost::tokenizer<boost::char_separator<char> > tokens(decodedString, sep);
    for (boost::tokenizer<boost::char_separator<char> >::iterator tok_iter = tokens.begin(); tok_iter!=tokens.end(); ++tok_iter)
    {
        const std::string token = (*tok_iter);
        const std::string &decodedToken = base64_decode(token);
        
        std::size_t found = decodedToken.find(":");
        
        if (found != std::string::npos)
        {
            bag._contents[base64_decode(decodedToken.substr(0, found))] = ValueSpecification::fromString(decodedToken.substr(found+1));
        }
    }
    
    return bag;
}

std::map<std::string, boost::shared_ptr<ValueSpecification> >& ValueBag::content()
{
    return _contents;
}

ValueBag ValueBag::copy() const
{
    ValueBag bag;
    
    std::map<std::string, boost::shared_ptr<ValueSpecification> >::const_iterator it;
    for (it = _contents.begin(); it != _contents.end(); ++it)
    {
        std::string vs = base64_encode(it->first)+":"+((it->second)->toString());
        
        bag._contents[it->first] = (it->second)->copy();
    }
    
    return bag;
}

}
}
