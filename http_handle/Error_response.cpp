#include "Error_response.hpp"

Error_response::Error_response(int code)
    : error_code(code)
{}

void Error_response::set_error_code(int code)
{
    error_code = code;
}

void Error_response::set_error_msg(std::string msg)
{
    error_msg = msg;
}

int Error_response::get_error_code(void)
{
    return error_code;
}

std::string Error_response::get_error_msg(void)
{
    return error_msg;
}