#ifndef INT_SPECIFICATION_H
#define INT_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class IntSpecification : public ValueSpecification
{
public:
    IntSpecification(int val=0);
    virtual ~IntSpecification();
    
    virtual std::string asString() const;
    virtual int asInt() const; //direct method
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    int _value;
    
};

}
}

#endif
