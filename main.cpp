#include "src/Server.hpp"
#include "src/ServerHost.hpp"
#include "src/config/Parsing.hpp"
#include "src/config/ServerHostFactory.hpp"
#include "src/utils/utils.hpp"
#include <signal.h>


int main(int argc, char **argv)
{
   (void)argc;
   (void)argv;

    // signal(SIGPIPE, SIG_IGN);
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

    // char hostname[] = "127.0.0.1";
    // std::string port = "8080";
    // ServerHost host(hostname, port.c_str());
    // ServerHost host1(hostname, "8081");
    // server.add_new_host(host);
    // server.add_new_host(host1);
    server.run_server();
}
