
#include "utils.hpp"
#include <cctype>
#include <iostream>

bool is_stop_word(std::string& token)
{
	return (token == "{" || token == "}" || token == ";");
}

void right_trim(std::string& token)
{
	if (token.empty())
		return ;
	size_t i = token.size() - 1;
	while (i!= 0 && std::isspace(token[i]))
	{
		i--;
	}
	token = token.substr(0, i+ 1);
}
