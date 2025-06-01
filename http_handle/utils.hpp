#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <iostream>
#include <cctype>

char decode_hex(std::string c);

int count_path_portions(std::string source);
std::string path_portion(std::string source, int nb_dir);
std::string sub_path(std::string source, std::string to_erase);

#endif