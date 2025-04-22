#include "Tokenizer.hpp"
#include <iostream>
#include <cstdio>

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
	std::pair<std::string, size_t> p(token, line_count);
	this->tokens.push_back(p);
	start = end;
    }
}

std::vector<std::pair<std::string, size_t>> Tokenizer::get_tokens(void)
{
	return (this->tokens);
}

Tokenizer::~Tokenizer()
{
    // Destructor implementation
}
