#include "Tokenizer.hpp"
#include <ios>
#include <iostream>
#include "../utils/utils.hpp"

Tokenizer::Tokenizer()
{
}

void Tokenizer::extract_tokens(std::string& line, size_t line_count)
{
    size_t start = 0;
    size_t end = 0;
    // remove comments before retriving the tokens
    size_t stop_words_pos = 0;
    std::string token;
    while (start < line.size())
    {
        // extract tokens
        while (line[start] && std::isspace(line[start]))
            start++;
        end = start + 1;
        while (line[end] && line[end]!='}' && line[end]!='{' && line[end]!=';')
            end++;
        token = line.substr(start, end - start);
	/* std::cout << token << "\n"; */
	this->tokens.push_back(token);
	start = end;
    }
}

void Tokenizer::join_tokens(void)
{
	std::vector<std::string>join_tokens;
	std::string token;
	std::string word;

	int i = 0;

	std::string op = ";";
	// trim all the elements on the right
	while (i < this->tokens.size())
	{
		right_trim(this->tokens[i]);
		i++;
	}
	
	i = 0;
	while (i < this->tokens.size())
	{
		token = "";
		std::cout <<"trim token:" << this->tokens[i] << "\n";
		while (i < this->tokens.size() && !is_stop_word(this->tokens[i]))
		{
			if (token == "")
				token = this->tokens[i];
			else
				token += " "+ this->tokens[i];
			i++;
		}
		if (token != "")
			join_tokens.push_back(token);
		if (is_stop_word(this->tokens[i]))
		{
			join_tokens.push_back(this->tokens[i]);
		}
		i++;
	}
}

std::vector<std::string> Tokenizer::get_tokens(void)
{
	return (this->tokens);
}

Tokenizer::~Tokenizer()
{
    // Destructor implementation
}
