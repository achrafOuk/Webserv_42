#include "Token.hpp"
#include <string>
#include <iostream>
#include <vector>

class Parsing
{
    private:
        std::vector<Token>tokens;
    public:
        Parsing(std::string const &file_path);
        ~Parsing();
	std::vector<Token>&get_vector();
};
