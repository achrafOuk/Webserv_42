#include "Request.hpp"

int count_path_portions(std::string source)
{
    // that count the url directories
    size_t pos;
    int count = 0;
    // skip the root /
    for(int i = 1; i < source.length(); i++){
        pos = source.find_first_of('/', i);

        if(pos == source.length() - 1)
            break;
        count++;
        if(pos == std::string::npos)
            break;
        i = pos + 1;
    }
    return count;
}

std::string path_portion(std::string source, int nb_dir)
{
    std::string res;
    size_t pos;
    int id = 0;
    res += source[id++];
    for(int i = 0; i < nb_dir; i++){
        pos = source.find('/', id);
        res += (pos == source.length() - 1 ? source.substr(id, pos - 1) : source.substr(id, pos));
        if(pos == std::string::npos)
            break;
        id = pos + 1;
    }
    return res;
}

std::string sub_path(std::string source, std::string to_erase)
{
    std::string::size_type pos;
    pos = source.find(to_erase) + to_erase.length();
    return source.substr(pos);
}

bool Request::check_is_location(void)
{
    typename std::vector<LocationConfig>::iterator v_it;
    std::string url;
    std::vector<LocationConfig> locations = config.get_locations_config();
    std::string req_path_portion;
    int count_portions = 0;
    
    for(v_it = locations.begin(); v_it != locations.end(); v_it++){
        count_portions = count_path_portions((*v_it).getUrl());
        req_path_portion = path_portion(get_path(), count_portions);
        // std::cout << "count = " << count_path_portions << '\n';
        // std::cout << "requested = " << req_path_portion << " | location " << (*v_it).getUrl() << '\n';
        if(req_path_portion == (*v_it).getUrl() || req_path_portion == (*v_it).getUrl() + '/'){
            location = *v_it;
            full_path = sub_path(get_path(), location.getUrl());
            isLocation = true;
            return true;
        }
    }
    full_path = get_path();
    isLocation = false;
    return false;
}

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

    typename std::map<int, std::string>::iterator m_it;

    if(check_is_location()){
        if(location.is_redirect()){
            full_path = (*m_it).second;
            set_response_code((*m_it).first);
            set_response_msg("Moved Permanently"); // there more then just 301 so it will at least one for temporary
            return;
        }

        if(!location.getAlias().empty()){
            full_path = (location.getAlias()[location.getAlias().length() - 1] == '/' ? location.getAlias() : location.getAlias() + "/") + (full_path[0] == '/' ? full_path.substr(1) : full_path);
            // std::cout << "(alias) full path = " << full_path << '\n';
        }
        
        else{
            full_path = (location.get_location_root()[location.get_location_root().length() - 1] == '/' ? location.get_location_root() : location.get_location_root() + "/") + (get_path()[0] == '/' ? get_path().substr(1) : get_path());
            // std::cout << "(root) full path = " << full_path << '\n';
        }
    }
    else{
        full_path = (config.get_root_folder()[config.get_root_folder().length() - 1] == '/' ? config.get_root_folder() : config.get_root_folder() + "/") + (get_path()[0] == '/' ? get_path().substr(1) : get_path());
        // std::cout << "not location\n";
        // std::cout << "(server root) full path = " << full_path << '\n';
    }


}