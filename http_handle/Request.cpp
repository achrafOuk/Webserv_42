#include "Request.hpp"

Request::Request(std::vector<ServerHost>& hosts_conf)
    : hosts_conf(hosts_conf)
    , Request_parse(hosts_conf, config)
{}

void Request::parse(void)
{
    
}

void Request::request_handle(std::string req)
{
    set_data(req);
    std::cout << "autoindex = " << config.get_last_location_config()->getAutoIndex() << '\n';
}