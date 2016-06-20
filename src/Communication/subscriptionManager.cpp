#include "Orpheus/Communication/subscriptionManager.h"

#include "Orpheus/Communication/requests/request_sendMentalImage.h"

namespace orpheus {
namespace communication {

SubscriptionManager::SubscriptionManager()
{

}

SubscriptionManager::~SubscriptionManager()
{
    
}

void SubscriptionManager::addSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client)
{
    _subscriptionMutex.lock();
        for (std::size_t i=0; i<_subscribers.size(); ++i)
        {
            if (_subscribers[i] == client)
            {
                std::cerr << "SubscriptionManager::addSubscriber() : Subscriber already in list. Ignoring request." << std::endl;
                _subscriptionMutex.unlock();
                return;
            }
        }
        _subscribers.push_back(client);
    _subscriptionMutex.unlock();
}

bool SubscriptionManager::hasSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client)
{
    bool has = false;
    _subscriptionMutex.lock();
        std::vector<boost::shared_ptr<orpheus::communication::tcp_client> >::iterator it;
        it = std::find(_subscribers.begin(), _subscribers.end(), client);
        if (it != _subscribers.end())
        {
            has = true;
        }
    _subscriptionMutex.unlock();
    return has;
}

void SubscriptionManager::removeSubscriber(boost::shared_ptr<orpheus::communication::tcp_client> client)
{
    _subscriptionMutex.lock();
        std::vector<boost::shared_ptr<orpheus::communication::tcp_client> >::iterator it;
        it = std::find(_subscribers.begin(), _subscribers.end(), client);
        if (it != _subscribers.end())
        {
            _subscribers.erase(it);
        }
    _subscriptionMutex.unlock();
}

void SubscriptionManager::transferSubscriptionsFrom(boost::shared_ptr<SubscriptionManager> mgr)
{
    _subscriptionMutex.lock();
        mgr->_subscriptionMutex.lock();
            _subscribers = mgr->_subscribers;
        mgr->_subscriptionMutex.unlock();
    _subscriptionMutex.unlock();

    //std::cerr << "transferred " << _subscribers.size() << " clients" << std::endl;
}

void SubscriptionManager::feedImageToSubscribers(boost::shared_ptr<orpheus::metamodel::MentalImage> img)
{
    _subscriptionMutex.lock();
    if (_subscribers.size() > 0)
    {
        std::string imgStr = ""; //img->toString()+"\n";
        if (imgStr != "\n")
        {
            for (int i=0; i<_subscribers.size(); ++i)
            {
                if (!_subscribers[i]->is_connected())
                {
                    std::cerr << "Lost connection to " << _subscribers[i]->getHost() << ":" << _subscribers[i]->getPort() << " ... unsubscribing." << std::endl;
                    _subscribers.erase(_subscribers.begin()+i);
                    i--;
                    continue;
                }

                boost::shared_ptr<orpheus::communication::request_sendMentalImage> req = boost::shared_ptr<orpheus::communication::request_sendMentalImage>(new orpheus::communication::request_sendMentalImage());
                req->img = img;
                _subscribers[i]->sendRequest(req);
            }
        }
    }
    _subscriptionMutex.unlock();
}

} } // end of namespace