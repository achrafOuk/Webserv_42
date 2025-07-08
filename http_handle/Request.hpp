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

#include <dirent.h>
#include <cstring>

class Request : public Request_parse
{
    private:
        std::string request;
        std::string file_name;
        ServerHost config;
        std::vector<ServerHost>& hosts_conf;
        LocationConfig location;
        bool isLocation;
        std::string requested_path;

        bool body_collection_step;

        int path_fd;


    public:
        Request(std::vector<ServerHost>&);
        // void parse(void);
        int request_handle(std::string);
        std::string get_requested_path(void);
        int get_path_fd(void);

        bool path_handle(void);

        // routing path
        void routing_path(void);
        // LocationConfig& get_location(void);

        // methods handle
        bool get_request(void);
        bool post_request(std::string&);
        bool delete_request(void);

        // for directory, try to find the correct index and check if there auto index there or return a forbiden http error
        bool join_to_index(void);
        std::string find_directory_index(std::string path); // open directory and try find propriate index{.html, .php}

        // is_?
        // bool is_file_or_dir(std::string&);
        bool try_open(std::string, int&);
};


#endif
