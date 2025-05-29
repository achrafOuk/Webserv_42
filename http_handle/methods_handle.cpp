#include "Request.hpp"

bool Request::try_open(std::string& path)
{
    path.erase(0, 1);
    if(access(path.c_str(), R_OK) == -1)
    {
        if(errno == ENOENT){
            set_response_code(404);
            set_response_msg("Not Found");
            return false;
        }
        else if (errno == EACCES) {
            set_response_code(403);
            set_response_msg("Forbidden");
            return false;
        }
        else{
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
        }
    }

    path_fd = open(path.c_str(), O_RDONLY);
    if(path_fd == -1){
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
    }
    return true;
}

bool Request::get_request(void)
{
    if(check_path(full_path) == 1 && try_open(full_path))
            return false;
    return true;
}