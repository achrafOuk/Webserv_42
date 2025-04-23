#ifndef SYNTAX_ERROR_HPP
#define SYNTAX_ERROR_HPP

#include "Token.hpp"
#include <string>
#include <vector>

class SyntaxError 
{
	public:
	    SyntaxError();
	    ~SyntaxError();

	    // This function is called during parsing to check and possibly  syntax errors.
	    bool checkSyntax(const std::vector<Token>&tokens);
	    bool checkSimenticError(const std::vector<Token>&tokens,size_t index, size_t level);
};

#endif 
