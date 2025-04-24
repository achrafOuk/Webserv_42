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
#include <deque>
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
		if (curr == "}")
			brace_count++;
		else if (curr == "{")
			brace_count--;
		if (i && ((curr == ";" && prev == "{") || (prev == ";" && curr == "{"))  )
		{
			return true;
		}
		else if (i && ((curr == "{" && prev == "}") || (prev == "}" && curr == "{"))  )
		{
			return true;
		}
		else if (i && ((curr == "{" && prev == "{") || (prev == "{" && curr == "{"))  )
		{
			return true;
		}
	}
	return brace_count != 0;
}

bool is_valid_level_one_directive(const Token &token)
{
	std::string level_one_directives[] = { "listen", "host", "server_name", "error_page", "client_max_body_size", "root", "index", "location" };
	int i = 0;
	for(; i <= 7; i++)
	{
		if (token.get_directive() == level_one_directives[i])
			return true;
	}
	return false;
}

bool check_if_port_is_valid(const std::string &param)
{
	int result;
	const int MAX_PORT_NUMBER = 65535;
	for (int i = 0; i < param.size();i++)
	{
		if (!std::isalnum(param[i]))
			return false;
	}
	std::stringstream ss(param);
	ss >> result;
	if (ss.fail() || result > MAX_PORT_NUMBER)
		return false;
	return true;
}

const std::vector<Token>create_subtokens(const std::vector<Token>&tokens, size_t start)
{
	size_t counter = 1;
	size_t i = 0;
	if (i >= tokens.size())
		return std::vector<Token>();
	std::vector<Token>subtokens;
	while (i < tokens.size() && counter)
	{
		std::string directive = tokens[i].get_directive() ;
		counter += (directive == "}") + (-1 * (directive == "{")) ;
		subtokens.push_back(tokens[i]);
		i++;
	}
	return subtokens;
}

bool checkSimenticErrorLevelOne(const std::vector<Token>&tokens, int &level, size_t &i) 
{
	int index = 0;
	if (tokens.empty())
		return true;
	/* while (i < tokens.size()) */
	/* { */
	/* 	if (!is_valid_level_one_directive(tokens[i]) && !is_stop_word(tokens[i].get_directive())) */
	/* 		return true; */
	/* 	if (tokens[i].get_directive() == "{" || tokens[i].get_directive() == "}" ) */
	/* 	{ */
	/* 		level+= (tokens[i].get_directive() == "{") + (-1 * (tokens[i].get_directive() == "}")); */
	/* 		i++; */
	/* 		checkSimenticErrorLevelOne(create_subtokens(tokens, i), level, i); */
	/* 	} */
	/* 	if (tokens[i].get_directive() == "listen") */
	/* 	{ */
	/* 		if (tokens[i].get_params_length() != 1) */
	/* 			return true; */
	/* 	} */
	/* 	i++; */
	/* } */
	level = 0;
	std::string directive;
	while (i < tokens.size())
	{
		directive = tokens[i].get_directive(); 
		if (is_stop_word(directive)) 
		{
			level+= (tokens[i].get_directive() == "{") + (-1 * (tokens[i].get_directive() == "}"));
			i++;
	 	}
		/* tokens[i].set_level(level); */
		i++;
	}
	return false;
}

bool SyntaxError::checkSimenticError(std::vector<Token>&tokens, int &level) 
{
	size_t i = 0;
	size_t tokens_size = tokens.size();
	if (tokens.empty())
		return true;
	std::string directive;
	while (i < tokens_size)
	{
		directive = tokens[i].get_directive(); 
		// update the level of each token
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
			/* std::cout << "level:" << level << "\n"; */
			i++;
			continue;
	 	}
		tokens[i].set_level(level);
		directive = tokens[i].get_directive(); 
		switch (level)
		{
			case 0:
				if (directive != "server" || tokens[i].get_params_length() )
					return true;
			break;
			case 1:
			if (!is_valid_level_one_directive(directive))
			{
				std::cout << directive << "|\n";
				return false;
			}
			break;
			case 2:
				break;
			default: 
				return true;
		}

		/* if (level == 0) */
		/* { */
		/* 	if (directive != "server" || tokens[i].get_params_length() ) */
		/* 		return true; */
		/* } */
		/* else if (level == 1) */
		/* { */
		/* } */
		/* else if (level == 3) */
		/* { */
		/* 	return true; */
		/* } */
		i++;
	}
	return false;
}

SyntaxError::~SyntaxError()
{
}
