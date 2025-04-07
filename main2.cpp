#include "src/Server.hpp"
#include "src/ServerHost.hpp"

int main()
{
    char hostname[] = "127.0.0.1";
    std::string port = "8080";
    ServerHost host(hostname, port.c_str());
    Server server;
    server.add_new_host(host);
    server.run_server();
}
