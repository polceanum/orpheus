#ifndef VALUE_BAG_H
#define VALUE_BAG_H

#include <string>
#include <vector>
#include <map>
#include "boost/shared_ptr.hpp"

namespace orpheus
{
namespace value_specifications
{
class ValueSpecification;

class ValueBag
{
public:
    ValueBag();
    virtual ~ValueBag();
    
    std::map<std::string, boost::shared_ptr<ValueSpecification> >& content();
    bool contains(std::string) const;
    boost::shared_ptr<const ValueSpecification> get(std::string) const;
    
    ValueBag copy() const;
    
    void setValuesFrom(const ValueBag&);
    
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
