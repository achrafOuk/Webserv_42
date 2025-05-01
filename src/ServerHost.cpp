/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerHost.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 17:25:28 by aoukouho          #+#    #+#             */
/*   Updated: 2025/04/07 17:26:36 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ServerHost.cpp

#include "ServerHost.hpp"
#include <cstring> // for memset, bzero, etc.

ServerHost::ServerHost(): host("127.0.0.1"), port("80")
{
	// this->host
}

ServerHost::~ServerHost()
{
}

ServerHost::ServerHost(const char *hostname, const char *port)
{
   this->host = (hostname == NULL) ? "localhost" : hostname;
   this->port = port;
   this->get_listner_socket(hostname, port);
}

std::string& ServerHost::get_hostname()
{
	return this->host;
}

std::string& ServerHost::get_port()
{
	return this->port;
}

void ServerHost::get_listner_socket(const char *hostname, const char *port) 
{
	if (port == NULL)
	{
		throw std::runtime_error("invalid port");
	}
        // Get listener socket
	struct addrinfo conn_info, *res, *p;
	int listner_socket, status;
	this->listener_socket = -1;
	bzero(&conn_info, sizeof(conn_info));
	// setup socket connection info
	conn_info.ai_family = AF_UNSPEC;
	conn_info.ai_socktype = SOCK_STREAM;
	conn_info.ai_flags = AI_PASSIVE;
	status = getaddrinfo(NULL, port, &conn_info, &res);
	if (status != 0)
	{
		std::cerr << "error connecting into " << hostname << ",reason : "<< gai_strerror(status) << " \n";
		return ;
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
		return ;
	}
	if (listen(listner_socket, 10) == -1)
	{
		return ;
	}
	this->listener_socket = listner_socket;	
	freeaddrinfo(res); // All done with this
	return ;
}

int ServerHost::get_socket_fd() 
{
    // Return socket fd
    return this->listener_socket;
}

