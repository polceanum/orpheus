#ifndef ORPHEUS_REQUEST_H
#define ORPHEUS_REQUEST_H

#include <string>

namespace orpheus
{
namespace communication
{

class request
{
public:
	request(std::string); //whole message // message:port:ip
	request(std::string, std::string, std::string); //message, respondIP, respondPort
	virtual ~request(void);
	
	std::string msg;
	std::string ip;
	std::string port;
};

}
}

#endif
