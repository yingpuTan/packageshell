
#include "stdafx.h"

#if !defined(_WIN32_WCE)
#include <windowsx.h>
#endif

#include <memory.h> 
#include "packdes.h"

extern void des(char * source, char * dest, char *key,int mode);

void PacketDes(const char _huge *pszSrc, char _huge *pszDest, long & nLen, const char *pszKey, int nMode)
// nMode = 0 : encode, 1: decode; ((the size of *pszDes) >= (((the size of *pszSrc) - 1) / 8 + 1) * 8
{

  	const char _huge *psz = pszSrc;
  	char _huge *psz2 = pszDest;
  	long nLeft = 0;
  	long nConvert = 0;
  	for (nLeft = nLen, nConvert = nLen; nLeft > 0; nLeft -= 8 , psz += 8, psz2 += 8) 
  	{
   		char szTmp[8];
    	if (!nMode) 
    	{
        	if (nLeft < 8) 
        	{
          		nConvert += 8 - nLeft;
        		memset(szTmp, 0, 8);
        		memcpy(szTmp, psz, (int)nLeft);
				des((char *)szTmp, psz2, (char *)pszKey, nMode);
        	}
        	else
        	{
        		memcpy(szTmp, psz, 8);
				des((char *)szTmp, psz2, (char *)pszKey, nMode);
			}
		} 
		else 
		{
        	if (nLeft > 7) 
        	{
        		memcpy(szTmp, psz, 8);
        		des((char *)szTmp, psz2, (char *)pszKey, nMode);
        	} 
		}
    }
	nLen = nConvert;
 }

void Packet3Des(const char _huge *pszSrc, char _huge *pszDest, long & nLen, const char *pszKey1, const char *pszKey2, int nMode)
// nMode = 0 : encode, 1: decode; ((the size of *pszDes) >= (((the size of *pszSrc) - 1) / 8 + 1) * 8
{

	bool bLocalAlloc = true;
	char * pszTmp = 0;
	pszTmp = (char*)new char[nLen + 8];
	
	PacketDes(pszSrc, pszTmp, nLen, pszKey1, nMode);
	PacketDes(pszTmp, pszDest, nLen, pszKey2, !nMode);
	PacketDes(pszDest, pszTmp, nLen, pszKey1, nMode);
	memcpy(pszDest, pszTmp, nLen);
	delete [] (char *)pszTmp;
}

void MakeMac(unsigned char _huge *pszBuffer, long nLen, unsigned char *pszMac)
{
	memset(pszMac, 0, 8);	
	unsigned char _huge *psz = pszBuffer;
	for (; nLen > 0; nLen -= 8, psz += 8)
	{
		int nLoop = 8;
		if (nLen < nLoop)
		{
			nLoop = (int)nLen;
		}
		for (int j= 0; j < nLoop; j++)
		{
			pszMac[j] ^= psz[j];
		}
	}
}

void CreateKey1(unsigned char *pszKey, unsigned char *pszAccount)
{
	for (int i = 0; i < 8; i++)
	{
		pszKey[i] = pszAccount[i] | 0x80;
	}
	for (i = 1; i < 8; i++)
	{
		pszKey[i] ^= pszAccount[i - 1];
	}
}
