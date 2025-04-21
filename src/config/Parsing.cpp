#include "Parsing.hpp"
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>


Parsing::Parsing(std::string const &file_path)
{
    std::string tokens[] = {"http","server","location","root","listen","}","{",";"};
    std::string line;
    std::ifstream config_file(file_path.c_str());
    if (!config_file)
    {
        std::cerr <<"cannot open file:\n";
        exit(1);
    }
    while (std::getline(config_file, line))
    {
        size_t start = 0;
        size_t end = 0;
        size_t pos = 0;
        while (start < line.size())
        {
            for (int i = 0; i < 8;i++)
            {
                pos = line.find(tokens[i], start);
                if (pos != std::string::npos)
                {
                    end = tokens[i].length() + pos -1;
                    std::cout << "token:"<< line.substr(pos, end - pos + 1) <<"|\n";
                    start = pos + tokens[i].length();
                    break;
                }
            }
            if (pos == std::string::npos)
                start++;
        }
    }
}


Parsing::~Parsing()
{

}