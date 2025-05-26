#include "Request.hpp"

Request::Request(std::vector<ServerHost>& hosts_conf)
    : hosts_conf(hosts_conf)
    , Request_parse(hosts_conf, config)
{}

bool Request::path_handle(void)
{
    return true;
}


void Request::request_handle(std::string req)
{
    if(!set_data(req)){
        if(get_response_code() != 0)
            std::cout << get_response_msg() << '\n';
        else
            std::cout << "Bed request Form\n";   // ---> i add this in case of bad kind of request geted

    }
    else
        std::cout << "Valid request\n";

    routing_path();

    // std::cout << "autoindex = " << config.get_last_location_config()->getAutoIndex() << '\n';
}