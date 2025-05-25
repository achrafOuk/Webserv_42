#include "Request.hpp"

int count_portions(std::string &source)
{
    
}

std::string path_portion(std::string source, int nb_dir)
{
    std::string res;
    int pos;
    int id = 0;
    res += source[id++];
    for(int i = 0; i < nb_dir; i++){
        pos = source.find_first_of('/', id);
        res += source.substr(id, pos);
        id = pos + 1;
    }
    return res;
}

bool Request::is_location(void)
{
    typename std::vector<LocationConfig>::iterator v_it;
    std::string url;
    std::vector<LocationConfig> locations = config.get_locations_config();
    std::string req_path_portion;
    int count_portions = 0;

    for(v_it = locations.begin(); v_it != locations.end(); v_it++){
        if((*v_it).getUrl() == get_path().substr(0, (*v_it).getUrl().length())){
            location = *v_it;
            return true;
        }
    }
    location = *locations.end();
    return false;
}

void Request::routing_path(void)
{
    if(is_location())
        std::cout << "yes!!\nlocation url is: " << location.getUrl() << '\n';
    else
        std::cout << "No!!\nnot a location, look at server root: " << config.get_root_folder() << '\n';
}