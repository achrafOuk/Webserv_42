#include "Request.hpp"
#include "../src/HttpStatusEnum.hpp"
#include "../src/utils/utils.hpp"
#include <cerrno>

Request::Request(std::vector<ServerHost>& hosts_conf)
    : Request_parse(hosts_conf, config)
    , hosts_conf(hosts_conf)
    , partion_step(0)
    , path_fd(-1)
{
    // std::cerr << "request created\n";
    file_counter = 0;
    partion_step = 0;
    is_uploading = 0;
    filename_fd = -1;
}

ServerHost& Request::get_config(void)
{
    return config;
}

std::string Request::get_requested_path(void)
{
    return requested_path;
}

std::string Request::get_temp_file(void)
{
    return temp_file;
}

int Request::get_body_fd(void)
{
    return temp_fd;
}

// LocationConfig& Request::get_location(void)
// {
//     return location;
// }

int Request::get_path_fd(void)
{
    return path_fd;
}

bool Request::path_handle(void)
{
    return true;
}

int Request::get_full_request(std::string& partial_req)
{
    size_t pos;
    std::string req;

    request += partial_req;

    pos = request.find("\r\n\r\n"); // to check if request line and headers are all came
    if(pos == std::string::npos){
        return 0;
    }
    partion_step = LINE_HEADER_LEV;
    req = partial_req.substr(0, pos);
    partial_req.erase(0, pos + 4);

    request += req;

    return 1;
}

int Request::request_handle(std::vector<char> _req)
{
    if(partion_step == REQUEST_FINISH) return 1;

    std::string req;
    if((partion_step == START && _req.size() == 0) ){
        fill_err_request(400, "Bad Request");
        return 1;
    }

    for(size_t i = 0; i < _req.size(); i++){
        req += _req[i];
    }

    // std::cerr << "+++++++++++++++++++++\n" << req << "\n++++++++++++++++++++\n";

    if (partion_step == START && !get_full_request(req)){
        return 0; // not finished
    }

    if (partion_step == LINE_HEADER_LEV){
        if (!set_data(request)){
            partion_step = REQUEST_FINISH;
            return 1;
        }
        else
            partion_step = L_H_PARSE;
    }


    if(partion_step == L_H_PARSE){
        routing_path();
        if(requested_path[0] != '.') requested_path = "." + requested_path;
        partion_step = BODY_LEV_OPEN_FILE;
    }

    if (get_method() == "DELETE")
    {
        partion_step = REQUEST_FINISH;
        return delete_request();
    }

    if(get_method() == "POST" && get_response_code() == 201 && (partion_step == BODY_LEV_OPEN_FILE || partion_step == BODY_COLLECT) && !post_request(req))
        return 0; // that mean that the request not finished yet

    if(partion_step != REQUEST_FINISH && is_redirect_code(get_response_code()))
        return 1;

    // std::cerr << "++++++ body ++++++ \n" << body << "\n--" << get_boundary() << "--" << '\n';

     if(partion_step != REQUEST_FINISH && !get_request())
        return 1;

    partion_step = REQUEST_FINISH;
    return 1;
}
