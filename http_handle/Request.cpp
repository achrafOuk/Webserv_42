#include "Request.hpp"
#include "../src/HttpStatusEnum.hpp"
#include "../src/utils/utils.hpp"
#include <cerrno>

Request::Request(std::vector<ServerHost>& hosts_conf)
    : hosts_conf(hosts_conf)
    , Request_parse(hosts_conf, config)
    , path_fd(-1)
	, body_collection_step(0)
{
    std::cout << "request created\n";
}

std::string Request::get_requested_path(void)
{
    return requested_path;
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


int Request::request_handle(std::string req)
{
    // parse request and extract data from it
    if(!body_collection_step && !set_data(req))
        return 0;
    std::cout << "host =  " << get_header("Host") << '\n';

    if(!body_collection_step) routing_path();

    if (get_method() == "DELETE") return delete_request();

	if(get_method() == "POST" && !post_request(req)) // i should handle that the chunked request and the big data
        return 0; // that mean that the request not finished yet

    if(is_redirect_code(get_response_code()))
        return 1;

    if(!get_request())
        return 1;

	return 1;
}