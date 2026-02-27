#pragma once

#include <string> // std::string, std::stol
#include <vector> // std::vector

void __cdecl init_tea(long* key, int round);
std::vector<unsigned char> __cdecl tea_encrypt(const std::string& str);
std::string __cdecl tea_decrypt(const std::vector<unsigned char>& input);