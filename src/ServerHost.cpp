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
#include "LocationConfig.hpp"
#include <cstring> // for memset, bzero, etc.


ServerHost::ServerHost(): host("127.0.0.1"), port("80"),has_error_in_config(false), listener_socket(-1), client_max_body_size(-1)
{
//	indexes_files.push_back("index.html");
}


ServerHost::~ServerHost()
{
}

ServerHost::ServerHost(const char *hostname, const char *port)
{
   this->host = (hostname == NULL) ? "localhost" : hostname;
   this->port = port;
   this->has_error_in_config = false;
  // indexes_files.push_back("index.html");
}

bool ServerHost::operator<(const ServerHost &other) const
{
	if (host < other.host)
		return true;
	if (host > other.host)
		return false;
	return port < other.port;}

std::string& ServerHost::get_hostname()
{
	return this->host;
}

std::string& ServerHost::get_port()
{
	return this->port;
}

void ServerHost::get_listner_socket() 
{
        // Get listener socket
	struct addrinfo conn_info, *res, *p;
	int listner_socket, status;
	// to remove
	this->listener_socket = -1;
	bzero(&conn_info, sizeof(conn_info));
	// setup socket connection info
	conn_info.ai_family = AF_UNSPEC;
	conn_info.ai_socktype = SOCK_STREAM;
	conn_info.ai_flags = AI_PASSIVE;
	status = getaddrinfo(this->host.c_str(), this->port.c_str(), &conn_info, &res);
	// std::cerr << "host:" << this->host.c_str() << ",port : "<< port << " \n";
	if (status != 0)
	{
		// std::cerr << "error connecting into " << this->host.c_str() << ",reason : "<< gai_strerror(status) << " \n";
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
		freeaddrinfo(res); // All done with this
		// std::cout << "here 1 \n";
		return ;
	}
	if (listen(listner_socket, 10) == -1)
	{
		freeaddrinfo(res); // All done with this
		// std::cout << "here 2 \n";
		return ;
	}
	freeaddrinfo(res); // All done with this
	this->listener_socket = listner_socket;	
	// std::cout << "here\n";
}

int ServerHost::get_socket_fd() 
{
    // Return socket fd
    return this->listener_socket;
}


// Getters

std::string& ServerHost::get_server_name() {
	return server_name;
}


// std::vector&<std::string> get_indexes_files();
std::vector<std::string>& ServerHost::get_indexes_files() {
	return indexes_files;
}

std::string& ServerHost::get_root_folder() {
	return root_folder;
}

std::map<int, std::string> ServerHost::get_error_pages() {
	return error_pages;
}

int ServerHost::get_client_max_body_size() const {
	return client_max_body_size;
}

bool ServerHost::get_has_error_in_config() const {
	return has_error_in_config;
}

// Setters
void ServerHost::set_hostname(const std::string& hostname) {
	host = hostname;
}

void ServerHost::set_port(const std::string& p) 
{
	this->port = p;
	// std::cout << this->port << "\n";
}

void ServerHost::set_server_name(const std::string& name) {
	this->server_name = name;
}

void ServerHost::set_index_file(const std::string& file) {
	indexes_files.push_back(file);
}

void ServerHost::set_root_folder(const std::string& folder) {
	this->root_folder = folder;
}

void ServerHost::set_error_pages(const std::map<int, std::string>& pages) {
	this->error_pages = pages;
}

void ServerHost::set_error_page(int error, const std::string& page)
{
	this->error_pages[error] = page;
}

void ServerHost::set_client_max_body_size(int size) {
	this->client_max_body_size = size;
}

void ServerHost::set_has_error_in_config(bool has_error) {
	this->has_error_in_config = has_error;
}

void ServerHost::set_socket_fd(int fd) {
	this->listener_socket = fd;
}

void ServerHost::add_new_location_config()
{
	this->location_config.push_back(LocationConfig());
}

LocationConfig* ServerHost::get_last_location_config()
{
	return &this->location_config.back();
}

std::vector<LocationConfig> ServerHost::get_locations_config()
{
	return location_config;
}


CgiConfig& ServerHost::get_cgi_config()
{
	return this->cgi_config;
}

const std::vector<std::string>& ServerHost::getAllowedMethods() const 
{
	return allowed_methods;
}

void ServerHost::addAllowedMethod(const std::string& method )
{
	this->allowed_methods.push_back(method);
}
