#ifndef VALUE_BAG_H
#define VALUE_BAG_H

#include <string>
#include <vector>
#include <map>
#include "boost/shared_ptr.hpp"

#include "ValueSpecifications/valueSpecification.h"

namespace orpheus
{
namespace value_specifications
{

class ValueBag
{
public:
    ValueBag();
    virtual ~ValueBag();
    
    std::map<std::string, boost::shared_ptr<ValueSpecification> >& content();
    ValueBag copy();
    
    //serialization purpose
    std::string toString();
    static ValueBag fromString(std::string);
    
protected:
    std::map<std::string, boost::shared_ptr<ValueSpecification> > _contents;
    
private:
    
};

}
}

#endif
