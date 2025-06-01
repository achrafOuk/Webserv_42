#include <cctype>
#include <iostream>
#include <sys/stat.h>
#include <vector>
#include <sstream>
#include <cmath> 
#include <sstream>

std::vector<std::string> split(std::string text, char a)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t end = 0;
	while (start < text.size())
	{
		while (start < text.size() && text[start] == a)
			start++;
		end = start;
		while (end < text.size() && text[end] != a)
			end++;
		if (text.substr(start, end - start).size())
			result.push_back(text.substr(start, end - start));
		start = end;
	}
	return result;
}


bool is_controll_characters(char c)
{
	return (0 <= c && c <= 31 || c == 127);
}

bool is_not_valid_path(const std::string &path)
{
	// bool result = false;
	for(size_t i=0;i < path.size();++i)
	{
		char c = path[i];
		if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/' || c== '%'))
			return true;
	}
	return false;
}

char encode_url_string(const std::string &hex)
{
   int value = 0;
    std::istringstream(hex) >> std::hex >> value;
    return static_cast<char>(value);
}

std::string decode_value(const std::string &path)
{
	size_t url_place = 0;
	std::string result = path;
	while ((url_place = result.find("%", url_place)) != std::string::npos)
	{
		std::string uri_expression = result.substr(url_place + 1, 2);
		if (uri_expression.size() < 2)
			return "";
		char replaced_char = encode_url_string(uri_expression);
		if (!std::isprint(replaced_char) || is_controll_characters(replaced_char))
			return "";
		result.replace(url_place, 3, 1, replaced_char);
		url_place ++;
	}
	return result;
}


// /page?key=value&key1=value => ['page', 'key=value','key1=value1']
bool is_valid_page(const std::string &path)
{
	bool result = true;
	size_t query_string = 0;
	size_t hashtag_string = 0;
	size_t question_pos = std::string::npos;
	size_t hashtag_pos = std::string::npos;
	size_t and_pos = std::string::npos;
	size_t equal_pos = std::string::npos;	
	size_t i=0;
	for (; i < path.size();++i)
	{
		char c=path[i];
		if (i && (path[i] == '?' || path[i] == '&') && path[i] == path[i-1])
			return false;
		if (i && (path[i] == '=' || path[i]=='\0') && (path[i - 1] == '?' || path[i-1] == '&' ))
			return false;
		if (i && path[i] == '&' && path[i - 1] == '?' )
			return false;
		if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/' || c== '%' || c=='?' || c=='=' || c== '&' || c=='#')) 
			return false;
		if (path[i] == '?')
		{
			question_pos = i;
			query_string++;
			if (query_string > 1)
				return false;
		}
		else if (path[i] == '#')
		{
			hashtag_pos = i;
			hashtag_string++;
			if (hashtag_string > 1 || hashtag_pos < question_pos)
				return false;
		}
		else if (path[i] == '&')
		{
			and_pos = i;
			if (and_pos < question_pos)
				return false;
		}
		else if (path[i] == '=')
		{
			equal_pos = i;
			if (equal_pos < question_pos)
				return false;
		}
	}
	if (i && (path[i] == '=' || path[i]=='\0') && (path[i - 1] == '?' || path[i-1] == '&' ))
			return false;
	return true;
}


bool is_valid_location(const std::string &path)
{
	if (path.empty())
		return false;
	if (path.find("//") != std::string::npos || path.find("..") != std::string::npos)
		return false;
	std::vector<std::string> s= split(path, '/');
	for(size_t i=0;i < s.size();++i)
	{
		if (s[i].empty())
			return false;
		if ((i != s.size() - 1) && is_not_valid_path(s[i]))
			return false;
		else if ((i == s.size() - 1) && !is_valid_page(s[i]))
			return false;
		std::string result = decode_value(path);
		if (result.empty())
			return false;
	}
	return true;
}
