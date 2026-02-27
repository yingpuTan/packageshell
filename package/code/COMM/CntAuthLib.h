#ifndef _CntAuthLib_h
#define _CntAuthLib_h

BOOL CheckCodeSign(const char *pszFileName);
BOOL CheckIPSign(const char *pBuf, int nBuf, const char *pszIP);

//#pragma comment(lib, "ws2_32.lib")
#endif
