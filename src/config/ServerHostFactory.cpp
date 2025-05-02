#include "ServerHostFactory.hpp"
#include "../utils/utils.hpp"

std::vector<ServerHost> ServerHostFactory::servers_hosts(std::vector<Token>tokens)
{
	std::cout << "here\n";
	size_t i = 0;
	size_t tokens_size = tokens.size();
	std::string directive;
	bool is_cgi_location = false;
	std::vector<ServerHost>servers;
	std::cout << tokens.size() << "\n";
	if (tokens.size())
		return servers;
	int level = 0;

	ServerHost serverhost;
	while (i < tokens_size)
	{
		directive = tokens[i].get_directive(); 
		// update the level of each token
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
			i++;
			continue;
	 	}
		tokens[i].set_level(level);
		std::cout << "level:" << level << "\n"; 
		directive = tokens[i].get_directive(); 
		if (directive == "location")
		{
			if (tokens[i].get_params().size() && tokens[i].get_params()[0] == "cgi-bin")
				is_cgi_location = true;
			else
				is_cgi_location = false;
		}
		ServerHost serverhostclear;
		switch (level)
		{
			case 0:
				servers.push_back(ServerHost());
				break;
			case 1:
				std::cout << servers.back().get_hostname() << "\n";
				break;
			case 2:
				break;
		}
		i++;
	}
	return servers;
}
