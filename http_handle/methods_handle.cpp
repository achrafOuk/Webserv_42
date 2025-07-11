#include "Request.hpp"
#include "../src/HttpStatusEnum.hpp"

bool Request::try_open(std::string path, int& fd)
{
    //std::cout << "try open:" << path << "\n";
    if(get_response_code() != 200)  // just in case of index not found and still path as directory
        return false;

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
    if(requested_path[requested_path.length() - 1] != '/' && requested_path != "./"){
        set_response_code(301);
        set_response_msg("Moved Permanebtly");
        requested_path += "/";
        return true;
    }

    // to fix
    std::string index = "";
    if (location.getIndexes().size() && isLocation)
    {
        index = location.getIndexes()[0] ;
    }
    else if (!isLocation && config.get_indexes_files().size())
    {
        index = config.get_indexes_files()[0]; 
    }
    //std::string index = (isLocation ? location.getIndexes()[0] : config.get_indexes_files()[0]);
    if(!index.empty() && try_open(requested_path + index, path_fd) && requested_path != "./"){
        requested_path += index;
        return true;
    }
    else
    {
        index = find_directory_index(requested_path);
        if(index.empty() && get_response_code() == 500)
            return false;
        if(!index.empty() && try_open(requested_path + index, path_fd)){
            requested_path += index;
            return true;
        }
    }

    if(requested_path == "./")
    {
        path_fd = -2; // that means this a root and if no index file should the response get the defined
        return false;
    }

    bool auto_index = (isLocation ? location.getAutoIndex() : true);
    if(auto_index)
    {
        fill_err_rquest(200, "OK");
        path_fd = -3; // thet means no file descriptor, but now error beacuse we gonna generate a auto index html page on response
        return false;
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
    requested_path = "." + requested_path;
    // std::cout << requested_path << "\n";

    if(check_path_type(requested_path.c_str()) == 1){
        if(try_open(requested_path, path_fd))
            return true;
    }
    else if(check_path_type(requested_path.c_str()) == 0){
        if(join_to_index())
            return true;
    }
    else{
        // std::cout << "other type path\n";  // in case stat doesn't find the path
        fill_err_rquest(404, "Not Found");
        return false;
    }    
    return true;
}

bool Request::delete_request(void)
{
    std::string file_path =  '.' + this->get_requested_path();
    int path_type = check_path_type(file_path.c_str());
    switch(path_type)
    {
    case -1 :
        this->fill_err_rquest(HTTP_NOT_FOUND, "Page not found");
        break;
    case 0 :
        this->fill_err_rquest(HTTP_FORBIDDEN, "Forbidden");
        break;
    case 1:
        if (access(file_path.c_str(), W_OK) == -1)
        {
            if (errno == EACCES)
                this->fill_err_rquest(HTTP_FORBIDDEN, "Forbidden");
            else
                this->fill_err_rquest(500, "Internal error");
        }
        this->fill_err_rquest(HTTP_NO_CONTENT, "No content");
    }
    return true;
}

bool Request::post_request(std::string &req)
{
    size_t pos = req.find("\r\n\r\n");
    if(!body_collection_step && pos == std::string::npos)
    {
        return 0; // headers not sent completly
    }
    else if(pos == std::string::npos) pos = 0;
    (pos) && (pos += 4);
    body_collection_step = true;

    file_name += req.substr(pos);
    // std::cout << "file_name = " << file_name << "\nlenght = " << file_name.length() << " || content-lenght = " << get_header("Content-Length") << '\n';

    if(file_name.length() + 1 < string_to_int(get_header("Content-Length")) || (pos = req.find("\r\n") != std::string::npos)){
        return false;
    }

    return true;
}