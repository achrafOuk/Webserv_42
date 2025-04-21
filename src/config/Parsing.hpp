#include <string>
#include <iostream>
#include <vector>


class Parsing
{
    private:
        std::vector<std::string>tokens;
    public:
        Parsing(std::string const &file_path);
        ~Parsing();
};