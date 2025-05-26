#include "LocationConfig.hpp"

// Constructor
LocationConfig::LocationConfig() : autoindex(false), index("index.html") {}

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

std::map<int, std::string>& LocationConfig::getRedirectionsPages() {
	return redirections_pages;
}

std::string LocationConfig::get_location_root(void)
{
	return root;
}

bool LocationConfig::is_redirect(void)
{
	return redirections_pages.size() > 0;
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

void LocationConfig::setRoot(const std::string& root) {
	this->root = root;
}

void LocationConfig::addAllowedMethod(const std::string& method )
{
	this->allowed_methods.push_back(method);
}

void LocationConfig::addRedirectionPage(int http_code, const std::string& page )
{
	this->redirections_pages[http_code] = page;
}


