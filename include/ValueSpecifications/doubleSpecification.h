#ifndef DOUBLE_SPECIFICATION_H
#define DOUBLE_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class DoubleSpecification : public ValueSpecification
{
public:
    DoubleSpecification(double val=0.0);
    virtual ~DoubleSpecification();
    
    virtual std::string asString() const;
    virtual double asDouble() const; //direct method
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    double _value;
    
};

}
}

#endif
