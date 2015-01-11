#ifndef VALUE_SPECIFICATION_H
#define VALUE_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

namespace orpheus
{
namespace value_specifications
{

class ValueSpecification
{
public:
    ValueSpecification();
    virtual ~ValueSpecification();
    
    virtual std::string asString() const = 0;
    virtual bool asBool() const;
    virtual int asInt() const;
    virtual long long asLongLong() const;
    virtual float asFloat() const;
    virtual double asDouble() const;
    //etc...
    
    virtual boost::shared_ptr<ValueSpecification> copy() const = 0;
    
    static boost::shared_ptr<ValueSpecification> Bool(bool);
    static boost::shared_ptr<ValueSpecification> Int(int);
    static boost::shared_ptr<ValueSpecification> LongLong(long long);
    static boost::shared_ptr<ValueSpecification> Float(float);
    static boost::shared_ptr<ValueSpecification> Double(double);
    static boost::shared_ptr<ValueSpecification> String(std::string);
    
    //serialization purpose
    std::string toString() const;
    static boost::shared_ptr<ValueSpecification> fromString(const std::string &);
    
protected:
    std::string _type;
    
private:
    
};

}
}

#endif
