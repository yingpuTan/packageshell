
#ifndef INC_ZIP_PACK_H
#define INC_ZIP_PACK_H

#pragma pack(1)

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

struct tagFileInfoHeader
{
	char m_szFlag[3]; //"ZIP"
	long m_lOffset;
	long m_lSize;
	time_t m_tmDate;
	long m_lAttribute;
	long m_lReserved;
	char m_szName[1];
};
typedef struct tagFileInfoHeader CFileInfoHeader;

int ZipupFile(const char *pszPath,const char *pszZipFile);
int UnzipFiles(const char *pszZipFile,const char *pszPath);
int ZipupFiles(const char *pszPath, const char **pFiles, int nFiles, const char *pszZipFile, int bNew);

size_t Zipup(char *inFile,size_t sizes,char ** outpt);
size_t Unzip(char *inFile,size_t sizes,char ** outpt);       
size_t SZipup(char *inFile,size_t sizes,char* outpt, size_t nOut);
size_t SUnzip(char *inFile,size_t sizes,char* outpt, size_t nOut);       

void FreeMiddle(char** psz);

#ifdef __cplusplus
}
#endif // __cplusplus
#pragma pack()

#endif // INC_ZIP_PACK
