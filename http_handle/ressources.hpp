#include "Request_parse.hpp"

class Ressources
{
    private:
        std::vector<std::string> alowed_methods;

    public:
        typedef std::vector<std::string>::iterator it;
        Ressources()
        {
            std::string methods[3] = {"GET", "POST", "DELETE"};
            for(int i = 0; i < (sizeof(methods) / sizeof(methods[0])); i++){
                alowed_methods.push_back(methods[i]);
            }
        }
        bool is_alowed(std::string method)
        {
            it pos = std::find(alowed_methods.begin(), alowed_methods.end(), method);
            if(pos != alowed_methods.end())
                return true;
            return false;
        }
};