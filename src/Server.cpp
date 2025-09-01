#include "Server.hpp" 
#include "utils/utils.hpp"
#include <iostream>
#include "../http_handle/Request.hpp"
#include "../http_handle/Response.hpp"
#include <cstdio> // Required for remove()
#include <sys/_types/_ssize_t.h>

Server::Server()
{
}

int is_socket_ready(std::vector <int> &sockets, int polls_fd)
{
	for(unsigned long i = 0; i < sockets.size();i++)
	{
		if (polls_fd == sockets[i])
			return (sockets[i]);
	}
	return -1;
}

void Server::close_client_connection(int socket_fd)
{
	close(socket_fd);
	for (std::vector<struct pollfd>::iterator it = this->polls_fd.begin(); it != this->polls_fd.end(); ++it)
	{
		if (it->fd == socket_fd)
		{
			this->polls_fd.erase(it);
			break;
		}
	}
}

void Server::add_poll_data(int socket_fd, int event)
{
	struct pollfd fd;
	fd.events = event;
	fd.fd = socket_fd;
	fd.revents = 0;
	this->polls_fd.push_back(fd);
}

void Server::run_server()
{
	// initial poll fd
	for(size_t i = 0; i < this->hosts.size();i++)
	{
		this->hosts[i].setup_listner_socket();
		int socket_fd = this->hosts[i].get_socket_fd();
		std::cerr << "socket_fd:" << socket_fd << "\n";
		if (socket_fd != -1)
		{
			// set socket non blocking
			fcntl(socket_fd, F_SETFL, O_NONBLOCK);
			pollfd fd;
			fd.fd = socket_fd;
			fd.events = POLLIN;
			fd.revents = 0;
			this->polls_fd.push_back(fd);
			this->sockets.push_back(socket_fd);
		}
	}
	if (this->sockets.empty())
	{
		std::cerr << "cannot listen to any host\n";
		return ;
	}
	struct sockaddr_storage remoteaddr; // Client address
	char buff[50000];
	std::map<int, Request*> client;
	std::vector<char> req;
	for(;;)
	{
		int status = poll(&this->polls_fd[0], polls_fd.size(), 5);
		if (status < 0)
		{
			continue;
		}
		for(size_t i = 0; i < this->polls_fd.size(); ++i)
		{
			int client_fd;
			if (this->polls_fd[i].revents & POLLIN)
			{
				int listner_socket = is_socket_ready(this->sockets, this->polls_fd[i].fd);
				if (listner_socket != -1)
				{
					// accept new connection from a client
					socklen_t addrlen = sizeof remoteaddr;
					client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
					// start timeout here
				 	// std::cerr << "accept" << client_fd << "\n";
					Request *my_request = new Request(hosts);
					client[client_fd] = my_request;
					fcntl(client_fd, F_SETFL,  O_NONBLOCK);
					if (client_fd != -1)
						this->add_poll_data(client_fd, POLLIN);
					else
					{
						std::perror("perror:");
						continue;
					}
					std::cerr << "clien_fd" << client_fd << "\n";
				}
				else
				{
					// recieve data
					int sender_fd = this->polls_fd[i].fd;
					ssize_t bytes = recv(sender_fd, buff, sizeof(buff) - 1, 0);
					// std::cout << "bytes:"<<bytes << "\n";
					if(bytes >= 0)
					{
						buff[bytes] = 0;
						req.clear();
						for(ssize_t i = 0; i < bytes; i++){
							req.push_back(buff[i]);
						}
						int finished = 0;
						finished = client[sender_fd]->request_handle(req);
						if(finished)
						{
							std::cerr << "request finish\n";
							Response my_response(*client[sender_fd]);
							std::string response = my_response.get_response();
							if (send(sender_fd, response.c_str(), response.length(), 0) == -1)
								std::cerr << "send error\n";
							close(sender_fd);
							close(client[sender_fd]->get_body_fd());
							//remove(client[sender_fd]->get_temp_file().c_str());
							delete client[sender_fd];
							this->polls_fd.erase(this->polls_fd.begin() + i);
							i--;
							continue;
						}
					}
					else 
					{
						std::cerr << "close connection witht the client:" << sender_fd << "\n";
						delete client[sender_fd];
						close(sender_fd);
						this->polls_fd.erase(this->polls_fd.begin() + i);
						i--;
						continue;
					}
				}
		}
		else if (polls_fd[i].revents & (POLLERR | POLLHUP | POLLNVAL)) 
		{
				int fd = polls_fd[i].fd;
				close(fd);
				std::cerr << "Closing fd due to error/hup: " << fd << std::endl;
				polls_fd.erase(polls_fd.begin() + i);
				--i;
			}
		}
	}
}

void Server::add_new_host(ServerHost &host)
{
	this->hosts.push_back(host);
}

Server::~Server()
{
	for(unsigned long i = 0; i < this->sockets.size();i++)
	{
		close(this->sockets[i]);
	}
}

void Server::set_servers_hosts(std::vector<ServerHost> &hosts)
{
	this->hosts = hosts;
}
