#pragma once
#include <vector>
#include <string>

class Tokenizer
{
    std::vector<std::string>tokens;
    std::vector<std::string>stop_words;
    public:
        Tokenizer();
        void parse_line(std::string& line);
        ~Tokenizer();
};