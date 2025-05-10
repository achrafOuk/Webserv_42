/* #pragma once */
#ifndef SERVER
#define SERVER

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
#include "ServerHost.hpp"

class Server
{
	public:
		Server();
		void run_server();
		void set_servers_hosts(std::vector<ServerHost> &hosts);
		void add_new_host(ServerHost &host);
		void close_client_connection(int socket_fd);
		void add_poll_data(int socket_fd, int event);
		~Server();
	private:
		char buff[1024];
		std::vector<struct pollfd> polls_fd;
		std::vector<int> sockets;
		std::vector<ServerHost>hosts;
};
#endif
