#pragma once
#include <string> // std::string, std::stol
#include <vector> // std::vector

std::vector<unsigned char> from_base64(const std::string& str);

std::string _to_base64(const unsigned char *ptr, size_t size);
std::string to_base64(const std::vector<unsigned char>& input);
