#include "ValueSpecifications/intSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

IntSpecification::IntSpecification(int val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_INT";
}

IntSpecification::~IntSpecification()
{
    
}

std::string IntSpecification::asString() const
{
    return boost::lexical_cast<std::string>(_value);
}

int IntSpecification::asInt() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> IntSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<IntSpecification>(new IntSpecification(_value));
    return c;
}

}
}
