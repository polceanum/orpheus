#ifndef BOOL_SPECIFICATION_H
#define BOOL_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class BoolSpecification : public ValueSpecification
{
public:
    BoolSpecification(bool val=false);
    virtual ~BoolSpecification();
    
    virtual std::string asString();
    virtual bool asBool(); //direct method
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    bool _value;
    
};

}
}

#endif
