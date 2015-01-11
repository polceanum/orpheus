#ifndef STRING_SPECIFICATION_H
#define STRING_SPECIFICATION_H

#include <string>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class StringSpecification : public ValueSpecification
{
public:
    StringSpecification(std::string val="");
    virtual ~StringSpecification();
    
    virtual std::string asString() const;
    
    virtual boost::shared_ptr<ValueSpecification> copy() const;
    
protected:
    
private:
    std::string _value;
    
};

}
}

#endif
