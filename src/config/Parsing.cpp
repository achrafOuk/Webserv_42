#include "Parsing.hpp"
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include "CommentRemover.hpp"
#include "ServerHostFactory.hpp"
#include "SyntaxError.hpp"
#include "Tokenizer.hpp"


// Parsing::Parsing(std::string const &file_path)
// {
//     std::string line;
//     size_t line_count = 0;

//     std::ifstream config_file(file_path.c_str());
//     if (!config_file)
//     {
//         std::cerr <<"cannot open file:\n";
//         exit(1);
//     }
//     Tokenizer tokenizer;
//     SyntaxError syntaxerror;

//     while (std::getline(config_file, line))
//     {
//         CommentRemover::remove_comment(line);
// 	tokenizer.extract_tokens(line, line_count++);
//     }
//     this->tokens = tokenizer.join_tokens();
//     if ( syntaxerror.checkSyntax(tokens))
//     {
// 	    std::cerr << "syntax error in the file" << "\n";
// 	    return ;
//     }
//     int level=0;
//     if (syntaxerror.checkSimenticError(tokens, level))
//     {
// 	    std::cerr << "simentic error\n";
// 	    return ;
//     }
// }

bool Parsing::parse_config_file(std::string const &file_path)
{
    std::string line;
    size_t line_count = 0;

    std::ifstream config_file(file_path.c_str());
    if (!config_file)
    {
        std::cerr <<"cannot open file:\n";
        exit(1);
    }
    Tokenizer tokenizer;
    SyntaxError syntaxerror;

    while (std::getline(config_file, line))
    {
        CommentRemover::remove_comment(line);
	tokenizer.extract_tokens(line, line_count++);
    }
    this->tokens = tokenizer.join_tokens();
    if ( syntaxerror.checkSyntax(tokens))
    {
	    std::cerr << "syntax error in the file" << "\n";
	    return true;
    }
    int level=0;
    if (syntaxerror.checkSimenticError(tokens, level))
    {
	    std::cerr << "simentic error\n";
	    return true;
    }
    return false;
}

std::vector<Token>& Parsing::get_tokens()
{
	return this->tokens;
}

// Parsing::~Parsing()
// {
// }
