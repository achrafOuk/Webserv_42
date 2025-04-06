#pragma once

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <vector>
#include <iostream>

class Server
{
	private:
		int socket_listner;
		std::vector<struct pollfd> fds;
	public:
		Server(std::string &hostname, int port);
		struct addrinfo* setup_socket_info();
		int create_socket();
		void initiale_poll_fds();
		void add_new_client(int event);
		void remove_client(int client_id);
		void run_server();

		// close socket
		~Server();
};
