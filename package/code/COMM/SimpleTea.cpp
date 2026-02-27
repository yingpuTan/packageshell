/*
    Add by ligaoliang;
	TEA Algorithm;
	Version 1.0;
*/
#include "stdafx.h"
#include <string.h> // for memcpy, memset
#include <math.h>  // for log
#include <winsock2.h> // for htonl,htonl do remember link "ws2_32.lib"
#include "SimpleTea.h"


void _init_tea(long* key, int round = 32);
std::vector<unsigned char> _tea_encrypt(const std::string& str);
void _tea_encrypt(const long *in, long *out);
std::string _tea_decrypt(const unsigned char *ptr, size_t size);
void _tea_decrypt(const long *in, long *out);

void __cdecl init_tea(long* key, int round) 
{
    _init_tea(key, round);
}

std::vector<unsigned char> __cdecl tea_encrypt(const std::string& str)
{
    return _tea_encrypt(str);
}

std::string __cdecl tea_decrypt(const std::vector<unsigned char>& input)
{
    if (input.size() == 0)
    {
        // return empty string
        return std::string();
    }

    return _tea_decrypt(&input[0], input.size());
}

//encrypt or decrypt key, default is "73bab3c0d76db9a8cc33c0835d910b87"
long _key[] =
    { 0x73bab3c0,
      0xd76db9a8,
      0xcc33c083,
      0x5d910b87 }; 

int _round = 32; //iteration round to encrypt or decrypt, default is 32



void _init_tea(long* key, int round)
{
    _round = round;

	if (key != 0)
		memcpy(_key, key, 16);
	else
		memset(_key, 0, 16);
}


std::vector<unsigned char> _tea_encrypt(const std::string& input)
{
	std::vector<unsigned char> result;

    if ( input.empty() ) 
        return result;

    size_t padding = 0;
    size_t size = input.size();
    if ( (size % 8) != 0 )
    {
        padding = 8 - (size % 8);
    }
    
    result.resize(size + padding);

	unsigned char plain[8];
	unsigned char crypt[8];

    size_t idx = 0;
    for (; idx < size + padding; idx += 8) {
        memset(plain, 0, sizeof(plain));
        memset(crypt, 0, sizeof(crypt));

        for (int i = 0; i < sizeof(plain) && idx + i < size; i++)
            plain[i] = input[idx + i];

		_tea_encrypt(reinterpret_cast<long*>(plain), reinterpret_cast<long*>(crypt));

        for (int j = 0; j < sizeof(crypt) && idx + j < size + padding; j++)
            result[idx + j] = crypt[j];
    }

    return result;
}

std::string _tea_decrypt(const unsigned char *ptr, size_t size)
{
    std::string result;

    // Validation
    {
        if ( (size % 8) != 0 )
        {
            throw std::runtime_error("length of tea encrypted byte is not an even multiple of 8");
        }
    }

	unsigned char plain[8];
	unsigned char crypt[8];

    size_t idx = 0;
    for ( ; idx < size; idx += 8 ) {
        memset(plain, 0, sizeof(plain));
        memset(crypt, 0, sizeof(crypt));

        for ( int i = 0; i < sizeof(crypt) && idx + i < size; i++ )
            crypt[i] = ptr[idx + i];

		_tea_decrypt(reinterpret_cast<long*>(crypt), reinterpret_cast<long*>(plain));

        for ( int j = 0; j < 8; j++ )
		{
            result.insert(result.end(),plain[j]);
		}
    }

    return result;
}

void _tea_encrypt(const long *in, long *out)
{
	long *k = _key;
	register unsigned long y = ntohl(in[0]);
	register unsigned long z = ntohl(in[1]);
	register long a = k[0];
	register long b = k[1];
	register long c = k[2];
	register long d = k[3];
	register unsigned long delta = 0x9E3779B9; /* (sqrt(5)-1)/2*2^32 */
    register int round = _round;
	register unsigned long sum = 0;
	
    while (round--) {    /* basic cycle start */
        sum += delta;
        y += ((z << 4) + a) ^ (z + sum) ^ ((z >> 5) + b);
        z += ((y << 4) + c) ^ (y + sum) ^ ((y >> 5) + d);
    }    /* end cycle */	
    out[0] = htonl(y);
    out[1] = htonl(z);
}

void _tea_decrypt(const long *in, long *out)
{
	long *k = _key;
	register unsigned long y = ntohl(in[0]);
	register unsigned long z = ntohl(in[1]);
	register long a = k[0];
	register long b = k[1];
	register long c = k[2];
	register long d = k[3];
	register unsigned long delta = 0x9E3779B9; /* (sqrt(5)-1)/2*2^32 */
    register int round = _round;		
	register unsigned long sum = 0;
    
    if (round == 32)
        sum = 0xC6EF3720; /* delta << 5*/
    else if (round == 16)
        sum = 0xE3779B90; /* delta << 4*/
    else
        sum = delta << static_cast<int>(log(round)/log(2));

    while (round--) {    /* basic cycle start */
        z -= ((y << 4) + c) ^ (y + sum) ^ ((y >> 5) + d);
        y -= ((z << 4) + a) ^ (z + sum) ^ ((z >> 5) + b);		
        sum -= delta;
    }    /* end cycle */
    out[0] = htonl(y);
    out[1] = htonl(z);
}
