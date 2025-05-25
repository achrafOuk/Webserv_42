#pragma once
#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <map>
#include "../src/ServerHost.hpp"
#include "../src/LocationConfig.hpp"
// #include "Error_response.hpp"
#include "Request_parse.hpp"

class Request : public Request_parse
{
    private:
        std::string request;
        std::string file_name;
        ServerHost config;
        std::vector<ServerHost>& hosts_conf;
        LocationConfig location;


    public:
        Request(std::vector<ServerHost>&);
        // void parse(void);
        void request_handle(std::string);

        bool path_handle(void);

        void routing_path(void);
        bool is_location(void);


};


#endif