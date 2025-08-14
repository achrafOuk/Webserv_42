
#include "Cgi_handler.hpp"
#include <cstring>
#include <cstdlib>
#include "Cgi_handler.hpp"
#include "../src/utils/utils.hpp"

#include <cstdlib>
#include <sys/types.h>
#include <sys/unistd.h>
#include <sys/wait.h>
#include "Cgi_handler.hpp"
#include "Request.hpp"

#include <iostream>
#include <cstdlib>     // for realpath, free
#include <cstring>     // for strerror
#include "Errors_code.hpp"

#include <unistd.h>

void Cgi_handler::set_cgi_path(std::string& cgi_path) 
{
    this->cgi_path = cgi_path;
}

char* get_absolute_path(const char* relative_path) 
{
    char *resolved_path;
    return realpath(relative_path, NULL); 
}

void Cgi_handler::set_cgi_headers(Request &request, std::string &relative_path) 
{
    std::string query_strings;

    // extract query params
    std::map<std::string, std::string>::iterator it = request.get_query().begin();
    while (it != request.get_query().end())
    {
	    query_strings += it->first + "=" + it->second;
	    ++it;
	    if (it != request.get_query().end())
	    {
		query_strings += "&";
	    }
    }
    // extract the host
    std::string Host = request.get_header("Host"); 
    std::string host = Host; 
    std::string port = "80"; 
    size_t host_pos = Host.find(":"); 
    if (host_pos != std::string::npos)
    {
	    host = Host.substr(0, host_pos);
	    port = Host.substr(host_pos + 1);
    }

    std::map<std::string, std::string> cgi_env;

    char* file_path = get_absolute_path(relative_path.c_str());
    std::string root = file_path;
    // get the absolute path of the file:
    cgi_env["REDIRECT_STATUS"] = "200";
    cgi_env["REQUEST_METHOD"]   = request.get_method();
    cgi_env["QUERY_STRING"]     = query_strings;
    // content for POST request body
    try
    {
	    cgi_env["CONTENT_LENGTH"]   = request.get_header("Content-Length");
    }
    catch(...)
    {
	    cgi_env["CONTENT_LENGTH"]   = "0";
    }
    try
    {
	    cgi_env["CONTENT_TYPE"]     = request.get_header("Content-Type");
    }
    catch(...)
    {
	    cgi_env["CONTENT_TYPE"]     = "";
    }
    try
    {
        cgi_env["HTTP_COOKIE"]  = request.get_header("Cookie"); 
    }
    catch (...)
    {
        cgi_env["HTTP_COOKIE"]  = ""; 
    }
    cgi_env["REMOTE_ADDR"]       = "127.0.0.1";
	cgi_env["REMOTE_HOST"]       = host;
	/* cgi_env["REMOTE_USER"]    = ""; */
	/* cgi_env["AUTH_TYPE"]      = ""; */
	cgi_env["GATEWAY_INTERFACE"] = "CGI/1.1";
	cgi_env["SERVER_NAME"]       = host;
	cgi_env["SERVER_PORT"]       = port;
	cgi_env["HTTP_HOST"]         = Host;
	cgi_env["SERVER_SOFTWARE"]   = "Webserv42";
	cgi_env["SERVER_PROTOCOL"]   = "HTTP/1.1";

	cgi_env["SCRIPT_NAME"]       = request.get_requested_path(); // URL path
	cgi_env["SCRIPT_FILENAME"]   = file_path;                    // FS path
	cgi_env["PATH_INFO"]         = "";                           // URL path data after script name
	cgi_env["DOCUMENT_ROOT"]     = root.substr(0, root.rfind("/"));
	cgi_env["PATH_TRANSLATED"]   = file_path;                    // Filesystem path derived from PATH_INFO

    it = cgi_env.begin();
    size_t j = 0;
    // to free
    cgi_headers_char = new char*[cgi_env.size() + 1];
    for (;it != cgi_env.end();++it,++j)
    {
        std::string env_pair = it->first + "=" + it->second;
        cgi_headers_char[j] = convert_string_to_char(env_pair); // to free after
    }
    free(file_path);
    this->cgi_headers_char[j] = NULL; 
}

char** Cgi_handler::get_cgi_headers() 
{
    return this->cgi_headers_char;
}



bool Cgi_handler::run_http_request(Request &request) 
{
	int out_pipes[2]; 
	if (pipe(out_pipes) == -1) 
	{
	    this->response = "HTTP/1.1 500 Internal Server Error\r\n"
			     "Content-Type: text/plain\r\n"
			     "Content-Length: 21\r\n"
			     "Connection: close\r\n\r\n"
			     "Internal Server Error";
	    return true;
	}
	if (fcntl(out_pipes[0], F_SETFL, O_NONBLOCK) == -1) 
	{
	    close(out_pipes[0]); close(out_pipes[1]);
	    this->response = "HTTP/1.1 500 Internal Server Error\r\n"
			     "Content-Type: text/plain\r\n"
			     "Content-Length: 21\r\n"
			     "Connection: close\r\n\r\n"
			     "Internal Server Error";
	    return true;
	}

	pid_t pid = fork(); 
	if (pid == -1) 
	{
	    close(out_pipes[0]); close(out_pipes[1]);
	    this->response = "HTTP/1.1 500 Internal Server Error\r\n"
			     "Content-Type: text/plain\r\n"
			     "Content-Length: 21\r\n"
			     "Connection: close\r\n\r\n"
			     "Internal Server Error";
	    return true;
	}
	else if (pid == 0) 
	{
	    // Child process — setup CGI I/O
	    close(out_pipes[0]); 
	    dup2(out_pipes[1], STDOUT_FILENO);
	    close(out_pipes[1]); 
	    int post_body_fd = -1; 
	    if (request.get_method() == "POST")
	    {
		post_body_fd = request.get_body_fd(); 
		lseek(post_body_fd, 0, SEEK_SET); // to remove
		if (post_body_fd == -1)
			exit(255);
		dup2(post_body_fd, 0);
		ssize_t n; char buff[300];
	        // close(post_body_fd);
	    }
	    char cgi[] = "/usr/bin/php-cgi";
	    std::string file_path = request.get_requested_path();
	    std::cerr << file_path << "\n";
	    char *path = get_absolute_path(file_path.c_str());
	    // std::cerr << "path:" << path << "\n";
	    if (path == NULL)
		exit(255);
	    char *str[] = {cgi, path, NULL};
	    execve(cgi, str, this->cgi_headers_char);
	    perror("error");
	    free(path);
	    exit(255);
	}

	close(out_pipes[1]); 

	int status = 0;
	time_t start = time(NULL);
	double timeout_time = 5.0; // seconds
	bool timed_out = false;

	while (true)
	{
	    pid_t result = waitpid(pid, &status, WNOHANG);

	    if (result == -1)
	    {
		close(out_pipes[0]);
		this->response = "HTTP/1.1 500 Internal Server Error\r\n"
				 "Content-Type: text/plain\r\n"
				 "Content-Length: 21\r\n"
				 "Connection: close\r\n\r\n"
				 "Internal Server Error";
		return true;
	    }
	    else if (result == pid)
	    {
		// Child finished
		break;
	    }

	    double elapsed_time = difftime(time(NULL), start);
	    if (elapsed_time >= timeout_time)
	    {
		// Timeout — kill CGI process
		kill(pid, SIGKILL);
		waitpid(pid, &status, 0);
		timed_out = true;
		break;
	    }

	    usleep(10000); // avoid busy loop
	}

	// Read whatever was produced (if any)
	char buff[4096];
	std::ostringstream oss;
	ssize_t n;
	while ((n = read(out_pipes[0], buff, sizeof(buff))) > 0)
	    oss.write(buff, n);
	close(out_pipes[0]);

	if (timed_out)
	{
	    this->response = "HTTP/1.1 504 Gateway Timeout\r\n"
			     "Content-Type: text/plain\r\n"
			     "Content-Length: 15\r\n"
			     "Connection: close\r\n\r\n"
			     "Gateway Timeout";
	    return true;
	}
	if (n == -1)
	{
	    this->response = "HTTP/1.1 500 Internal Server Error\r\n"
			     "Content-Type: text/plain\r\n"
			     "Content-Length: 21\r\n"
			     "Connection: close\r\n\r\n"
			     "Internal Server Error";
	    return true;
	}

	// Process CGI response
	std::ostringstream response_stream;
	std::string cgi_response = oss.str();
	int exit_code = WEXITSTATUS(status);

	// Parse Status header if present
	size_t status_pos = cgi_response.find("Status:");
	size_t start_pos = 0;
	if (status_pos != std::string::npos)
	{
	    cgi_response.replace(status_pos, 7, "HTTP/1.1");
	    start_pos = cgi_response.find("\r\n", start_pos) + 2;
	    response_stream << cgi_response.substr(0, start_pos);
	}
	else
	{
	    response_stream << "HTTP/1.1 " 
			    << (exit_code == 0 ? "200 OK" : "500 Internal Server Error") 
			    << "\r\n";
	}

	// Extract headers
	std::map<std::string, std::string> headers;
	size_t header_pos = 0;
	size_t end_pos = 0;
	std::string body;

	while (start_pos != cgi_response.size())
	{
	    header_pos = cgi_response.find(":", start_pos);
	    if (header_pos == std::string::npos)
		break;
	    end_pos = cgi_response.find("\r\n", header_pos);
	    if (end_pos == std::string::npos)
		break;
	    if (header_pos == std::string::npos && 
		cgi_response.substr(start_pos, end_pos - start_pos) == "")
		break;
	    std::string header = capitalize_header(cgi_response.substr(start_pos, header_pos - start_pos));
	    std::string value = cgi_response.substr(header_pos + 1, end_pos - header_pos - 1);
	    headers[header] = value;
	    start_pos = end_pos + 2; 
	}

	// Extract body
	size_t body_pos = cgi_response.find("\r\n\r\n");
	if (body_pos != std::string::npos)
	    body = cgi_response.substr(body_pos + 4);
	if (headers.size() == 0)
	    body = cgi_response;

	// Write headers back to client
	for (std::map<std::string, std::string>::iterator it = headers.begin(); it != headers.end(); ++it)
	    response_stream << it->first << ":" << it->second << "\r\n";

	// Add defaults if missing
	if (headers["Content-Length"] == "")
	    response_stream << "Content-Length: " << body.length() << "\r\n";
	if (headers["Content-Type"] == "")
	    response_stream << "Content-Type: text/html\r\n";
	if (headers["Connection"] == "")
	    response_stream << "Connection: close\r\n";
	response_stream << "\r\n" << body;
	this->response = response_stream.str();
	return true;
}


std::string& Cgi_handler::get_cgi_response()
{
	return this->response;
}

Cgi_handler::~Cgi_handler() 
{
   // size_t i = 0;
   // while (cgi_headers_char[i] != NULL)
   // {
	   // delete (cgi_headers_char[i]);
	   // cgi_headers_char[i] = NULL;
	   // i++;
   // }
   // delete cgi_headers_char;
}
