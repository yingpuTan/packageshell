//tools.h
#ifndef INC_TOOLS_H
#define INC_TOOLS_H

#pragma	pack(1)
#if !defined(_WIN32_WCE)
	#include <time.h>
#endif

#define	QS_INT			-1
#define	QS_UNINT		-2
#define	QS_LONG			-3
#define	QS_UNLONG		-4
#define	QS_SHORT		-5
#define	QS_WORD		    -6
#define	QS_UNSHORT		-6
#define	QS_FLOAT		-7
#define	QS_DOUBLE		-8

struct KQuickSort
{
	void*	m_pData;
	short	m_nDataLen;
	short	m_nKeyOffset;
	short	m_nKeyLen;
	long	m_nLow;
	long	m_nHigh;
};

struct HXZipHead
{
	char	szFlag[3];		//数据标志 值为"ZIP"
	char    cVersion;		//压缩算法版本,高四位为主版本号,低四位为次版本号,
							//起始为0X10;
	WORD	wOption;		//某些可选项
	WORD	wSize;			//数据头长度

	WORD	wOffset;		//数据偏移量
	DWORD	dwOrigLen;		//数据包原长
	DWORD	dwZipLen;		//压缩后长度
	HXZipHead()
	{
		memset(this, 0, sizeof(HXZipHead));		
		wSize	= sizeof(HXZipHead);
		wOffset = sizeof(HXZipHead);

		cVersion = 0x10;		
		memcpy(szFlag, "ZIP", 3);
	}

};

//functions for quick sort and search
int smartcmp(const void* pBuff1,const void* pBuff2,short count);
int	BinarySearch(struct KQuickSort* pQSData,void* pKeySearchFor);
void QuickSortAscend(struct KQuickSort* pQSData);
void QuickSortDescend(struct KQuickSort* pQSData);
void QuickSortAscend2(struct KQuickSort* pQSData);
void QuickSortDescend2(struct KQuickSort* pQSData);
//
double _atof(const TCHAR* str,int nLen = -1);
long _atol(const TCHAR* str,int nLen = -1);
int  _strlen(const TCHAR* str, int nLen = -1);
TCHAR* _strncpy(TCHAR* string1, const TCHAR* string2, int nCount);
TCHAR* strcpyn(TCHAR* strDest, int nDest, const TCHAR* strSource, int nSource = -1, BOOL bTrim = FALSE);
int wstrcpyn(char* strDest, int nDest, const TCHAR* strSource, int nSource = -1);
int _wcmemcmp(const void* buf1, const void* buf2, size_t count1 = -1, size_t count2 = -1);
int _mwcstrcmp(const TCHAR* psz1, const TCHAR* psz2, TCHAR cToken = ';');

void* smemcpy(void* dest, int nDest, const void* src, int count);

#if !defined(_WIN32_WCE)
int _smkdir(const TCHAR* szPath);
time_t LongToTime(long lDate);
time_t StringToTime(const TCHAR* pszTime);
TCHAR*  TimeToString(time_t tm);
#endif

const TCHAR* RTrim(const TCHAR* strSrc);
const TCHAR* LTrim(const TCHAR* strSrc);
const TCHAR* AllTrim(const TCHAR* strSrc);

//others functions
TCHAR* _tempfname(const TCHAR* dir, const TCHAR* fhead, const TCHAR* ext);
TCHAR* _strtok(TCHAR* s1,TCHAR* s2);
void strins(TCHAR* strPos, int c);
void InsertNumberSpace(TCHAR* strNumber,int cSpace = ',');
void regulatePathString(TCHAR* pszPath);

void ConvertHexToString(const TCHAR *pszSrc, int nCount, TCHAR* pszDest, int nDest);
void ConvertStringToHex(const TCHAR *pszSrc, int nCount, TCHAR* pszDest, int nDest);

TCHAR* EncodeString(const TCHAR *pszSrc,char cValue  = 0,BOOL bStatic = FALSE);
TCHAR* DecodeString(const TCHAR *pszSrc);


//////////////////////////////////////////////////////////////////////
//memory
void* MemoryAllocate(DWORD dwSize);
void MemoryFree(void** lpMemory);
DWORD MemorySize(void* lpMemory);
void* MemoryResize(void* lpMemory, DWORD dwNewSize);

void* DebugGlobalAllocPtr(UINT fuAlloc, DWORD cbAlloc);
BOOL  DebugGlobalFreePtr(void *p);

int CheckString(char* pszData, int nLen);
void GB2Big(char* pszch, size_t nSize);

void __fastcall BIG52GBK(char *szBuf, int nSize = 0);
void __fastcall GBK2BIG5(char *szBuf, int nSize = 0);
void __fastcall GB2GBK(char *szBuf, int nSize = 0);
void __fastcall GBK2GB(char *szBuf, int nSize = 0);
void __fastcall GB2BIG5(char *szBuf, int nSize = 0);
void __fastcall BIG52GB(char *szBuf, int nSize = 0);

BOOL IsOSNeedPermisson();

#ifdef HXZIP
size_t  HXZipup(char* pinData, size_t sizes, char** poutData, unsigned short nOption);
size_t	HXUnzip(char* pinData, size_t sizes, char** poutData);
#endif

#if defined(_WIN32_WCE)
unsigned long time(unsigned long* ltime);
#endif

#pragma pack()
#endif
