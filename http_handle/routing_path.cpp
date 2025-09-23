#include "Request.hpp"

std::string& replaceAll(std::string& source, const std::string& to_search, const std::string& to_replace_with)
{
    if (to_search.empty()) return source;

    std::string::size_type pos = 0;
    while ((pos = source.find(to_search, pos)) != std::string::npos) {
        source.replace(pos, to_search.length(), to_replace_with);
        pos += to_replace_with.length(); // move past the replacement
    }
    return source;
}

void Request::routing_path(void)
{
    // before any try with location, check if the server redirect or not
    // the server now deny any return in server scoop

    std::map<int, std::string>::iterator m_it;
    location = get_location();
    isLocation = get_isLocation();
    requested_path = get_full_path();

    if(isLocation){
        if(location.is_redirect()){
            m_it = location.getRedirectionsPages().begin();
            requested_path = (*m_it).second;
            set_response_code((*m_it).first);
            set_response_msg((*m_it).first == 301 || (*m_it).first == 308 ? "Moved Permanently" : "moved temporarily"); // there more then just 301 so it will at least one for temporary
            return;
        }
        else if(!location.getAlias().empty()){
            std::string alias_dir = (location.getAlias()[0] != '/' ? "/" + location.getAlias() : location.getAlias());
            requested_path = (alias_dir[alias_dir.length() - 1] == '/' ? alias_dir : alias_dir + "/") + (requested_path[0] == '/' ? requested_path.substr(1) : requested_path);
            // std::cerr << "(alias) full path = " << requested_path << '\n';
        }
        
        else{
            requested_path = (location.get_location_root()[location.get_location_root().length() - 1] == '/' ? location.get_location_root() : location.get_location_root() + "/") + (get_path()[0] == '/' ? get_path().substr(1) : get_path());
            // std::cerr << "(root) full path = " << requested_path << '\n';
        }
    }
    else{
        requested_path = (config.get_root_folder()[config.get_root_folder().length() - 1] == '/' ? config.get_root_folder() : config.get_root_folder() + "/") + (get_path()[0] == '/' ? get_path().substr(1) : get_path());
        // std::cerr << "not location\n";
        // std::cerr << "(server root) full path = " << requested_path << '\n';
    }

    // int fd = open("./temp_file/test", O_CREAT | O_WRONLY, 0664);
    // write(fd, requested_path.c_str(), requested_path.length());

    // std::cout << "[Requested]= " << requested_path << "\n";

}