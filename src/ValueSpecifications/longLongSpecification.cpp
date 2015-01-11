#include "ValueSpecifications/longLongSpecification.h"

#include <boost/lexical_cast.hpp>

namespace orpheus
{
namespace value_specifications
{

LongLongSpecification::LongLongSpecification(long long val) : ValueSpecification(), _value(val)
{
    _type = "TYPE_LONGLONG";
}

LongLongSpecification::~LongLongSpecification()
{
    
}

std::string LongLongSpecification::asString() const
{
    return boost::lexical_cast<std::string>(_value);
}

long long LongLongSpecification::asLongLong() const
{
    return _value;
}

boost::shared_ptr<ValueSpecification> LongLongSpecification::copy() const
{
    boost::shared_ptr<ValueSpecification> c = boost::shared_ptr<LongLongSpecification>(new LongLongSpecification(_value));
    return c;
}

}
}
