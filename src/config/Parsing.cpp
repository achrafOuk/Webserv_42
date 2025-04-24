#include "Parsing.hpp"
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include "CommentRemover.hpp"
#include "SyntaxError.hpp"
#include "Tokenizer.hpp"


Parsing::Parsing(std::string const &file_path)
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
    std::vector<Token> tokens = tokenizer.join_tokens();

    if ( syntaxerror.checkSyntax(tokens))
    {
	    std::cout << "syntax error in the file" << "\n";
    }
    size_t index = 0, level = 0;
    int llevel=0;
    std::cout <<  syntaxerror.checkSimenticError(tokens, llevel) << "\n";
    /* if ( syntaxerror.checkSimenticError(tokens,0, 0)) */
    /* { */
	    /* std::cout << "simentic error\n" << "\n"; */
    /* } */


    /* // send a proper message in this case */
    /* if (syntaxerror.checkSyntax(join_tokens)) */
    /* { */
	    /* std::cout << "syntax error in the file" << "\n"; */
    /* } */
}


Parsing::~Parsing()
{

}
