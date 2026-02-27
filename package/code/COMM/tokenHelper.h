#pragma once
#include "SimpleTea.h"
#include "HYbase64.h"

std::string __cdecl token_encrypt_encode(const std::string& str);
std::string __cdecl token_decode_decrypt(const std::string& str);
