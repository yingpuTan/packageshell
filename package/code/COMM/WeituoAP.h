
#ifndef INC_WEITUO_API_H
#define INC_WEITUO_API_H

struct CWeiTuoInitInfo
{
	const char *m_pszProfile;
	int (WINAPI *m_pfnGetTime)();
	void (WINAPI *m_pfnWordToVoice)(const char* pcWord,char* pcVoice);
};

extern "C"
BOOL WINAPI Initialize(CWeiTuoInitInfo *pInitInfo);
extern "C"
void WINAPI DoXiaDan(void *pAsk, unsigned short nNumber, char **pReplyData, int *pcbReplyData);
extern "C"
void WINAPI DHWeiTuoProc(void *pCallback, unsigned short nNumber);

#endif
