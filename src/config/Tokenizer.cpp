#include "Tokenizer.hpp"
#include <iostream>
#include <cstdio>

Tokenizer::Tokenizer()
{
    this->stop_words.push_back("}");
    this->stop_words.push_back("{");
    this->stop_words.push_back(";");

}

bool Tokenizer::is_token_stop_word(std::string& token)
{

    for (int i = 0; i < this->stop_words.size();i++)
    {
        if (this->stop_words[i] == token)
            return true;
    }
    return false;
}

void Tokenizer::parse_line(std::string& line)
{
    size_t start = 0;
    size_t end = 0;
    size_t pos = 0;
    // remove comments before retriving the tokens
    size_t stop_words_pos = 0;
    static std::string config;
    if (config.size())
    {
        line = config + line;
    }
    std::string token;
    std::string params;
    while (start < line.size())
    {
        // extract token
        while (line[start] && std::isspace(line[start]))
            start++;
        end = start + 1;
        while (line[end] && line[end]!='}' && line[end]!='{' && line[end]!=';')
            end++;
        token = line.substr(start, end - start);
	std::cout << token << "\n";
        // if (!this->is_token_stop_word(token))
        // {
        //     // extract params
        //     for(int i = 0; i < this->stop_words.size();i++)
        //     {
        //         stop_words_pos = line.find(this->stop_words[i], start);
        //         if (stop_words_pos != std::string::npos)
        //         {
        //             params = line.substr(end, stop_words_pos - end );
        //             std::cout << "token:"<< token << ",params 0:" << params << "\n";
        //             start = stop_words_pos;
        //             config = "";
        //             break;
        //         }
        //     }
        //     if (stop_words_pos == std::string::npos)
        //         config = token;
        // }
        // else
        //     std::cout << "token:"<< token << ",params 1:" << params << "\n";
        start+=end;
    }
}

Tokenizer::~Tokenizer()
{
    // Destructor implementation
}
