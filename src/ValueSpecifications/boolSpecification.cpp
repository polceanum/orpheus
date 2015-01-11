#include "ValueSpecifications/boolSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

BoolSpecification::BoolSpecification(bool val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_BOOL";
}

BoolSpecification::~BoolSpecification()
{
    
}

std::string BoolSpecification::asString() const
{
    return boost::lexical_cast<std::string>(_value);
}

bool BoolSpecification::asBool() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> BoolSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<BoolSpecification>(new BoolSpecification(_value));
    return c;
}

}
}
