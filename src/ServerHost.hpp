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

class ServerHost
{
	public:
		ServerHost(const char *hostname, const char *port);
		void get_listner_socket(const char *hostname, const char *port);
		std::string& get_hostname();
		void create_socket_fd();
		int get_socket_fd();
		struct pollfd get_poll_fd();
		std::string& get_port();
		~ServerHost();
	private:
		std::string host;
		std::string port;
		int listener_socket;
		std::vector<struct pollfd>poll_fds;
		char buff[1024];
};
#endif
