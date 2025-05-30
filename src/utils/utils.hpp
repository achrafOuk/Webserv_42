#pragma once
#include <string>
#include <vector>
#include <sys/stat.h>

bool is_stop_word(const std::string& token);
void right_trim(std::string& token);
std::vector<std::string>split(std::string text);
bool has_illegal_chars(const std::string &url);
bool is_valid_subdomain(const std::string &url);
bool is_valid_protocol(const std::string &url);
bool extract_and_validate_protocol(const std::string &url, size_t &i);
bool is_string_alnum(const std::string &param);
int	string_to_int(const std::string &param);
std::string int_to_string(int value);

int check_path_type(const char* path);
bool is_redirect_code(int);
