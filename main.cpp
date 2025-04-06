#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <vector>
#include <iostream>
#include <cstring> // for memset, bzero, etc.
#include <fstream>

const char *PORT = "9090";
int is_server_stoped = 0;

int get_listner_socket()
{
	struct addrinfo conn_info, *res, *p;
	int listner_socket, status;

	// setup socket connection info
	bzero(&conn_info, sizeof(conn_info));
	conn_info.ai_family = AF_UNSPEC;
	conn_info.ai_socktype = SOCK_STREAM;
	conn_info.ai_flags = AI_PASSIVE;
	status = getaddrinfo(NULL, PORT, &conn_info, &res);
	if (status != 0)
	{
		std::cerr << "error: " << gai_strerror(status) << "\n";
		exit(1);
	}
	// create the socket
	for(p = res; p != NULL; p = p->ai_next)
	{
		listner_socket = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
		if (listner_socket < 0)
		{
			continue;
		}
		// Lose the pesky "address already in use" error message
		int yes = 1;
		setsockopt(listner_socket,SOL_SOCKET , SO_REUSEADDR, &yes, sizeof(int));
		// bind the socket to the connection
		if (bind(listner_socket, p->ai_addr, p->ai_addrlen) < 0)
		{
			close(listner_socket);
			continue;
		}
		break;
	}
	if (p == NULL)
	{
		return -1;
	}
	if (listen(listner_socket, 10) == -1)
	{
		return -1;
	}
	freeaddrinfo(res); // All done with this
	return listner_socket;
}

void add_poll_data(std::vector<struct pollfd> &fds, int socket_fd, int event)
{
	struct pollfd fd;
	fd.events = event;
	fd.fd = socket_fd;
	fds.push_back(fd);
}

void remote_poll_client(std::vector<struct pollfd> &fds, int socket_fd)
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

std::string get_requested_path(std::string &start_line)
{
	/* std::string requested_path; */
	
	/* return start_line.substr(start, end); */
	int start = start_line.find("/") + 1;
	int end = start_line.find(" ", start);
	return start_line.substr(start, end - start);
}

int main(int argc, char **argv)
{
	(void)argc;
	(void)argv;
	int listner_socket = get_listner_socket(), status;
	char buff[1024];
	struct sockaddr_storage remoteaddr; // Client address

	if (listner_socket == -1)
	{
		std::cerr << "cannot initiliaze the socket\n";
		return 1;
	}
	std::vector<struct pollfd> fds;
	/* fds[0].fd = listner_socket; */
	/* fds[0].events = POLLIN; */
	add_poll_data(fds,listner_socket, POLLIN);
	// main loop
	for (;;)
	{
		status = poll(&fds[0], fds.size(), -1);
		for(int i = 0; i < fds.size(); i++)
		{
			int client_fd;
			if (fds[i].revents & POLLIN)
			{
				if (fds[i].fd == listner_socket)
				{
					socklen_t addrlen = sizeof remoteaddr;
					client_fd = accept(listner_socket, (struct sockaddr *)&remoteaddr, &addrlen);
					 std::cout << "client:" << client_fd << "\n";
					if (client_fd != -1)
					{
						std::cout << "established connection with client\n";
						add_poll_data(fds, client_fd, POLLIN);
					}
				}
				else
				{
					int sender_fd = fds[i].fd;
					int bytes = recv(sender_fd, buff, sizeof(buff), 0);
					if (bytes <= 0)
					{
						close(fds[i].fd);
						remote_poll_client(fds, sender_fd);
					}
					else
					{
						buff[bytes - 1] = '\0';
						std::string buffer = buff;
						std::string start_line = buffer.substr(0, buffer.find("\r"));
						std::string request = get_requested_path(start_line);
						std::string body;
						std::cout << "request:" << request << ":" << (request == "404.html") << "\n";

						if (request == "404.html")
						{
							std::ifstream page("./html_files/404.html");
														std::string line;
							while (std::getline(page, line))
							{
								body += line;
							}
						}
						else
						{
							body = "<html><body><h1>Hello, world from HyperServer!</h1></body></html>";
						}
						std::string response = 
						    "HTTP/1.1 200 OK\r\n"
						    "Content-Type: text/html; charset=UTF-8\r\n"
						    "Server: HyperServer\r\n"
						    "Content-Length: " + std::to_string(body.length()) + "\r\n"
						    "Connection: close\r\n"
						    "\r\n" +
						    body;
						if (send(sender_fd, response.c_str(), response.length(), 0) == -1)
						{
							perror("send:");
						}
					}
				}
			}
		}
	}
	close(listner_socket);
}
