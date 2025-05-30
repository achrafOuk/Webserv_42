#include "Request.hpp"

bool Request::try_open(std::string& path, int& fd)
{
    if(get_response_code() != 200)  // just in case of index not found and still path as directory
        return false;

    // path.erase(0, 1);
    if(access(path.c_str(), R_OK) == -1)
    {
        if(errno == ENOENT){
            set_response_code(404);
            set_response_msg("Not Found");
            return false;
        }
        else if (errno == EACCES) {
            set_response_code(403);
            set_response_msg("Forbidden");
            return false;
        }
        else{
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
        }
    }

    fd = open(path.c_str(), O_RDONLY);
    if(fd == -1){
            set_response_code(500);
            set_response_msg("Internal Server Error");
            return false;
    }
    return true;
}

std::string Request::find_directory_index(std::string path)
{
    const char* indexs[3] = {"index.html", "index.htm", "index.php"};

    // if(!path.empty())
    //     path.erase(0, 1);
    DIR* dir = opendir(path.c_str());
    if(!dir){
        fill_err_rquest(500, "Internal Server Error");
        return "";
    }

    struct dirent* entry;
    while((entry = readdir(dir)))
    {
        for(int i = 0; i < sizeof(indexs) / sizeof(indexs[0]); i++){
            if(!strcmp(entry->d_name, indexs[i])){
                closedir(dir);
                return indexs[i];
            }
        }
    }
    closedir(dir);
    return "";
}

bool Request::join_to_index(void)
{
    if(full_path[full_path.length() - 1] != '/' && full_path != "./"){
        set_response_code(301);
        set_response_msg("Moved Permanebtly");
        full_path += "/";
        return true;
    }

    std::string index = (isLocation ? location.getIndex() : config.get_index_file());
    if(!index.empty() && full_path != "./"){
        full_path += index;
        return true;
    }
    else
    {
        index = find_directory_index((full_path == "/" ? full_path : full_path));
        if(index.empty() && get_response_code() == 500)
            return false;
        if(!index.empty()){
            full_path += index;
            return true;
        }
    }

    if(full_path == "./")
    {
        path_fd = -2; // that means this a root and if no index file should the response get the defined
        return false;
    }

    // bool auto_index = (isLocation ? location.getAutoIndex() : config.getAutoIndex()); // the server don't have this check for now
    bool auto_index = (check_is_location() ? location.getAutoIndex() : true);
    if(auto_index)
    {
        std::cout << "here! should handle the auto index\n";
    }
    else
    {
        fill_err_rquest(403, "Forbiden");
        return false;
    }

    return true;
}

bool Request::get_request(void)
{
    full_path = "." + full_path;

    if(check_path_type(full_path.c_str()) == 1){
        std::cout << "index =  " << full_path << '\n';
        if(try_open(full_path, path_fd))
            return true;
        else
            return false;
    }
    else if(check_path_type(full_path.c_str()) == 0){
        if(join_to_index()){
            if(try_open(full_path, path_fd))
                return true;
        }
    }
    else{
        // std::cout << "other type path\n";  // in case stat doesn't find the path
        fill_err_rquest(404, "Not Found");
        return false;
    }    
    return true;
}