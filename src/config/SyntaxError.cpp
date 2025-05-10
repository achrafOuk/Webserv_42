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
#include <cstddef>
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
		if (curr == "{") ++brace_count;
		else if (curr == "}")  --brace_count;
		if ((curr == ";" && prev == "{") || (prev == ";" && curr == "{") || (prev == "{" && curr == "{") || 
		(prev == "}" && curr == "{"))
		{
			std::cerr << "[ERROR] Syntax error: unexpected sequence '" << prev << " " << curr << "' at token index " << i << "\n";
			return true;
		}
	}
	if (brace_count != 0)
        {
		std::cerr << "[ERROR] Syntax error: unmatched braces, check for missing '{' or '}'\n";
		return true;
	}
        return false;
}

bool SyntaxError::is_valid_level_one_directive(const Token &token)
{
	std::string level_one_directives[] = { "listen", "host", "server_name", "error_page", "client_max_body_size", "root", "index", "location" };
	size_t i = 0;
	size_t directives_length = sizeof(level_one_directives) / sizeof(std::string);
	for(; i < directives_length; i++)
	{
		if (token.get_directive() == level_one_directives[i])
			return true;
	}
	std::cerr << "[ERROR] Invalid directive " << token.get_directive() << "\n";
	return false;
}

bool SyntaxError::is_valid_level_two_directive(const Token &token, bool is_cgi_location)
{
    const std::string file_location_tokens[] = {"root", "autoindex", "allow_methods", "index", "return", "alias"};
    const std::string cgi_tokens[] = {"cgi_path", "cgi_ext", "cgi_allow_methods"};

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
    // check if directive exist in the block
    std::string directive = token.get_directive();
    size_t i = 0;
    for (;i < token_count; i++) 
    {
        if (tokens[i] == directive)
		break;
    }
    if (i == token_count)
    {
	    std::cerr << "[ERROR] Invalid directive " << directive << (is_cgi_location ? " in cgi location\n" : " in regular location\n" );
	    return false;
    }
    return true;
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
	if (directive == "listen")
	{
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'listen' directive requires exactly one parameter.\n";
			return true;
		}
	        if (!check_if_port_is_valid(params[0]))
		{
			std::cerr << "[Error] 'server_name' directive has invalid URL: " << params[0] << "\n";
			return true;
		}	
	}
	else if (directive == "host")
	{
		if (params.size() != 1) 
		{
			std::cerr << "[Error] 'host' directive requires exactly one parameter.\n";
			return true;
		}
		if (!is_valid_ip(params[0])) 
		{
			std::cerr << "[Error] 'host' directive has invalid IP address: " << params[0] << "\n";
			return true;
		}	
	}
	else if (directive == "server_name")
	{
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'server_name' directive requires at least two parameters.\n";
			return true;
		}
		if (!is_valid_url(params[0]))
		{
			std::cerr << "[Error] 'server_name' directive has invalid URL: " << params[0] << "\n";
			return true;
		}
	}
	else if (directive == "error_page")
	{
		if (params.size() < 2)
		{
			std::cerr << "[Error] 'error_page' directive requires at least two parameters.\n";
			return true;
		}
		size_t i = 0;
		while (i < params.size() - 1)
		{
			if (!is_string_alnum(params[i]))
			{
				std::cerr << "[Error] 'error_page' status code must be alphanumeric: " << params[i] << "\n";
				return true;
			}
			int page;
			std::stringstream ss(params[i]);
			ss >> page;
			if (ss.fail() || page < 400 || page > 599)
			{
				std::cerr << "[Error] Invalid HTTP error code in 'error_page': " << params[i] << "\n";
				return true;
			}			
			i++;
		}
	}
	else if (directive == "client_max_body_size")
	{
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'client_max_body_size' directive requires exactly one parameter.\n";
			return true;
		}
		if (!is_string_alnum(params[0]))
		{
			std::cerr << "[Error] Invalid value for 'client_max_body_size': " << params[0] << "\n";
			return true;
		}
		std::stringstream ss(params[0]);
		int result;
		ss >> result;
		if (ss.fail())
		{
			std::cerr << "[Error] Failed to parse 'client_max_body_size' value: " << params[0] << "\n";
			return true;
		}
	}
	else if (directive == "root")
	{
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'root' directive requires exactly one parameter.\n";
			return true;
		}
	}
	else if (directive == "index")
	{
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'index' directive requires exactly one parameter.\n";
			return true;
		}
		size_t pos;
		if ((pos = params[0].find('/')) != std::string::npos)
		{
			std::cerr << "[Error] 'index' directive has invalid URL: " << params[0] << "\n";
			return true;
		}
	}
	return false;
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
	// check illegal characters in domain name
	if (url.find(":",i) != std::string::npos || url.find("/",i) != std::string::npos)
		return false;
	while (i < url.size())
	{
		pos = i;
		while (pos < url.size() && (std::isalpha(url[pos]) || url[pos] == '-'))
			pos++;
		std::string substr = (pos != url.size()) ? url.substr(i, pos - i) : url.substr(i);
		if (!is_valid_subdomain((substr)))
			return false;
		if (substr.size() != 0)
			word_counter++;
		if (url[pos] == '.') points_counter++;
		i = pos;
		i++;
	}
	return  (word_counter == points_counter + 1) || (word_counter !=0 && points_counter == 0);
}


bool SyntaxError::is_valid_directory_path(const std::string &path)
{
	if (path.empty() || path[0] != '/')
		return false;
	std::string valid_chars = "-_./";
	for(size_t i=0;i < path.size();i++)
	{
		if (!std::isalnum(path[i]) && valid_chars.find(path[i]) == std::string::npos)
			return false;

	}
	return true;
}

bool SyntaxError::validateLevelTwoDirective(const Token& token)
{
    std::string directive = token.get_directive();
    std::vector<std::string>params = token.get_params();
    if (directive == "autoindex")
    {
		if (params.size() != 1)
		{
			std::cerr << "[Error] 'autoindex' directive requires exactly one parameter: 'on' or 'off'.\n";
			return true;
		}
		if (params[0] != "on" && params[0] != "off")
		{
			std::cerr << "[Error] 'autoindex' directive must be 'on' or 'off', but got: " << params[0] << "\n";
			return true;
		}
    }
    else if (directive == "allow_methods")
    {
	    std::set<std::string> methods;
	    methods.insert("POST");
            methods.insert("GET");
            methods.insert("DELETE");
            methods.insert("HEAD");
            methods.insert("PUT");
            methods.insert("OPTIONS");
	    std::set<std::string> found_methods;
	    for (size_t i =0; i < params.size(); ++i)
	    {
		    if (methods.find(params[i]) == methods.end()) 			    
		    {
			    std::cerr << "[Error] Invalid http method in 'allow_methods':" << params[i] << "\n";
			    return true;
		    }
		    if (found_methods.find(params[i]) != found_methods.end())
		    {
			    std::cerr << "[Error] Duplicate method in 'allow_methods':" << params[i] << "\n";
			    return true;
		    }
		    found_methods.insert(params[i]);
	    }
    }

    else if (directive == "return")
    {
	    if (params.size() < 1 || params.size() > 2)
	    {
			std::cerr << "[Error] 'return' directive requires either one or two parameters.\n";
			return true;
	    }
	    if (!is_string_alnum(params[0]))
	    {
		    std::cerr << "[Error] Invalid parameter "<< params[0] << " in directive 'return', this parameter must be an integer\n";
		    return true;
	    }
	    std::stringstream ss(params[0]);
	    int httpstatus;
	    ss >> httpstatus;
	    if (ss.fail() || (httpstatus < 100 || 599 < httpstatus))
	    {
		   std::cerr << "[Error] 'return' directive status code must be between 100 and 599, but got: " << params[0] << "\n";
		   return true;
	    }
	    std::string redirect_to = params[1];
	    if (redirect_to.find("/") != 0 && redirect_to.find("http://") != 0 && redirect_to.find("https://") != 0)
	    {
		   std::cerr << "[Error] 'return' directive has invalid URL: " << params[1] << "\n";
		   return true;
	    }
    }
    else if (directive == "cgi_path")
    {
	    for (size_t i=0; i < token.get_params_length(); i++)
	    {
		    if (!this->is_valid_directory_path(token.get_params()[i]))
		    {
			  std::cerr << "[Error] Invalid directory path in 'cgi_path': " << token.get_params()[i] << "\n";
			  return true;
		    }
	    }
    }
    else if (directive == "cgi_ext")
    {
	    for (size_t i=0; i < token.get_params_length(); i++)
	    {
		    if (!this->is_valid_extention(token.get_params()[i]))
		    {
			  std::cerr << "[Error] Invalid file extension in 'cgi_ext': " << token.get_params()[i] << "\n";
			 return true;
		    }
	    }
    }
    return false;
}

bool SyntaxError::is_valid_extention(const std::string &extention)
{
	if (extention.empty() || extention[0] != '.')
		return false;
	std::string allowed_strs = "_.-";
	for(size_t i=1; i < extention.size();i++)
	{
		if (!std::isalnum(extention[i]) && allowed_strs.find(extention[i]) == std::string::npos)
			return false;
	}
	return true;

}

bool SyntaxError::is_valid_ip(const std::string &ip)
{
	if (ip.empty())
		return false;
	std::vector<std::string>expressions;
	std::string expression;
	std::stringstream ss(ip);
	while (std::getline(ss, expression, '.'))
	{
		std::stringstream conv(expression);
		if (expression.empty())
			return false;
		int result; conv >> result ;
		if (ss.fail() || result < 0 || 255 < result || expressions.size() > 4)
			return false;
		expressions.push_back(expression);
	}
	return expressions.size() == 4;
}


bool SyntaxError::is_duplicate(const std::vector<Token>& token)
{
	size_t i=0;

	for (i=0; i < token.size();++i)
	{
		std::string directive =token[i].get_directive(); 
		// allowed directive that can be duplicated in a server config
		if (is_stop_word(directive) || directive == "error_page" || directive == "location")
			continue;
		for (size_t j = 0; j < token.size();++j)
		{
			if (i != j && directive == token[j].get_directive() && token[j].get_level() == token[i].get_level())
			{
				std::cerr << "[ERROR] duplicate directive " << token[j].get_directive() << "\n";
				return true;
			}
		}
	}
	return false;
}


bool SyntaxError::find_duplicate_directives(const std::vector<Token>& token)
{
	size_t pos = 0;
	size_t end = token.size();
	std::vector<Token>directives;
	size_t i=0;
	for (i=0;i< token.size();++i)
	{
		size_t j= i + 1;
		for (;j<token.size();++j)
		{
			if (token[j].get_directive() == "server")
			{
				std::vector<Token> tokens(token.begin() + i, token.begin() + j - 1);
				if (this->is_duplicate(tokens))
				{
					std::cerr << "[ERROR] duplicate directive " << token[j].get_directive() << "\n";
					return true;
				}
				i = j;
				end = j -1;
			}
		}
	}
        if (end == token.size() && is_duplicate(token)) 
	{
		// std::cerr << "[Error] Duplicate directive found in configuration.\n";
		return true;
        }

    return false;}

bool find_missing_directives(const std::vector<std::pair<std::string,int > >& token)
{
	if (token.empty())
		return false;
	std::vector <std::pair<std::string,int > >directives;
        directives.push_back(std::make_pair(std::string("listen"), 1));	
        directives.push_back(std::make_pair(std::string("host"), 1));	
        directives.push_back(std::make_pair(std::string("root"), 1));	
        for (size_t i=0; i < 4;++i)
	{
		size_t j=0;
		for (; j < token.size();++j)
		{
			if (directives[i].first == token[j].first && directives[i].second == token[j].second)
				break;
		}
		if (j == token.size())
		{
			std::cerr << "missing direcitve:" << directives[i].first << "\n";
			return true;
		}
	}
	return false;
}


bool SyntaxError::checkSimenticError(std::vector<Token>&tokens, int &level) 
{
	size_t i = 0;
	size_t tokens_size = tokens.size();
	std::string directive;
	bool is_cgi_location = false;

	size_t cgi_paths = 0; 
	size_t cgi_extentions = 0;
	if (tokens.empty())
		return true;
	std::vector<std::pair<std::string,int > > mandatory_directives;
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
		if (directive == "location")
		{
			if (tokens[i].get_params().size() && tokens[i].get_params()[0] == "cgi-bin")
				is_cgi_location = true;
			else
				is_cgi_location = false;
		}
		switch (level)
		{
			case 0:
				if (find_missing_directives(mandatory_directives))
					return true;
				mandatory_directives.clear();
				cgi_paths = 0; 
				cgi_extentions = 0;
				if (this->validateLevelZeroDirective(tokens[i]))
					return true;
				break;
			case 1:
				if (!this->is_valid_level_one_directive(tokens[i]))
					return true;
				if (directive == "listen" || directive == "host" || directive =="root")
				{
					std::pair<std::string,int > p(directive, level);
					mandatory_directives.push_back(p);
				}
				break;
			case 2:
				if (!this->is_valid_level_two_directive(tokens[i], is_cgi_location))
					    return true;
				if (directive =="root")
				{
					std::pair<std::string,int > p(directive, level);
					mandatory_directives.push_back(p);
				}


				if (is_cgi_location)
				{
					if (directive == "cgi_ext")
					{
						cgi_extentions = i;
					}
					else if (directive == "cgi_path")
					{
						cgi_paths = i;
					}
					if (cgi_paths && cgi_extentions && tokens[cgi_paths].get_params().size() != tokens[cgi_extentions].get_params().size())
					{
						std::cerr << "[ERROR] Inmatched cgi paths and cgi extentions\n";
						return true;
					}
					
				}
				break;
			default: 
				std::cerr << "[ERROR] Invalid block\n";
				return true;
		}
		i++;
	}
	return this->find_duplicate_directives(tokens) ||  find_missing_directives(mandatory_directives);
}

SyntaxError::~SyntaxError()
{
}
