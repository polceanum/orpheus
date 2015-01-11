#include "ValueSpecifications/floatSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

FloatSpecification::FloatSpecification(float val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_FLOAT";
}

FloatSpecification::~FloatSpecification()
{
    
}

std::string FloatSpecification::asString() const
{
    return boost::lexical_cast<std::string>(_value);
}

float FloatSpecification::asFloat() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> FloatSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<FloatSpecification>(new FloatSpecification(_value));
    return c;
}

}
}
