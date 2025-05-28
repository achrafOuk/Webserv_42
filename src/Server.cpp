#include "Server.hpp" 
#include "utils/utils.hpp"
#include <iostream>

#include "../http_handle/Request.hpp"
#include "../http_handle/Response.hpp"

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
	this->polls_fd.push_back(fd);
}

void Server::run_server()
{
	// initial poll fd
	for(int i = 0; i < this->hosts.size();i++)
	{
		this->hosts[i].get_listner_socket();
		int socket_fd = this->hosts[i].get_socket_fd();
		if (socket_fd != -1)
		{
			fcntl(socket_fd, F_SETFL,  O_NONBLOCK);
			pollfd fd;
			fd.fd = socket_fd;
			fd.events = POLLIN;
			this->polls_fd.push_back(fd);
			this->sockets.push_back(socket_fd);
			// std::cout << "listening on port: " << this->hosts[i].get_hostname() <<":"<< this->hosts[i].get_port() << "\n";
		}
		else
		{
			// std::cerr << "cannot connect into: " << this->hosts[i].get_hostname() +":"+this->hosts[i].get_port() << "\n";
		}
	}
	if (this->sockets.empty())
	{
		// std::cerr << "cannot listen to any host\n";
		return ;
		// exit(0);
	}
	std::vector<struct pollfd> polls_fd = this->polls_fd;
	struct sockaddr_storage remoteaddr; // Client address
	char buff[3072];
	for(;;)
	{
		int status = poll(&this->polls_fd[0], polls_fd.size(), -1);
		for(int i = 0; i < this->polls_fd.size(); i++)
		{
			int client_fd;
			if (this->polls_fd[i].revents == POLLIN)
			{
				// std::cout << "event\n";
				int listner_socket = is_socket_ready(this->sockets, this->polls_fd[i].fd);
				if (listner_socket != -1)
				{
					// accept new connection from a client
					socklen_t addrlen = sizeof remoteaddr;
					client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
					fcntl(client_fd, F_SETFL,  O_NONBLOCK);
					if (client_fd != -1)
					{
						// std::cout << "client:" << client_fd << "\n";
						// std::cout << "established connection with client\n";
						this->add_poll_data(client_fd, POLLIN);
					}
					else
					{
						perror("perror:");
						continue;
					}
				}
				else
				{
					// recieve data
					int sender_fd = this->polls_fd[i].fd;
					Request my_request(hosts);
					
					int bytes = recv(sender_fd, buff, sizeof(buff), 0);

					if(bytes > 0)
					{

						// for (size_t i=0; i < hosts.size();i++)
						// {
						
						// 	std::cout << "i=" << i<<  ":"<< hosts[i].get_hostname() << ":" << hosts[i].get_port() << "\n";
						// }
						std::string line;
						std::string body;
						
						buff[bytes - 1] = 0;
						my_request.request_handle(buff);

						std::cout << "the request is end\nresonse = " << my_request.get_response_code() << " " << my_request.get_response_msg() <<'\n';

						Response my_response(my_request);
						std::string response = my_response.get_response();
						std::cout << "Response=\n" << response << '\n';
						/*
						// Error_response r;
						// test.set_data(buff, r);
						// std::cout << "buffer:\n" << buff << "\n";
						std::ifstream page("./html_files/404.html");
						if (!page)
						{
							std::cerr << "cannot find the file\n";
						}
						else
						{
							while (std::getline(page, line))
							{
								body += line;
							}
						}
						
						std::string response = 
						"HTTP/1.1 404 NOT_FOUND\r\n"
						"Content-Type: text/html; charset=UTF-8\r\n"
						"Server: HyperServer\r\n"
						"Content-Length:" + int_to_string(body.size()) + "\r\n"
						"Connection: close\r\n"
						"\r\n" + body;
						*/
						if (send(sender_fd, response.c_str(), response.length(), 0) == -1)
						{
							perror("send:");
						}
					}
					else
					{
						this->close_client_connection(sender_fd);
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

void Server::set_servers_hosts(std::vector<ServerHost> &hosts)
{
	this->hosts = hosts;
}
