#include "SyntaxError.hpp"
#include "../utils/utils.hpp"
#include <iostream>

SyntaxError::SyntaxError()
{
}

bool SyntaxError::checkSyntax(std::vector<std::string>&tokens)
{
	size_t brace_count = 0;
	if (tokens.empty())
		return true;
	
	for (size_t i = 0; i < tokens.size();i++ )
	{
		if (tokens[i] == "}")
			brace_count++;
		else if (tokens[i] == "{")
			brace_count--;
		if (i && ((tokens[i] == ";" && tokens[i -1] == "{") || (tokens[i-1] == ";" && tokens[i] == "{"))  )
		{
			return true;
		}
		else if (i && ((tokens[i] == "{" && tokens[i -1] == "}") || (tokens[i-1] == "}" && tokens[i] == "{"))  )
		{
			return true;
		}
		else if (i && ((tokens[i] == "{" && tokens[i -1] == "{") || (tokens[i-1] == "{" && tokens[i] == "{"))  )
		{
			return true;
		}
	}
	return brace_count != 0;
}

SyntaxError::~SyntaxError()
{
}
