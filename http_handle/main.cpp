#include <iostream>
#include <string>
#include <algorithm>
#include "Request_parse.hpp"

std::string get_req(void)
{
    std::string method = "GET";
    std::string path = "exampel.html";
    std::string protocol = "HTTP";
    std::string http_v = "1.1";
    std::string first_line = method + " /" + path + " " + protocol + "/" + http_v + "\r\n";

    std::string host = "Host: localhos:8080\r\n";
    std::string content_lenght = "content_lenght: 123\r\n";
    std::string transfer_encoding = "transfer_encoding: 1337\r\n"; // that for the chuncked uploads
    std::string ignor_it = "User-Agent: Mozilla/5.0 ...\r\n Accept: text/html,application/xhtml+xml\r\n...\r\n";
    std::string headers = host + content_lenght + transfer_encoding + ignor_it;

    std::string req = first_line + headers;
    return req;
}

int main()
{
    std::string request = get_req();
    // std::cout << request;.
    Request_parse test;
}