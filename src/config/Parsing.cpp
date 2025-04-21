#include "Parsing.hpp"
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include "CommentRemover.hpp"
#include "Tokenizer.hpp"


Parsing::Parsing(std::string const &file_path)
{
    std::string line;
    std::ifstream config_file(file_path.c_str());
    if (!config_file)
    {
        std::cerr <<"cannot open file:\n";
        exit(1);
    }
    Tokenizer tokenizer;
    while (std::getline(config_file, line))
    {
        CommentRemover::remove_comment(line);
        tokenizer.parse_line(line);
    }
}


Parsing::~Parsing()
{

}