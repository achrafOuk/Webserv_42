#pragma once
#include <string>
#include <vector>

class Node
{
	std::string token;
	std::vector<std::string> params;
	public:
		Node();
		Node(std::string &token);
		void insert_params(std::vector<std::string>& params);
		~Node();
};
