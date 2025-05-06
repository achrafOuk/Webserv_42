#include "src/Server.hpp"
#include "src/ServerHost.hpp"
#include "src/config/Parsing.hpp"
#include "src/config/ServerHostFactory.hpp"
#include "src/utils/utils.hpp"


int main(int argc, char **argv)
{
	(void)argc;
	(void)argv;

    // load config file and parse it
    Parsing parse;
	// "../Webserv_42/config/default.config"
    bool has_error = parse.parse_config_file("../Webserv_42/config/default.config");
    if (has_error)
    {
	    return 1;
	    // exit(1);
    }
    ServerHostFactory servers_hosts;
    servers_hosts.servers_hosts(parse.get_tokens());

    // run server and wait for respone
    // Server server;

    // char hostname[] = "127.0.0.1";
    // std::string port = "8080";
    // ServerHost host(hostname, port.c_str());
    // ServerHost host1(hostname, "8081");
    // server.add_new_host(host);
    // server.add_new_host(host1);
    // server.run_server();
}
