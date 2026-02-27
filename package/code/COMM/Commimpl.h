
#ifndef INC_COMMAPI_H
#define INC_COMMAPI_H

#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

////////////////////////////////////////////////////////////////////////////////////////////
//Notify Message : DLL ==> User

#define CLX_NOTIFY_MSG	"Clx Notify"

// OnThisMessage(WPARAM wParam, LPARAM lParam)
// wParam : not used
// lParam : pointer to struct CNI_General or derived struct
// DLL uses SendMessage(not PostMessage) to send the message.

#define CEV_START_CONNECT	0x0001
#define CEV_CONNECT_PROMPT	0x0100
#define CEV_CONNECT_FAIL	0x0002
#define CEV_CONNECT_SUCC	0x0004
#define CEV_DISCONNECTED	0x0008
#define CEV_ALLCLOSED		0x0010
#define CEV_RECEIVE_DATA	0x0020
#define CEV_SEND_DATA		0x0040
#define CEV_IDLE			0x0200
#define CEV_ASK_DATA		0x0400		//DLL ask User for some data.

struct CNI_General
{
	int m_nSize; // size of structure
	long m_lCommID;
	int m_nEvent; // CEV_...
};

struct CNI_ConnectPrompt
{
	struct CNI_General m_hd;
	const char *m_pszPrompt;
};

struct CNI_ConnectFail
{
	struct CNI_General m_hd;
	BOOL m_bServerContacted;
	const char FAR *m_pszErrorText;
};

struct CNI_ConnectSucc
{
	struct CNI_General m_hd;
	int m_nMaxConnectTime;	// unit: minute
};

struct CNI_Disconnected
{
	struct CNI_General m_hd;
	int m_nLocalOrRemote; // local : 0; remote : 1
};

#define CLX_TS_START	0x0001
#define CLX_TS_MIDDLE   0x0002
#define CLX_TS_END      0x0004
#define CLX_TS_ERROR    0x0008
#define CLX_TS_CANCEL	0x0010

struct CNI_ReceiveData
{
	struct CNI_General m_hd;
	int m_nStatus; // CLX_TS_...
	BOOL m_bFile;
	long m_lDataTotal;
	long m_lDataTransmited;    // bytes already received or sended
	const char FAR* m_pszData; // if m_bFile is TRUE, m_pszData points to file name
};

#define CNI_SendData CNI_ReceiveData

#define CLX_AD_INIT		0x0001		//ask for init data.

struct CNI_AskData
{
	struct CNI_General	m_hd;
	short				m_nType;	//CLX_AD_...
};

///////////////////////////////////////////////////////////////////////////////////////////
// API : User ==> DLL

#define CLX_ERR_GENERAL	1
#define CLX_ERR_INVALID_HANDLE	2
#define CLX_ERR_INVALID_ADDRESS	3
#define CLX_ERR_NO_MEMORY	4
#define CLX_ERR_NOT_SUPPORT	5
#define CLX_ERR_NOT_CONNECTED 6
#define CLX_ERR_INVALID_PROTOCOL 100

typedef void (WINAPI *SessionCloseHook)(long lCommID);

typedef struct tagClxConnectParam
{
	const char FAR *m_pszServerID;
	const char FAR *m_pszCommProtocol;
	const char FAR *m_pszID;
	const char FAR *m_pszPwd;
	short m_nTransType;
	HWND m_hwndNotify;
	long *m_plCommID;
	long m_lReserved;
} ClxConnectParam;

#define	CO_ONETON		0x0001		//可建立一对多连接
#define	CO_NINONE		0x0002		//可有多条连接
#define	CO_LOCAL		0x0004		//本地通讯
#define	CO_INTERNAL		0x0008		//内部使用

typedef struct tagClxCaps
{
	const char*	m_pszClass;
	const char*	m_pszID;
	const char*	m_pszName;
	long		m_lOptions;	
	long		m_lReserved;
} ClxCaps;

BOOL WINAPI ClxCommInit(const char* pszProfile, SessionCloseHook pHook);
BOOL WINAPI ClxConnect(ClxConnectParam* pConnectParam);
BOOL WINAPI ClxIsConnect(long lCommID);
BOOL WINAPI ClxDisconnect(long lCommID);
BOOL WINAPI ClxSendData(long lCommID, const char* pszBuffer, int cbBuffer);
BOOL WINAPI ClxSendFile(long lCommID, const char* pszFileName);
BOOL WINAPI ClxGetLastError(char* szBuf, int nLen);
BOOL WINAPI ClxSetCommOptions(const char* pszParam, HWND hwndParent);
void WINAPI ClxCloseAll();
void WINAPI ClxGetCaps(ClxCaps *pCaps);

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif

