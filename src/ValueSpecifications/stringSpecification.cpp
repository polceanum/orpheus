#include "ValueSpecifications/stringSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

StringSpecification::StringSpecification(std::string val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_STRING";
}

StringSpecification::~StringSpecification()
{
    
}

std::string StringSpecification::asString() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> StringSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<StringSpecification>(new StringSpecification(_value));
    return c;
}

}
}
