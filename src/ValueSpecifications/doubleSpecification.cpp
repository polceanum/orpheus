#include "ValueSpecifications/doubleSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

DoubleSpecification::DoubleSpecification(double val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_DOUBLE";
}

DoubleSpecification::~DoubleSpecification()
{
    
}

std::string DoubleSpecification::asString() const
{
    return boost::lexical_cast<std::string>(_value);
}

double DoubleSpecification::asDouble() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> DoubleSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<DoubleSpecification>(new DoubleSpecification(_value));
    return c;
}

}
}
