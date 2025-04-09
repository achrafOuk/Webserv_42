#include "src/Server.hpp"
#include "src/ServerHost.hpp"

int main()
{
    Server server;

    char hostname[] = "127.0.0.1";
    std::string port = "8080";
    ServerHost host(hostname, port.c_str());
    ServerHost host1(hostname, "8081");
    server.add_new_host(host);
    server.add_new_host(host1);
    server.run_server();
}
