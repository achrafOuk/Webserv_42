#include "src/Server.hpp"
#include "src/ServerHost.hpp"
#include "src/config/Parsing.hpp"
#include "src/config/ServerHostFactory.hpp"
#include "src/utils/utils.hpp"


int main(int argc, char **argv)
{
   (void)argc;
   (void)argv;


    std::cout << "url main:"<< is_valid_url("http://location") << "\n";
    // load config file and parse it
    Parsing parse;
    // "../Webserv_42/config/default.config"
    bool has_error = parse.parse_config_file("./config/default.config");
    if (has_error)
    {
	    return 1;
    }
    ServerHostFactory servers_hosts;
    std::vector<ServerHost> servershosts =  servers_hosts.servers_hosts(parse.get_tokens());
    if (servershosts.empty())
    {
	    return 1;
    }
    // run server and wait for respone
    Server server;
    server.set_servers_hosts(servershosts);


    server.run_server();

}
