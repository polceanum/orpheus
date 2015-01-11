#ifndef LONGLONG_SPECIFICATION_H
#define LONGLONG_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class LongLongSpecification : public ValueSpecification
{
public:
    LongLongSpecification(long long val=0ll);
    virtual ~LongLongSpecification();
    
    virtual std::string asString() const;
    virtual long long asLongLong() const; //direct method
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    long long _value;
    
};

}
}

#endif
