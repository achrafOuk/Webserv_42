#include "Node.hpp" 

Node::Node()
{
}

Node::Node(std::string &token)
{
	this->token = token;
}

void Node::insert_params(std::vector<std::string> &params)
{
	for(int i=0; i < params.size();i++)
	{
		this->params.push_back(params[i]);
	}
}

Node::~Node()
{
}
