#pragma once
#include <vector>
#include <string>

class Tokenizer
{
    std::vector<std::string>tokens;
    public:
        Tokenizer();
	std::vector<std::string> get_tokens(void);
	void extract_tokens(std::string& line, size_t line_count);
	void join_tokens(void);
        ~Tokenizer();
};
