/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SyntaxError.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:45:05 by aoukouho          #+#    #+#             */
/*   Updated: 2025/04/24 16:05:56 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "SyntaxError.hpp"
#include "../utils/utils.hpp"
#include <cctype>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

SyntaxError::SyntaxError()
{
}

bool SyntaxError::checkSyntax(const std::vector<Token>&tokens)
{
	size_t brace_count = 0;
	if (tokens.empty())
		return true;
	
	std::string curr;
	std::string prev;
	for (size_t i = 0; i < tokens.size();i++)
	{
		curr = tokens[i].get_directive();
		prev = i ? tokens[i-1].get_directive() : "";
		if (curr == "}") ++brace_count;
		else if (curr == "{")  --brace_count;
		if ((curr == ";" && prev == "{") || (prev == ";" && curr == "{") || (prev == "{" && curr == "{") || (prev == "}" && curr == "{"))
			return true;
	}
	return brace_count != 0;
}

bool SyntaxError::is_valid_level_one_directive(const Token &token)
{
	std::string level_one_directives[] = { "listen", "host", "server_name", "error_page", "client_max_body_size", "root", "index", "location" };
	int i = 0;
	for(; i < 8; i++)
	{
		if (token.get_directive() == level_one_directives[i])
			return true;
	}
	return false;
}

bool SyntaxError::check_if_port_is_valid(const std::string &param)
{
	int port;
	const int MAX_PORT_NUMBER = 65535;
	if (!is_string_alnum(param))
		return false;
	std::stringstream ss(param);
	ss >> port;
	return !ss.fail() && port >= 0 && port <= MAX_PORT_NUMBER;
}

bool SyntaxError::validateLevelZeroDirective(const Token& token)
{
	return (token.get_directive() != "server" || token.get_params_length() );
}

bool SyntaxError::validateLevelOneDirective(const Token& token)
{
	std::string directive = token.get_directive();
	std::vector<std::string> params = token.get_params();
	if (!this->is_valid_level_one_directive(directive))
		return true;
	if (directive == "listen")
	{
		if (params.size() != 1)
			return true;
		if (!check_if_port_is_valid(params[0]))
			return true;
	}
	else if (directive == "host")
	{
		if (params.size() != 1)
			return true;
		if (!is_valid_ip(params[0]))
			return true;
	}
	else if (directive == "server_name")
	{
		if (params.size() != 1)
			return true;
		if (!is_valid_url(params[0]))
			return true;
	}
	else if (directive == "error_page")
	{
		if (params.size() < 2)
			return false;
		int i = 0;
		while (i < params.size() - 1)
		{
			if (!is_string_alnum(params[i]))
				return false;
			int page;
			std::stringstream ss(params[i]);
			ss >> page;
			if (ss.fail() || (page < 100 || 599))
				return false;
		}
	}
	else if (directive == "client_max_body_size")
	{
		if (params.size() != 1)
			return false;
		if (!is_string_alnum(params[0]))
			return false;
		std::stringstream ss(params[0]);
		int result;
		ss >> result;
		if (ss.fail())
			return false;
	}
	else if (directive == "root")
	{
		if (params.size() != 1)
			return false;
	}
	else if (directive == "index")
	{
		if (params.size() != 1)
			return false;
		for (int i=0; i < params.size();i++)
		{
			size_t pos;
			if ((pos = params[i].find('/')) != std::string::npos)
				return false;
		}
	}
	return true;
}

bool SyntaxError::is_valid_url(const std::string &url)
{
		size_t url_size = url.size();
	if (has_illegal_chars(url) || url_size > 253)
		return false;
	size_t i = 0;
	size_t pos = 0;
	// extract url protocol
	if (!extract_and_validate_protocol(url, i))
	{
		return false;
	}
	size_t points_counter = 0;
	size_t word_counter = 0;
	size_t stop = 0;
	// check illegal characters in domain name
	if (url.find(":",i) != std::string::npos || url.find("/",i) != std::string::npos)
		return false;
	while (i < url.size())
	{
		pos = i;
		while (pos < url.size() && (std::isalpha(url[pos]) || url[pos] == '-'))
			pos++;
		std::string substr = (pos != url.size()) ? url.substr(i, pos - i) : url.substr(i);
		std::cout << substr << "\n";
		if (!is_valid_subdomain((substr)))
			return false;
		if (substr.size() != 0)
			word_counter++;
		if (url[pos] == '.') points_counter++;
		i = pos;
		i++;
	}
	return  (word_counter == points_counter + 1);
}

bool SyntaxError::validateLevelTwoDirective(const Token& token, bool is_cgi_location)
{
    static const std::string file_location_tokens[] = {"root", "autoindex", "allow_method", "index", "return", "alias"};
    static const std::string cgi_tokens[] = {"root", "cgi_path", "cgi_ext"};

    const std::string* tokens = NULL;
    size_t token_count = 0;

    if (is_cgi_location) 
    {
        tokens = cgi_tokens;
        token_count = sizeof(cgi_tokens) / sizeof(cgi_tokens[0]);
    } else 
    {
        tokens = file_location_tokens;
        token_count = sizeof(file_location_tokens) / sizeof(file_location_tokens[0]);
    }
    size_t i = 0;
    for (;i < token_count; i++) 
    {
        if (tokens[i] == token.get_directive())
		break;
    }

    std::string directive = token.get_directive();
    std::vector<std::string>params = token.get_params();
    if (params.empty())
	    return false;
    if (directive == "autoindex")
    {
	    if (params.size() != 1 || (params[0] !="on" && params[0] != "off"))
		    return false;
    }
    else if (directive == "allow_methods")
    {
	    std::set<std::string> methods = {"POST", "GET" , "DELETE" , "HEAD" , "PUT" , "OPTIONS"};
	    std::set<std::string> found_methods = {};
	    for (int i =0; i < params.size(); ++i)
	    {
		    if (methods.find(params[i]) == methods.end() || found_methods.find(params[i]) != found_methods.end())
			    return false;
		    found_methods.insert(params[i]);
	    }
    }
    
    return i != token_count;
}

bool SyntaxError::is_valid_ip(const std::string &ip)
{
	if (ip.empty())
		return false;
	int number;
	std::vector<std::string>expressions;
	size_t pos =0, i = 0, point_counter = 0, number_counter = 0;
	std::string expression;
	std::stringstream ss(ip);
	while (std::getline(ss, expression, '.'))
	{
		std::stringstream conv(expression);
		if (expression.empty())
			return false;
		int result;
		conv >> result ;
		if (ss.fail() || number < 0 || 255 < number || expressions.size() > 4)
			return false;
		expressions.push_back(expression);
	}
	return expressions.size() == 4;
}

bool SyntaxError::checkSimenticError(std::vector<Token>&tokens, int &level) 
{
	size_t i = 0;
	size_t tokens_size = tokens.size();
	std::string directive;
	int directive_index;
	if (tokens.empty())
		return true;
	while (i < tokens_size)
	{
		directive = tokens[i].get_directive(); 
		// update the level of each token
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
			i++;
			continue;
	 	}
		tokens[i].set_level(level);
		directive = tokens[i].get_directive(); 
		switch (level)
		{
			case 0:
				if (this->validateLevelOneDirective(tokens[i]))
					return true;
				break;
			case 1:
				if (validateLevelOneDirective(tokens[i]))
					return true;
				break;
			case 2:
				break;
			default: 
				// invalid nested level
				return true;
		}
		i++;
	}
	return false;
}

SyntaxError::~SyntaxError()
{
}
