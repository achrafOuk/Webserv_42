#include "Server.hpp" 
#include <ctime>
#include <iostream>
#include "../http_handle/Request.hpp"
#include "../http_handle/Response.hpp"
#include <cstdio> // Required for remove()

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
    for (size_t i = 0; i < this->hosts.size(); i++)
    {
        this->hosts[i].setup_listner_socket();
        int socket_fd = this->hosts[i].get_socket_fd();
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
        return;
    }
    struct sockaddr_storage remoteaddr; // Client address
    char buff[4096];
    std::map<int, Request*> client;
    std::map<int, Response*> client_response;
    std::map<int, time_t> last_activity; // track last activity
    std::vector<char> req;

    for (;;)
    {
        int status = poll(&this->polls_fd[0], polls_fd.size(), 2000); 
        if (status < 0)
        {
            // std::cout << "[here]\n";
            continue;
        }

        time_t now = std::time(NULL);
        // check for idle timeouts
        for (std::map<int, time_t>::iterator it = last_activity.begin(); it != last_activity.end(); )
        {
	    // std::cerr << "passed time :" << (now - it->second ) << "\n";
            if (now - it->second > IDLE_TIMEOUT)
            {
                int fd = it->first;

        Response my_response(*client[fd]);
		std::string response = my_response.error_page_generate(408);
		// std::cerr << "sending response" << response <<":to client:" << fd <<"\n";
		if (send(fd, response.c_str(), response.length(), 0) == -1)
		{
			std::perror("send error:");
		}
                std::cerr << "Closieg idle client: " << fd << "\n";
                close(fd);
                delete client[fd];
                client.erase(fd);
                last_activity.erase(fd);

                // remove from poll list
                for (size_t i = 0; i < polls_fd.size(); ++i)
                {
                    if (polls_fd[i].fd == fd)
                    {
                        polls_fd.erase(polls_fd.begin() + i);
                        break;
                    }
                }
            }
		++it;
        }

        for (size_t i = 0; i < this->polls_fd.size(); ++i)
        {
            int client_fd;
            if (this->polls_fd[i].revents & (POLLIN | POLLOUT))
            {
                int listner_socket = is_socket_ready(this->sockets, this->polls_fd[i].fd);
                if (listner_socket != -1)
                {
                    // accept new connection from a client
                    socklen_t addrlen = sizeof remoteaddr;
                    client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
                    if (client_fd == -1)
                    {
                        std::perror("accept");
                        continue;
                    }

                    Request *my_request = new Request(hosts);
                    Response *_response = new Response(*my_request);
                    client[client_fd] = my_request;
                    client_response[client_fd] = _response;
                    fcntl(client_fd, F_SETFL, O_NONBLOCK);
                    this->add_poll_data(client_fd, POLLIN);
                    last_activity[client_fd] = now; // start timeout
                    std::cerr << "client_fd " << client_fd << " connected\n";
                }
                else
                {
                    // receive data
                    int sender_fd = this->polls_fd[i].fd;
                    ssize_t bytes = recv(sender_fd, buff, sizeof(buff) - 1, 0);
                    if (bytes > 0 || (this->polls_fd[i].revents & POLLOUT))
                    {
                        if (bytes > 0) buff[bytes] = 0;
                        req.clear();
                        for (ssize_t j = 0; j < bytes; j++)
                        {
                            req.push_back(buff[j]);
                        }
                        int request_finished = client[sender_fd]->request_handle(req);
                        last_activity[sender_fd] = now; // update activity

                        if (request_finished || (this->polls_fd[i].revents & POLLOUT))
                        {
                            bool response_finished;
                            // Response my_response(*client[sender_fd]);
                            std::string response;

                            response_finished = (client_response[sender_fd])->get_response(response);
                            if (send(sender_fd, response.c_str(), response.length(), 0) == -1)
                                std::perror("send error:");
                            response.clear();


                            if(response_finished)
                            {
                                std::cout << "[response finished]\n";
                                close(sender_fd);
                                close(client[sender_fd]->get_body_fd());
                                delete client[sender_fd];
                                delete client_response[sender_fd];
                                client.erase(sender_fd);
                                last_activity.erase(sender_fd);
                                this->polls_fd.erase(this->polls_fd.begin() + i);
                                i--;
                                continue;
                            }
                            else{
                                polls_fd[i].events = POLLOUT;
                                continue;
                            }
                        }
                    }
                    else
                    {
                        std::cerr << "closing connection with client: " << sender_fd << "\n";
                        delete client[sender_fd];
                        client.erase(sender_fd);
                        last_activity.erase(sender_fd);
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
                std::cerr << "Closing fd due to error/hup: " << fd << std::endl;
                close(fd);
                delete client[fd];
                client.erase(fd);
                last_activity.erase(fd);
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
