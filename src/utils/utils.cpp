
#include "utils.hpp"
#include <cctype>
#include <iostream>

bool is_stop_word(const std::string& token)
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

std::vector<std::string>split(std::string text)
{
	std::vector<std::string> result;
	size_t	start = 0; 
	size_t	end = 0; 
	while (start < text.size())
	{
		while (start < text.size() && std::isspace(text[start]))
			start++;
		end = start;
		while (end < text.size() && !std::isspace(text[end]))
			end++;
		result.push_back(text.substr(start, end - start));
		start = end;
	}
	return result;
}
