#include "Request.hpp"

Request::Request(std::vector<ServerHost>& hosts_conf)
    : hosts_conf(hosts_conf)
    , Request_parse(hosts_conf, config)
    , path_fd(-1)
{
}

std::string Request::get_full_path(void)
{
    return full_path;
}

LocationConfig& Request::get_location(void)
{
    return location;
}

int Request::get_path_fd(void)
{
    return path_fd;
}

bool Request::path_handle(void)
{
    return true;
}


void Request::request_handle(std::string req)
{
    if(!set_data(req))
        return;

    routing_path();

    if(!get_request()){
        // get the error pages for any case
        // std::cout << "request ends with code = " << get_response_code() << '\n';
        return ;
    }

    // std::cout << "autoindex = " << config.get_last_location_config()->getAutoIndex() << '\n';
}