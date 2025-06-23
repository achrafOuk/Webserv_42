#pragma once
#include <vector>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>

class LocationConfig
{
	public:
		LocationConfig();
		// Getters
		const std::string& getUrl() const;
		bool getAutoIndex() const;
		std::vector<std::string>& getIndexes() ;
		const std::string& getAlias() const;
		const std::vector<std::string>& getAllowedMethods() const;
		std::map<int, std::string>& getRedirectionsPages();
		std::string get_location_root(void);
		bool is_redirect(void);
		// Setters
		void setUrl(const std::string& u);
		void setAutoIndex(bool ai);
		void setIndex(const std::string& idx);
		void setRoot(const std::string& root);
		void setAlias(const std::string& a);
		void addAllowedMethod(const std::string& method );
		void addRedirectionPage(int http_code, const std::string& page );
	private:
		std::string url;
		bool autoindex;
		std::vector<std::string>indexes;
		std::string root;
		std::string alias;
		std::map<int, std::string> error_pages;
		std::vector<std::string>allowed_methods;
		std::map<int, std::string>redirections_pages;
		void set_error_page(int error, const std::string& page);
		std::map<int, std::string>& get_error_pages();

};
