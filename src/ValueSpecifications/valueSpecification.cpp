#include "ValueSpecifications/valueSpecification.h"

#include <iostream>

#include <boost/lexical_cast.hpp>
#include "Tools/base64.h"

#include "ValueSpecifications/boolSpecification.h"
#include "ValueSpecifications/intSpecification.h"
#include "ValueSpecifications/longLongSpecification.h"
#include "ValueSpecifications/floatSpecification.h"
#include "ValueSpecifications/doubleSpecification.h"
#include "ValueSpecifications/stringSpecification.h"

namespace orpheus
{
namespace value_specifications
{

ValueSpecification::ValueSpecification()
{
    
}

ValueSpecification::~ValueSpecification()
{
    
}

bool ValueSpecification::asBool() const
{
    return boost::lexical_cast<bool>(asString());
}

int ValueSpecification::asInt() const
{
    return boost::lexical_cast<int>(asString());
}

long long ValueSpecification::asLongLong() const
{
    return boost::lexical_cast<long long>(asString());
}

float ValueSpecification::asFloat() const
{
    return boost::lexical_cast<float>(asString());
}

double ValueSpecification::asDouble() const
{
    return boost::lexical_cast<double>(asString());
}

boost::shared_ptr<ValueSpecification> ValueSpecification::Bool(bool value)
{
    return boost::shared_ptr<BoolSpecification>(new BoolSpecification(value));
}

boost::shared_ptr<ValueSpecification> ValueSpecification::Int(int value)
{
    return boost::shared_ptr<IntSpecification>(new IntSpecification(value));
}

boost::shared_ptr<ValueSpecification> ValueSpecification::LongLong(long long value)
{
    return boost::shared_ptr<LongLongSpecification>(new LongLongSpecification(value));
}

boost::shared_ptr<ValueSpecification> ValueSpecification::Float(float value)
{
    return boost::shared_ptr<FloatSpecification>(new FloatSpecification(value));
}

boost::shared_ptr<ValueSpecification> ValueSpecification::Double(double value)
{
    return boost::shared_ptr<DoubleSpecification>(new DoubleSpecification(value));
}

boost::shared_ptr<ValueSpecification> ValueSpecification::String(std::string value)
{
    return boost::shared_ptr<StringSpecification>(new StringSpecification(value));
}

//serialization purpose
std::string ValueSpecification::toString() const
{
    std::string str = "";
    str += _type+":";
    str += base64_encode(asString());
    return base64_encode(str);
}

boost::shared_ptr<ValueSpecification> ValueSpecification::fromString(const std::string &str)
{
    boost::shared_ptr<ValueSpecification> val;
    const std::string &decoded = base64_decode(str);
    
    size_t found = decoded.find(":");
    std::string type;
    std::string value;
    
    if (found != std::string::npos)
    {
        type = decoded.substr(0, found);
        value = decoded.substr(found+1);
        value = base64_decode(value);
    }
    else
    {
        std::cerr << "ValueSpecification deserialization format error !" << std::endl;
        return val;
    }
    
    if (type == "TYPE_BOOL")
    {
        val = Bool(boost::lexical_cast<bool>(value));
    }
    else if (type == "TYPE_INT")
    {
        val = Int(boost::lexical_cast<int>(value));
    }
    else if (type == "TYPE_LONGLONG")
    {
        val = LongLong(boost::lexical_cast<long long>(value));
    }
    else if (type == "TYPE_FLOAT")
    {
        val = Float(boost::lexical_cast<float>(value));
    }
    else if (type == "TYPE_DOUBLE")
    {
        val = Double(boost::lexical_cast<double>(value));
    }
    else if (type == "TYPE_STRING")
    {
        val = String(boost::lexical_cast<std::string>(value));
    }
    else
    {
        std::cerr << "ValueSpecification deserialization type error !" << std::endl;
    }
    
    return val;
}

}
}
