#include "Response.hpp"

Response::Response(Request& req)
    : request(req)
{}

bool ends_with(const std::string& path, std::string extention)
{
    int pos = path.length() - extention.length();
    if(pos < 0)
        return false;

    std::string path_ex = path.substr(pos);

    if(path_ex == extention)
        return true;

    return false;
}

std::string get_mime_type(const std::string &path) {
    if (ends_with(path, ".html") || ends_with(path, ".htm")) return "text/html";
    if (ends_with(path, ".css")) return "text/css";
    if (ends_with(path, ".js")) return "application/javascript";
    if (ends_with(path, ".json")) return "application/json";
    if (ends_with(path, ".png")) return "image/png";
    if (ends_with(path, ".jpg") || ends_with(path, ".jpeg")) return "image/jpeg";
    if (ends_with(path, ".txt")) return "text/plain";
    return "application/octet-stream"; // default fallback
}

void read_and_fill(int fd, std::string& file_data)
{
    if(fd == -2) // in case of the index of the webserve not exit
    {
        file_data.append(INDEX_MGINX);
        return;
    }

    char buffer[1024];
    ssize_t bytes;

    while((bytes = read(fd, buffer, sizeof(buffer))) > 0)
    {
        file_data.append(buffer, bytes);
    }
    close(fd);

    return ;
}

void Response::get_error_page(int error_code, std::string& body)
{
    // std::string error_page = request.get_config().get_error_pages()[error_code];
    // std::string error_page = request.get_location().get_error_page()[404];
    // if(error_page.empty()){

    // }

    switch (error_code)
    {
        case 404:
            body = ERROR_404;
            return;

        case 403:
            body = ERROR_403;
            return;

    }
}

void Response::response_generate(void)
{
    if(request.get_response_code() == 200)
        read_and_fill(request.get_path_fd(), file_data);
    else if (!is_redirect_code(request.get_response_code()))
        get_error_page(request.get_response_code(), file_data);


    response += "HTTP/" + request.get_http_v() + " " + int_to_string(request.get_response_code()) + " " + request.get_response_msg() + "\r\n";
    response += "Content-Type: " + (request.get_path_fd() > 0 ? get_mime_type(request.get_full_path()) : ".html") + "\r\n";  // make this as default, but should be handled if there provided in config 
    response += "Content-Length: " + int_to_string(file_data.length()) + "\r\n";
    response += (is_redirect_code(request.get_response_code()) ? "Location: " + request.get_full_path() + "\r\n" : "");
    response += "Connection: close\r\n";
    response += "\r\n";
    response += file_data;
}

std::string Response::get_response(void)
{
    response_generate();
    return response;
}