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
	for (int i = 0; i < param.size();i++)
	{
		if (!std::isdigit(param[i]))
			return false;
	}
	std::stringstream ss(param);
	ss >> port;
	return !ss.fail() && port >= 0 && port <= 65535;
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
	if (directive == "host")
	{
		if (params.size())
			return true;
		// check if it is a valid url or valid IPV4 ip
		return is_valid_ip(params[0]);
	}
	return false;
}

bool SyntaxError::is_valid_url(const std::string &url)
{
	return true;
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
