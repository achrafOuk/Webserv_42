#include "LocationConfig.hpp"

// Constructor
LocationConfig::LocationConfig() : autoindex(false) {}

const std::string& LocationConfig::getUrl() const {
	return url;
}

bool LocationConfig::getAutoIndex() const {
	return autoindex;
}

const std::string& LocationConfig::getIndex() const {
	return index;
}

const std::string& LocationConfig::getAlias() const {
	return alias;
}

const std::vector<std::string>& LocationConfig::getAllowedMethods() const {
	return allowed_methods;
}

const std::map<int, std::string>& LocationConfig::getRedirectionsPages() const {
	return redirections_pages;
}

void LocationConfig::setUrl(const std::string& u) {
	url = u;
}

void LocationConfig::setAutoIndex(bool ai) {
	autoindex = ai;
}

void LocationConfig::setIndex(const std::string& idx) {
	index = idx;
}

void LocationConfig::setAlias(const std::string& a) {
	alias = a;
}

void LocationConfig::setAllowedMethods(const std::vector<std::string>& methods) {
	allowed_methods = methods;
}

void LocationConfig::setRedirectionsPages(const std::map<int, std::string>& pages) {
	redirections_pages = pages;
}
