#include "Server.hpp" 
#include <iostream>

Server::Server()
{
}

int is_socket_ready(std::vector <int> &sockets, int poll_fd)
{
	for(int i = 0; i < sockets.size();i++)
	{
		if (poll_fd == sockets[i])
			return (sockets[i]);
	}
	return -1;
}

void close_client_connection(std::vector<struct pollfd> &fds, int socket_fd)
{
	for (std::vector<struct pollfd>::iterator it = fds.begin(); it != fds.end(); ++it)
	{
		if (it->fd == socket_fd)
		{
			fds.erase(it);
			break;
		}
	}

}

void add_poll_data(std::vector<struct pollfd> &fds, int socket_fd, int event)
{
	struct pollfd fd;
	fd.events = event;
	fd.fd = socket_fd;
	fds.push_back(fd);
}

void Server::run_server()
{
	for(int i = 0; i < this->hosts.size();i++)
	{
		int socket_fd = this->hosts[i].get_socket_fd();
		if (socket_fd != -1)
		{
			pollfd fd;
			fd.fd = socket_fd;
			fd.events = POLLIN;
			this->polls_fd.push_back(fd);
			this->sockets.push_back(socket_fd);
		}
		else
		{
			std::cerr << "cannot connect into: " << this->hosts[i].get_hostname() +":"+this->hosts[i].get_port() << "\n";
		}
	}

	if (this->sockets.size() == 0)
	{
		exit(0);
	}
	std::vector<struct pollfd> polls_fd = this->polls_fd;
	struct sockaddr_storage remoteaddr; // Client address
	char buff[1024];
	for(;;)
	{
		int status = poll(&this->polls_fd[0], polls_fd.size(), -1);
		for(int i = 0; i < this->polls_fd.size(); i++)
		{
			int client_fd;
			if (this->polls_fd[i].revents == POLLIN)
			{
				int listner_socket = is_socket_ready(this->sockets, this->polls_fd[i].fd);
				if (listner_socket != -1)
				{
					socklen_t addrlen = sizeof remoteaddr;
					client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
					if (client_fd != -1)
					{
						std::cout << "client:" << client_fd << "\n";
						std::cout << "established connection with client\n";
						add_poll_data(this->polls_fd, client_fd, POLLIN);
					}
					else
					{
						perror("perror:");
						continue;
					}
				}
				else
				{
					int sender_fd = this->polls_fd[i].fd;
					int bytes = recv(sender_fd, buff, sizeof(buff), 0);
					if (bytes <= 0)
					{
						close(sender_fd);
						close_client_connection(this->polls_fd, sender_fd);
					}
					else
					{
						buff[bytes - 1] = 0;
						std::cout << "client send:" << buff << "\n";
					}
				}
				
			}
		}
		polls_fd = this->polls_fd;

	}

}

void Server::add_new_host(ServerHost &host)
{
	this->hosts.push_back(host);
}

Server::~Server()
{
	for(int i = 0; i < this->sockets.size();i++)
	{
		close(this->sockets[i]);
	}
}

