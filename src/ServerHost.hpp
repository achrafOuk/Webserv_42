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

class ServerHost
{
	public:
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
		int client_max_body_size;
		std::map<int, std::string>error_pages;
		// need to impliment location class 
		int listener_socket;
};
#endif
