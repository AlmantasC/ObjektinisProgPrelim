#pragma once
#include <string>
#include <set>
#include <map>
#include <unordered_set>

std::string getFile();
void clean(std::string &s);
std::unordered_set<std::string> loadTlds(const std::string &path);
void findBySubstring(const std::set<std::string> &zodziai, const std::string &paieska, std::ostream &out);
