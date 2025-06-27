#include "Request.hpp"

Request::Request(std::vector<ServerHost>& hosts_conf)
    : hosts_conf(hosts_conf)
    , Request_parse(hosts_conf, config)
    , path_fd(-1)
{
}

std::string Request::get_requested_path(void)
{
    return requested_path;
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
    // std::cout << "req:\n" << req << '\n';

    // i should buffer the request in case of POST in a single string

    if(!set_data(req))
        return;

    routing_path();
    if(is_redirect_code(get_response_code()))
         return;

    if(get_method()== "GET") !get_request();

}