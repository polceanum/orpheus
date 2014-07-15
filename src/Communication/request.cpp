#include "Communication/request.h"

#include <iostream>

namespace orpheus
{
namespace communication
{

request::request(std::string whole) //whole string = msg:port:ip
{
	std::size_t found1 = whole.find(":");
	msg = whole.substr(0, found1);
	std::size_t found2 = whole.find(":", found1+1);
	port = whole.substr(found1+1,found2-found1-1);
	ip = whole.substr(found2+1);
	
	//std::cerr << whole << " => " << msg << ", <" << ip << "> : <" << port << ">" << std::endl;
}

request::request(std::string message, std::string respondIP, std::string respondPort)
{
	msg = message;
	ip = respondIP;
	port = respondPort;
}

request::~request(void)
{

}

}
}
