#include "Error_response.hpp"

void Error_response::set_error_code(int code)
{
    error_code = code;
}

void Error_response::set_error_msg(std::string msg)
{
    error_msg = msg;
}