#ifndef SERVER_HOST
#define SERVER_HOST


#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <vector>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>

// class LocationConfig
// {
// 	private:
// 		LocationConfig();
// 	private:
// 		std::string url;
// 		bool autoindex;
// 		std::string index;
// 		std::string alias;
// 		std::vector<std::string>allowed_methods;
// 		std::map<int, std::string>redirections_pages;
// };

// class CgiConfig
// {
// 	private:
// 		CgiConfig();
// 	private:
// 		std::map<std::string, std::string>cgi;
// 		std::vector<std::string>allowed_methods;
// };

class ServerHost
{
	public:
		ServerHost();
		ServerHost(const char *hostname, const char *port);
		void get_listner_socket(const char *hostname, const char *port);
		std::string& get_hostname();
		void create_socket_fd();
		int get_socket_fd();
		std::string& get_port();
		~ServerHost();
	private:
		std::string host;
		std::string port;
		std::string server_name;
		std::string index_file;
		std::string root_folder;
		std::map<int, std::string>error_pages;
		int client_max_body_size;
		int listener_socket;
		// LocationConfig location_config;
		// CgiConfig cgi_config;
};
#endif
