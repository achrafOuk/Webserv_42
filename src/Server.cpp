#include "Server.hpp" 
#include <iostream>

Server::Server()
{
}

void Server::run_server()
{
	int socket_fd;
	for(int i = 0; i < this->hosts.size();i++)
	{
		socket_fd = this->hosts[i].get_socket_fd();
		if (socket_fd != -1)
		{
			struct pollfd fd;
			fd.fd = socket_fd;
			fd.events = POLLIN;
			this->polls_fd.push_back(fd);
			this->sockets.push_back(socket_fd);
		}
		else
		{
			std::cerr << "cannot connect into: " << this->hosts[i].get_hostname() << "\n";
		}
	}
	std::cout << "server is running\n";
	for(;;)
	{
		int status = poll(&this->polls_fd[0], this->sockets.size(), -1);
	}
}

void Server::add_new_host(ServerHost &host)
{
	this->hosts.push_back(host);
}

Server::~Server()
{
}

