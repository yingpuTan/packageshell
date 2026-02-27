#include "stdafx.h"
#include "tokenHelper.h"

std::string __cdecl token_encrypt_encode(const std::string& token)
{
	if (token.size() == 0)
	{
		// return empty string
		return std::string();
	}

	std::vector<unsigned char> encrypted = tea_encrypt(token);
	std::string encoded = to_base64(encrypted);

	return encoded;
}

std::string __cdecl token_decode_decrypt(const std::string& encoded)
{
	if (encoded.size() == 0)
	{
		// return empty string
		return std::string();
	}

	std::vector<unsigned char> decoded = from_base64(encoded);
	if (decoded.empty()) {
		// return empty string
		return std::string();
	}
	std::string decrypted = tea_decrypt(decoded);

	return decrypted;
}
