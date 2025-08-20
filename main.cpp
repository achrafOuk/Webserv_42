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

    try
    {
        signal(SIGPIPE, SIG_IGN);
        // load config file and parse it
        Parsing parse;
        // "../Webserv_42/config/default.config"
        bool has_error = parse.parse_config_file("./config/default.config");
        if (has_error)
            return 1;
        ServerHostFactory servers_hosts;
        std::vector<ServerHost> servershosts =  servers_hosts.servers_hosts(parse.get_tokens());
        if (servershosts.empty())
            return 1;

        Server server;
        server.set_servers_hosts(servershosts);
        server.run_server();
    }
    catch(std::exception &e)
    {
        std::cerr << e.what() << "\n";
    }
}
