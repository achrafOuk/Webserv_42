#include "Request_parse.hpp"

Request_parse::Request_parse(std::vector<ServerHost>& hosts_conf, ServerHost& config)
    : Error_response()
    , hosts_conf(hosts_conf)
    , config(config)
{}

const std::string& Request_parse::get_method(void) const
{
    return method;
}

const std::string& Request_parse::get_path(void) const
{
    return path;
}

const std::map<std::string, std::string>& Request_parse::get_querry(void) const
{
    return querry;
}

const std::string& Request_parse::get_http_v(void) const
{
    return http_v;
}

const std::string& Request_parse::get_header(const std::string& key) const
{
    return headers.at(key); // i am not sure just filling it
}

const std::string& Request_parse::get_body(void) const
{
    return body;
}

const ServerHost& Request_parse::get_config(void)
{
    return config;
}

bool Request_parse::find_host(void)
{
    std::vector<ServerHost>::iterator it;
    std::string host = headers["Host"];
    if(host.empty()){
        set_error_code(400);
        set_error_msg("Bad Request");
        config = *hosts_conf.end();
        return false;
    }
    for(it = hosts_conf.begin(); it != hosts_conf.end(); it++){
        std::string host_conf = (*it).get_hostname() + ":" + (*it).get_port();
        if(host == host_conf){
            config = (*it);
            return true;
        }
    }

    // should return the default config
    config = *hosts_conf.begin();
    return true;
}

bool Request_parse::check_headers(std::string header)
{
    int pos_nl, pos_p;

    std::string line;
    while(!header.empty())
    {
        pos_nl = header.find("\r\n");
        if(pos_nl == std::string::npos)
            break;
        line = header.substr(0, pos_nl);

        pos_p = line.find(':');
        if(pos_p == std::string::npos)
            continue;
        headers[line.substr(0, pos_p)] = line.substr(pos_p + 2);

        header = header.substr(pos_nl + 2);
    }

    // for(m_it it = headers.begin(); it != headers.end(); it++){
    //     std::cout << "|" << (*it).first << "|   :   |" << (*it).second << "|\n";
    // }
    
    return true;
}

bool Request_parse::check_method(const std::string& meth)
{
    std::vector<std::string> alowed_meth = config.get_last_location_config()->getAllowedMethods();
    std::vector<std::string>::iterator pos = std::find(alowed_meth.begin(), alowed_meth.end(), meth);
    if((meth == "GET" || meth == "DELETE" || meth == "POST") && (pos == alowed_meth.end())){
        set_error_code(405);
        set_error_msg("Method Not Allowed");
        return false;
    }
    if(meth == "POST" && headers["Transfer-Encoding"].empty() && headers["Content-lenght"].empty()){
        set_error_code(400);
        set_error_msg("Bad Request");
        return false;
    }
    if(meth == "POST" && headers["Transfer-Encoding"].empty() && headers["Content-lenght"].empty()){
        set_error_code(411);
        set_error_msg("Lenght Reruired");
        return false;
    }
    if(meth == "POST" && std::atoi(headers["Content-lenght"].c_str()) > config.get_client_max_body_size()){
        set_error_code(413);
        set_error_msg("Content Too Large"); 
        return false;
    }
    return true;
}

bool Request_parse::set_data(const std::string& req)
{
    // std::cout << "---> " << req << '\n';
    if(!check_headers(req.substr(req.find("\r\n") + 2)))
        return false;

    // find the right host config
    if(!find_host())
        return false;

    if(!check_method(req.substr(0, req.find(' '))))
        return false;
    return true;
}