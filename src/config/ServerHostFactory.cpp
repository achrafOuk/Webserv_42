#include "ServerHostFactory.hpp"
#include "../utils/utils.hpp"
#include "SyntaxError.hpp"

std::vector<ServerHost> ServerHostFactory::servers_hosts(std::vector<Token>tokens)
{
	std::vector<ServerHost>servers;

	if (tokens.empty())
		return servers;

	size_t i = 0;
	std::string directive;
	std::vector<std::string>params;
	bool is_cgi_location = false;
	SyntaxError checker;

	int level = 0;

	ServerHost serverhost;
	size_t tokens_size = tokens.size();
	while (i < tokens_size)
	{
		directive = tokens[i].get_directive(); 
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
			i++;
			continue;
	 	}
		if (i!= 0 && servers.size() && servers.back().get_has_error_in_config())
		{
			i++;
			continue;
		}
		tokens[i].set_level(level);
		directive = tokens[i].get_directive(); 
		if (directive == "location")
		{
			if (tokens[i].get_params().size() && tokens[i].get_params()[0] == "cgi-bin")
				is_cgi_location = true;
			else
				is_cgi_location = false;
		}
		ServerHost *serverhost;
		params = tokens[i].get_params();
		switch (level)
		{
			case 0:
				servers.push_back(ServerHost());
				serverhost = &servers.back();
				std::cout << "push new server\n";
				break;
			case 1:
				if (serverhost->get_has_error_in_config() || checker.validateLevelOneDirective(tokens[i]))
				{
					serverhost->set_has_error_in_config(true);
					i++;
					continue;
				}
				if (directive == "host")
				{
					// std::cout << params[0] << "\n";
					serverhost->set_hostname(params[0]);
				}
				else if (directive == "listen")
					serverhost->set_port(params[0]);
				else if (directive == "server_name")
					serverhost->set_server_name(params[0]);
				else if (directive == "error_page")
				{
					// collect error pages
					std::string page = params[params.size() - 1];
					for (int i =0; i < params.size() - 1;++i)
					{
						int code = string_to_int(params[i]);
						serverhost->set_error_page(code, page);
					}
				}
				std::cout << serverhost->get_hostname() << ":port:" << serverhost->get_port() << "\n";
				break;
			case 2:
				if (checker.validateLevelTwoDirective(tokens[i]))
				{
					serverhost->set_has_error_in_config(true);
					i++;
					continue;
				}
				break;
		}
		i++;
	}
	return servers;
}
