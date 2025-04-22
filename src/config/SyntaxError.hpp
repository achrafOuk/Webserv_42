#ifndef SYNTAX_ERROR_HPP
#define SYNTAX_ERROR_HPP

#include <string>
#include <vector>

class SyntaxError 
{
	public:
	    SyntaxError();
	    ~SyntaxError();

	    // This function is called during parsing to check and possibly  syntax errors.
	    bool checkSyntax(std::vector<std::string>&tokens);
};

#endif 
