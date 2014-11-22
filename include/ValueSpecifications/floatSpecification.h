#ifndef FLOAT_SPECIFICATION_H
#define FLOAT_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class FloatSpecification : public ValueSpecification
{
public:
    FloatSpecification(float val=0.0f);
    virtual ~FloatSpecification();
    
    virtual std::string asString();
    virtual float asFloat(); //direct method
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    float _value;
    
};

}
}

#endif
