
#include "utils.hpp"
#include <cctype>
#include <iostream>
#include <sstream>

bool is_stop_word(const std::string& token)
{
	return (token == "{" || token == "}" || token == ";");
}

void right_trim(std::string& token)
{
	if (token.empty())
		return ;
	size_t i = token.size() - 1;
	while (i!= 0 && std::isspace(token[i]))
	{
		i--;
	}
	token = token.substr(0, i+ 1);
}

std::vector<std::string>split(std::string text)
{
	std::vector<std::string> result;
	size_t	start = 0; 
	size_t	end = 0; 
	while (start < text.size())
	{
		while (start < text.size() && std::isspace(text[start]))
			start++;
		end = start;
		while (end < text.size() && !std::isspace(text[end]))
			end++;
		result.push_back(text.substr(start, end - start));
		start = end;
	}
	return result;
}

bool has_illegal_chars(const std::string &url)
{
    char illegal_domain_chars[] = {
    ' ', '!', '"', '#', '$', '%', '&', '\'', '(', ')',
    '*', ',', ';', '<', '=', '>', '?',
    '[', '\\', ']', '^', '`', '{', '|', '}', '~',0
     };
    size_t i = 0;
    size_t j = 0;

    while (url[i])
    {
	    j = 0;
	    while (illegal_domain_chars[j])
	    {
		    if (url[i] == illegal_domain_chars[j] )
		    {
			    return true;
		    }
		    j++;
	    }
	    i++;
    }
    return false;
}

bool is_valid_subdomain(const std::string &url)
{
	size_t url_size = url.size();
	return url_size && url_size <= 63 && url[0] != '-' && url[url_size - 1] != '-';
}

bool is_valid_protocol(const std::string &url)
{
	return url == "http" || url == "https";
}

bool extract_and_validate_protocol(const std::string &url, size_t &i)
{
	size_t pos = 0;
	// extract url protocol
	if ((pos = url.find("://")) != std::string::npos)
	{
		if (!is_valid_protocol(url.substr(0, pos)))
			return false;
		i = pos + 3;
	}
	return true;
}

bool is_string_alnum(const std::string &param)
{
	for (size_t i = 0; i < param.size();i++)
	{
		if (!std::isdigit(param[i]))
			return false;
	}
	return true;
}

int	string_to_int(const std::string &param)
{
	int result;
	std::stringstream ss(param);

	ss >> result;
	return result;
}

std::string int_to_string(int value)
{
    std::stringstream ss;
    ss << value;
    return ss.str();
}

int check_path_type(const char* path)
{
	struct stat path_stat;
	if(stat(path, &path_stat) != 0){
		return -1;
	}
	
	if(S_ISDIR(path_stat.st_mode))
		return 0; // define is_directory as 0
	if(S_ISREG(path_stat.st_mode))
		return 1;  // is file --> 1

	return -1;
}

bool is_redirect_code(int code)
{
	return code == 301 || code == 302 || code == 307 || code == 308;
}