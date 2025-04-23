#include "SyntaxError.hpp"
#include "../utils/utils.hpp"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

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
	std::string level_one_directives[] = {"listen", "host", "server_name", "error_page","client_max_body_size", "root", "index"};
	int i;
	for(; i < 7; i++)
	{
		if (token.get_directive() == level_one_directives[i])
			break;
	}

	return i == 8;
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

bool SyntaxError::checkSimenticError(const std::vector<Token>&tokens,size_t index, size_t level)
{
	size_t i = index;
	bool is_simentic_error = false;
	std::string directive; 
	int param_length;

	if (i < tokens.size())
		std::cout << "index:" << index << "|" << tokens[i].get_directive() << "|level:" << level << "\n";
	while (i < tokens.size()) 
	{
		directive = tokens[i].get_directive();
		param_length = tokens[i].get_params_length();
		if (level == 0)
		{
			if (directive != "server" || param_length)
				return true;
			return checkSimenticError(tokens, i + 1, level + 1);
		}
		if (directive == "{" && i && tokens[i-1].get_directive() !="server")
		{
			level = level + 1;
			return checkSimenticError(tokens, i + 1, level);
		}
		if (directive == "}")
		{
			level = level - 1;
			return checkSimenticError(tokens, i + 1, level);
		}
		i++;
	}
	return is_simentic_error;
}

SyntaxError::~SyntaxError()
{
}
