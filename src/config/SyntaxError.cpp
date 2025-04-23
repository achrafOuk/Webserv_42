#include "SyntaxError.hpp"
#include "../utils/utils.hpp"
#include <iostream>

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

SyntaxError::~SyntaxError()
{
}
