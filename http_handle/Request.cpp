#include "Request.hpp"

Request::Request(ServerHost conf)
    : server_conf(conf)
    , Request_parse(server_conf)
{}

void Request::parse(void)
{
    
}

void Request::request_handle(std::string req)
{
    set_data(req);
    
}