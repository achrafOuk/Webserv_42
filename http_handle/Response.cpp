#include "Response.hpp"

Response::Response(Request& req)
    : request(req)
{}

bool ends_with(const std::string& path, std::string extention)
{
    std::string path_ex = path.substr(path.length() - extention.length());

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

std::string read_file(int fd)
{
    char buffer[1024];
    ssize_t bytes;
    std::string file_data;

    while((bytes = read(fd, buffer, sizeof(buffer))) > 0)
    {
        file_data.append(buffer, bytes);
    }
    close(fd);

    return file_data;
}

void Response::response_generate(void)
{
    if(request.get_path_fd() != -1)
        file_data = read_file(request.get_path_fd());
    else if(request.get_response_code() == 404)
        file_data = ERROR_404;
    // else
    //     std::cout << "the file required return -1\n" << request.get_response_code() << ": " << request.get_response_msg() << '\n'; 

    response += "HTTP/" + request.get_http_v() + " " + int_to_string(request.get_response_code()) + " " + request.get_response_msg() + "\r\n";
    response += "Content-Type: " + get_mime_type(request.get_full_path()) + "\r\n";
    response += "Content-Length: " + int_to_string(file_data.length()) + "\r\n";
    response += "Connection: close\r\n";
    response += "\r\n";
    response += file_data;
}

std::string Response::get_response(void)
{
    response_generate();
    return response;
}