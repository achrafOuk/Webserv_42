#pragma once
#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <map>
#include "../src/ServerHost.hpp"
#include "../src/LocationConfig.hpp"
#include "../src/utils/utils.hpp"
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
        std::string full_path;

        int path_fd;


    public:
        Request(std::vector<ServerHost>&);
        // void parse(void);
        void request_handle(std::string);
        std::string get_full_path(void);
        int get_path_fd(void);

        bool path_handle(void);

        // routing path
        void routing_path(void);
        bool is_location(void);
        LocationConfig& get_location(void);

        // methods handle
        bool get_request(void);

        // is_?
        // bool is_file_or_dir(std::string&);
        bool try_open(std::string&);


};


#endif