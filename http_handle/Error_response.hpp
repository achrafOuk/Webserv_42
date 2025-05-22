// #pragma once
#ifndef ERROR_RESPONSE_HPP
#define ERROR_RESPONSE_HPP

// #include "Request.hpp"
#include <string>

class Error_response
{
    private:
        int error_code;
        std::string error_msg;

    public:
        void set_error_code(int);
        void set_error_msg(std::string);
};

#endif