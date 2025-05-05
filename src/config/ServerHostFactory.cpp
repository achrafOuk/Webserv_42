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
		// std::cout << i << "\n";
		directive = tokens[i].get_directive(); 
		if (is_stop_word(directive)) 
		{
			level += (directive == "{") + (-1 * (directive == "}"));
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
					std::cout << "error\n";
					serverhost->set_has_error_in_config(true);
					i++;
					continue;
				}
				if (directive == "host")
				{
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
				else if (directive == "client_max_body_size")
				{
					int size = string_to_int(params[0]);
					serverhost->set_client_max_body_size(size);
				}
				else if (directive == "index")
					serverhost->set_index_file(params[0]);
				else if (directive == "root")
					serverhost->set_root_folder(params[0]);
				break;
			case 2:
				if ( serverhost->get_has_error_in_config() ||checker.validateLevelTwoDirective(tokens[i]))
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
