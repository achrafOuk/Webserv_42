#include "Request.hpp"
#include "../src/HttpStatusEnum.hpp"
#include "../src/utils/utils.hpp"
#include <cerrno>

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


void Request::request_handle(std::string req)
{
    // parse request and extract data from it
    if(!set_data(req))
        return;
    routing_path();

    if (this->get_method() == "DELETE")
    {
	    std::string file_path =  '.' + this->get_requested_path();
	    int path_type = check_path_type(file_path.c_str());
	    switch(path_type)
	    {
		case -1 :
			this->fill_err_rquest(HTTP_NOT_FOUND, "Page not found");
			break;
		case 0 :
			this->fill_err_rquest(HTTP_FORBIDDEN, "Forbidden");
			break;
		case 1:
			if (access(file_path.c_str(), W_OK) == -1)
			{
				if (errno == EACCES)
					this->fill_err_rquest(HTTP_FORBIDDEN, "Forbidden");
				else
					this->fill_err_rquest(500, "Internal error");
			}
			this->fill_err_rquest(HTTP_NO_CONTENT, "No content");
	    }
	    return ;
    }
    if(is_redirect_code(get_response_code()))
         return;

    if(!get_request()){
        return ;
    }
}
