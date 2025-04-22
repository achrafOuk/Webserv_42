#pragma once
#include <vector>
#include <string>

class Tokenizer
{
    std::vector<std::pair<std::string, size_t>>tokens;
    public:
        Tokenizer();
	std::vector<std::pair<std::string, size_t>> get_tokens(void);
	void extract_tokens(std::string& line, size_t line_count);
        ~Tokenizer();
};
