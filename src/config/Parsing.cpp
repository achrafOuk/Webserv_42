#include "Parsing.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include "CommentRemover.hpp"
#include "SyntaxError.hpp"
#include "Tokenizer.hpp"

bool Parsing::parse_config_file(std::string const &file_path)
{
    std::string line;
    size_t line_count = 0;
    size_t extention_pos = file_path.rfind(".");

    if (extention_pos == std::string::npos)
    {
        std::cerr <<"[ERROR] invalid file extention, provide a .config file\n";
        return true;
    }
    std::string  file_extention = file_path.substr(file_path.rfind("."));
    if (file_extention != ".config")
    {
        std::cerr <<"[ERROR] invalid file extention, provide a .config file\n";
        return true;
    }
    std::ifstream config_file(file_path.c_str());
    if (!config_file)
    {
        std::cerr <<"[ERROR] cannot open file " << file_path << "\n";
        return true;
    }
    Tokenizer tokenizer;
    SyntaxError syntaxerror;

    while (std::getline(config_file, line))
    {
        CommentRemover::remove_comment(line);
	    tokenizer.extract_tokens(line, line_count++);
    }
    this->tokens = tokenizer.join_tokens();
    if (this->tokens.empty())
    {
	    std::cerr << "[ERROR] don't leave config file empty\n";
	    return true;
    }
    if (syntaxerror.checkSyntax(tokens))
	    return true;
    int level=0;
    if (syntaxerror.checkSimenticError(tokens, level))
    {
	    return true;
    }
    return false;
}

std::vector<Token>& Parsing::get_tokens()
{
	return this->tokens;
}
