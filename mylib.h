#pragma once
#include <string>
#include <unordered_set>

std::string getFile();
void clean(std::string &s);
std::unordered_set<std::string> loadTlds(const std::string &path);
