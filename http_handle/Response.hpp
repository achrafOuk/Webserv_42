#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Request.hpp"
#include "Errors_code.hpp"

class Response
{
    private:
        Request& request;
        std::string response;
        std::string file_data;


    public:
        Response(Request&);
        void response_generate(void);
        std::string get_default_err_page(int);
        std::string get_response();
        void read_and_fill(int fd, std::string& file_data);
        void get_error_page(int, std::string&);
	    std::string error_page_generate(int http_status_code);
        bool is_standared_file(const std::string &extention);
	std::string  generate_cgi_output(std::string &file_path);

};

#endif
