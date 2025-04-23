#include "Tokenizer.hpp"
#include <ios>
#include <iostream>
#include "../utils/utils.hpp"
#include "Token.hpp"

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
        while (line[end] && !std::isspace(line[end]) && line[end]!='}' && line[end]!='{' && line[end]!=';')
            end++;
        token = line.substr(start, end - start);
	right_trim(token);
	if (!token.empty())
		this->tokens.push_back(token);
	start = end;
    }
}

void Tokenizer::join_tokens(void)
{
	std::vector<Token>tokens;

	int i = 0;
	while (i < this->tokens.size())
	{
		Token token;
		while (i < this->tokens.size() && !is_stop_word(this->tokens[i]))
		{
			if (token.get_directive_length() == 0)
			{
				token.set_directive(this->tokens[i]);
			}
			else
			{
				token.add_param(this->tokens[i]);
			}
			i++;
		}
		if (token.get_directive_length())
			tokens.push_back(token);

		if (is_stop_word(this->tokens[i]))
		{
			token.set_directive(this->tokens[i]);
			token.clear_params();
			tokens.push_back(token);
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
