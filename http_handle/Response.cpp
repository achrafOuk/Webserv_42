#include "Response.hpp"
#include "Cgi_handler.hpp"
#include "../src/HttpStatusEnum.hpp"
#include <string>
#include <unistd.h>
// #include "../src/utils/utils.cpp"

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

std::string generate_autoindex_page(const std::string& dir_path, const std::string& request_path)
{
    DIR* dir = opendir(dir_path.c_str());
    std::ostringstream html;

    html << "<!DOCTYPE html>\n<html>\n<head><title>Index of " << request_path << "</title></head>\n";
    html << "<body>\n<h1>Index of " << request_path << "</h1>\n<hr>\n<ul>\n";

    if (!dir) {
        html << "<p>Unable to open directory: " << strerror(errno) << "</p>\n";
        html << "</ul>\n<hr>\n<address>mginx server</address>\n</body>\n</html>";
        return html.str();
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        std::string name = entry->d_name;

        // Skip "." and ".."
        if (name == "." || name == "..") continue;

        std::string full_path = dir_path + "/" + name;
        struct stat file_stat;

        if (stat(full_path.c_str(), &file_stat) == 0) {
            std::string display_name = name;
            std::string href = request_path;

            if (href.empty() || href[href.size() - 1] != '/') {
                href += "/";
            }
            href += name;

            if (S_ISDIR(file_stat.st_mode)) {
                display_name += "/";
                href += "/";
            }

            html << "<li><a href=\"" << href << "\">" << display_name << "</a></li>\n";
        }
    }

    closedir(dir);
    html << "</ul>\n<hr>\n<address>mginx server</address>\n</body>\n</html>";
    return html.str();
}


void Response::read_and_fill(int fd, std::string& file_data)
{
    if(fd == -2) // in case of the index of the webserve not exit
    {
        file_data.append(INDEX_MGINX);
        return;
    }

    if(fd == -3) // auto index case, should generate a page html with the correct file system content
    {
        file_data.append(generate_autoindex_page(request.get_requested_path(), request.get_path()));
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



std::string  Response::generate_cgi_output(std::string &file_path)
{
	/* std::cout << file_path << "\n"; */
        // make this inside a 
	std::string file_extention = file_path.substr(file_path.rfind("."));
        std::map<std::string, std::string> cgi_config = request.get_config().get_cgi_config().getCgi(); // .php
        if (cgi_config[file_extention] == "")
        {
                   error_page_generate(HTTP_UNSUPPORTED_MEDIA_TYPE);
                    return this->response;
        }
        else
        {
		if (access(file_path.c_str(), F_OK) == -1)
		{
			error_page_generate(HTTP_NOT_FOUND);
			return this->response;
		}
		else if (access(file_path.c_str(), R_OK) == -1)
		{
			error_page_generate(HTTP_FORBIDDEN);
			return this->response;
		}
		else
		{
			Cgi_handler cgi;
			std::cout << "file_path:" <<file_path << "\n";
			cgi.set_cgi_headers(request, file_path);
			cgi.run_http_request(request, *this, cgi_config[file_extention], file_path);
			this->response =  cgi.get_cgi_response();
			return this->response;
		}
        }
}

char* local_get_absolute_path(const char* relative_path) 
{
    char *resolved_path;
    return realpath(relative_path, NULL); 
}

void Response::get_error_page(int error_code, std::string& body)
{
    std::map<int, std::string> config_error_page;
    if(request.get_isLocation()) config_error_page = request.get_location().get_error_pages();
    else config_error_page = request.get_config().get_error_pages();

    // config_error_page = request.get_config().get_error_pages(); // location error pages not exist yet

    std::string path_err = config_error_page[error_code];
    // std::cout << "error path:" << path_err << "\n";
    size_t extention_pos = path_err.rfind(".");
    if (path_err.size() && extention_pos)
    {
	    std::string extention = path_err.substr(extention_pos);
	    /* std::cout << "extention_pos" << extention_pos << ":"<< path_err.size() << "\n"; */
	    if (this->is_standared_file(path_err.substr(extention_pos)))
	    {
		    // std::cout << "~~> error page:" << path_err << "\n";
		    int err_fd = -1;
		    // path_err = "." + path_err;
		    if(path_err != "." && (err_fd = open(path_err.c_str(), O_RDONLY)) > 0){
                read_and_fill(err_fd, body);
                return;
		    }
	    }
        // ./www/location/index.php
	    if (path_err[0] != '.')
		    path_err = "." + path_err;

	    //std::cout << "path error:"<< path_err << "\n";
	    //std::cout << access(path_err.c_str(), R_OK) << ":"<<path_err <<"\n";
	    if (access(path_err.c_str(), R_OK | F_OK) == 0)
	    {
            this->response = generate_cgi_output(path_err);
            std::cout << response << "\n";
            return;
	    }
    }

    switch (error_code)
    {
        case HTTP_BAD_REQUEST:
            body = ERROR_400;
            return;

        case HTTP_FORBIDDEN:
            body = ERROR_403;
            return;
        
        case HTTP_NOT_FOUND:
            body = ERROR_404;
            return;

        case HTTP_METHOD_NOT_ALLOWED:
            body = ERROR_405;
            return;

        case HTTP_LENGTH_REQUIRED:
            body = ERROR_411;
            return;

        case HTTP_PAYLOAD_TOO_LARGE:
            body = ERROR_413;
            return;

        case HTTP_UNSUPPORTED_MEDIA_TYPE:
            body = ERROR_415;
            return;
        case HTTP_INTERNAL_SERVER_ERROR:
            body = ERROR_500;
            return;
        case HTTP_NOT_IMPLEMENTED:
            body = ERROR_501;
            return;
        case HTTP_GATEWAY_TIMEOUT :
            body = ERROR_504;
            return;
    }
}


std::string Response::error_page_generate(int http_status_code)
{
    std::string body;
    get_error_page(http_status_code, body);
    if (response != "")
	    return response;
    this->response = "HTTP/1.1 " + int_to_string(http_status_code) + " "+ request.get_response_msg() + "\r\n";
    response += "Content-Length:" +  int_to_string(body.length()) + "\r\n";
    response += "Connection: close\r\n";
    response += "\r\n";
    response += body;
    return response;
}

bool Response::is_standared_file(const std::string &extention)
{
    std::vector<std::string> extensions;   

    extensions.push_back(".html");
    extensions.push_back(".htm");
    extensions.push_back(".css");
    extensions.push_back(".js");
    extensions.push_back(".json");
    extensions.push_back(".png");
    extensions.push_back(".jpg");
    extensions.push_back(".txt");

    return std::find(extensions.begin(), extensions.end(),extention) != extensions.end();
}

void Response::response_generate(void)
{
   if (request.get_method() == "DELETE")
   {
	   response = "HTTP/1.1 " + int_to_string(request.get_response_code()) + " "+ request.get_response_msg() + "\r\n";
	   response += "Content-Length: 0\r\n";
	    response += "Connection: close\r\n";
	    response += "\r\n";
	    return ;
   }
    std::string file_path =  request.get_requested_path();
    std::cout << "requested file:" << file_path << "\n";
    if((request.get_response_code() == 200 || request.get_response_code() == 201) && file_path.empty())
    {
       error_page_generate(400);
       return ;
    }
    else if (request.get_response_code() == 200 || request.get_response_code() == 201)
    {
        // make this inside a 
        std::string file_extention = file_path.substr(file_path.rfind("."));
        if ((check_path(file_path.c_str()) == 1) && !this->is_standared_file(file_extention) && !request.get_isLocation())
        {
	     this->generate_cgi_output(file_path);
	     return ;
            /* std::map<std::string, std::string> cgi_config = request.get_config().get_cgi_config().getCgi(); // .php */
            /* //std::map<std::string, std::string>::iterator it = cgi_config.begin(); */
            /* if (cgi_config[file_extention] == "") */
            /* { */
            /*     error_page_generate(HTTP_UNSUPPORTED_MEDIA_TYPE); */
            /*     return ; */
            /* } */
            /* else */
            /* { */
            /*     if (access(file_path.c_str(), F_OK) == -1) */
            /*     { */
            /*         error_page_generate(HTTP_NOT_FOUND); */
            /*         return ; */
            /*     } */
            /*     else if (access(file_path.c_str(), R_OK) == -1) */
            /*     { */
            /*         error_page_generate(HTTP_FORBIDDEN); */
            /*         return ; */
            /*     } */
            /*     else */
            /*     { */
            /*         Cgi_handler cgi; */
            /*         cgi.set_cgi_headers(request, file_path); */
            /*         cgi.run_http_request(request, *this, cgi_config[file_extention]); */
            /*         this->response =  cgi.get_cgi_response(); */
            /*         return ; */
            /*     } */
            /* } */
        }
    }
    if(request.get_response_code() == 200)
        read_and_fill(request.get_path_fd(), file_data);
    if(request.get_response_code() == 201)
        file_data = CREATED_201;
    else if (!is_redirect_code(request.get_response_code()))
        get_error_page(request.get_response_code(), file_data);

    response += "HTTP/1.1 " + int_to_string(request.get_response_code()) + " " + request.get_response_msg() + "\r\n";
    response += "Content-Type: " + (request.get_path_fd() > 0 ? get_mime_type(request.get_requested_path()) : "text/html") + "\r\n";  // make this as default, but should be handled if there provided in config 
    response += "Content-Length: " + int_to_string(file_data.length()) + "\r\n";
    response += (is_redirect_code(request.get_response_code()) ? "Location: " + request.get_requested_path() + "\r\n" : "");
    response += "Connection: keep-alive\r\n";
    response += "\r\n";
    response += file_data + "\r\n";
}

std::string Response::get_response(void)
{
    response_generate();
    return response;
}
