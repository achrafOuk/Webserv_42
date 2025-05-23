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
    if(!set_data(req)){
        if(get_error_code() != 0)
            std::cout << get_error_msg() << '\n';
        else
            std::cout << "Bed request Form\n";   // ---> i add this in case of bad kind of request geted

    }
    else
        std::cout << "pass\n";
    // std::cout << "autoindex = " << config.get_last_location_config()->getAutoIndex() << '\n';
}