#include "Orpheus/Communication/mailbox.h"

#include "Orpheus/Metamodel/mentalImage.h"

namespace orpheus {
namespace communication {

Mailbox::Mailbox()
{
    _subscriptionMentalImageCapacity = 100; //default capacity of subscription MentalImage compartment
}

Mailbox::~Mailbox()
{
    
}

void Mailbox::postSubscriptionMentalImage(boost::shared_ptr<orpheus::metamodel::MentalImage> img)
{
    _subscriptionMentalImageMutex.lock();
        _subscriptionMentalImages.push_back(img);

        //limit content to capacity
        if (_subscriptionMentalImages.size() > _subscriptionMentalImageCapacity)
        {
            _subscriptionMentalImages.erase(_subscriptionMentalImages.begin());
        }
    _subscriptionMentalImageMutex.unlock();
}

boost::shared_ptr<orpheus::metamodel::MentalImage> Mailbox::readNextSubscriptionMentalImage()
{
    boost::shared_ptr<orpheus::metamodel::MentalImage> result;
    _subscriptionMentalImageMutex.lock();
        if (_subscriptionMentalImages.size() > 0)
        {
            result = _subscriptionMentalImages[0];
            _subscriptionMentalImages.erase(_subscriptionMentalImages.begin());
        }
    _subscriptionMentalImageMutex.unlock();
    return result;
}

} } // end of namespace