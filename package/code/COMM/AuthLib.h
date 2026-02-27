#ifndef _AuthLib_h
#define _AuthLib_h

BOOL AuthInit(const char *pszProductName);
void AuthEnd();
BOOL CheckCodeSign(const char *pszFileName);
BOOL AuthGetIPSign(char *pBuf, int *pnBuf);
int AuthGetFuncs();
int AuthGetConcurrency();
int AuthGetCertTime(BOOL bEndTime);
BOOL AuthGetCert(char *pBuf, int *pnBuf);
BOOL AuthGetAuthCode(char *pBuf, int *pnBuf);
BOOL AuthUpdateCert(const char *pszProductName);
BOOL AuthBackupCert(const char *pszBackFile);
BOOL AuthGetOrgName(char *pBuf, int *pnBuf);

BOOL AuthSignData(char *pData, int nData, char *pSignature, int *pnSignature);
BOOL AuthVerifySignature(char *pData, int nData, char *pSignature, int nSignature, char *pCert, int nCert);

void AuthSetShowApplyButton(BOOL bShow);

BOOL AuthSignSetCert(char *pCertData, int nCertData);
BOOL AuthSignGetCert(char *pBuf, int *pnBuf);
BOOL AuthSignGetCertName(char *pCert, int nCert, char *pCompany, int *pnCompany);
BOOL AuthSignMakeSignature(char *pData, int nData, char *pSignature, int *pnSignature);
BOOL AuthSignVerifySignature(char *pData, int nData, char *pSignature, int nSignature, char *pCert, int nCert, char *pCompany, int *pnCompany);

BOOL AuthVerifyRootCASignature(char *pData, int nData, char *pSignature, int nSignature);
BOOL AuthVerifyHexinOrgCertSignature(char *pData, int nData, char *pSignature, int nSignature);

BOOL AuthGetPrivateKey(int nKeyNo, char *pKey, int *pnKey);
BOOL AuthGetPublicKey(int nKeyNo, char *pKey, int *pnKey);

#pragma comment(lib, "wsock32.lib")

#if defined(_DEBUG)
	#if defined(_MT)
		#if defined(_DLL)
			#pragma comment(lib, "AuthLib_dmd.lib")
		#else
			#pragma comment(lib, "AuthLib_dm.lib")
		#endif
	#else
		#error authlib must use c multithread library.
	#endif
#else
	#if defined(_MT)
		#if defined(_DLL)
			#pragma comment(lib, "AuthLib_rmd.lib")
		#else
			#pragma comment(lib, "AuthLib_rm.lib")
		#endif
	#else
		#error authlib must use c multithread library.
	#endif
#endif

#endif
