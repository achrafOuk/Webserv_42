#include "Tokenizer.hpp"
#include <iostream>
#include <cstdio>

Tokenizer::Tokenizer()
{
    this->tokens.push_back("http");
    this->tokens.push_back("host");
    this->tokens.push_back("server");
    this->tokens.push_back("location");
    this->tokens.push_back("root");
    this->tokens.push_back("}");
    this->tokens.push_back("{");
    this->tokens.push_back(";");
    // stop characters list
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
    
    while (start < line.size())
    {
        for (int i = 0; i < this->tokens.size();i++)
        {
            pos = line.find(tokens[i], start);
            if (pos != std::string::npos)
            {
                end = this->tokens[i].length() + pos -1;
                // extract the token
                std::string token = line.substr(pos, end - pos + 1);
                start = pos + this->tokens[i].length();
                std::string params;
                // extract the paramters
                if (!this->is_token_stop_word(token))
                {
                    for(int i = 0; i < this->stop_words.size();i++)
                    {
                        stop_words_pos = line.find(this->stop_words[i], start);
                        if (stop_words_pos != std::string::npos)
                        {
                            params = line.substr(start, stop_words_pos - start);
                            std::cout << "token:"<< token << ",params 0:" << params << "\n";
                            start = stop_words_pos;
                            config = "";
                            break;
                        }
                    }
                    if (stop_words_pos == std::string::npos)
                    {
                        config = token;
                    }
                }
                else
                    std::cout << "token:"<< token << ",params 0:" << params << "\n";
            }
        }
        if (pos == std::string::npos)
            start++;
    }
}

Tokenizer::~Tokenizer()
{
    // Destructor implementation
}
