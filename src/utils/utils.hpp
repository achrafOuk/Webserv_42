#pragma once
#include <string>
#include <vector>

bool is_stop_word(const std::string& token);

void right_trim(std::string& token);

std::vector<std::string>split(std::string text);
