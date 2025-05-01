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
		const std::string& getIndex() const;
		const std::string& getAlias() const;
		const std::vector<std::string>& getAllowedMethods() const;
		const std::map<int, std::string>& getRedirectionsPages() const;
		// Setters
		void setUrl(const std::string& u);
		void setAutoIndex(bool ai);
		void setIndex(const std::string& idx);
		void setAlias(const std::string& a);
		void setAllowedMethods(const std::vector<std::string>& methods);
		void setRedirectionsPages(const std::map<int, std::string>& pages);
	private:
		std::string url;
		bool autoindex;
		std::string index;
		std::string alias;
		std::vector<std::string>allowed_methods;
		std::map<int, std::string>redirections_pages;
};

