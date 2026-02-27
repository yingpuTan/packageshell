#if !defined(_HEXINPACKET_H)
#define _HEXINPACKET_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>
#include <afxmt.h>
#include <string>
#pragma pack(1)

#define 	TMCOMM_FLAG 			"\xfb\xff"	//((unsigned short)0Xfffb)

//错误信息定义
#define 	HTD_ERR_UNKNOW			0x0001		//未知错误，一般是CATCH错误 或是指针为NULL
#define 	HTD_ERR_PACKET			0x0002		//非法数据包
#define 	HTD_ERR_VER_SIGN		0x0003		//验证签名失败
#define 	HTD_ERR_ZIP 			0x0004		//压缩失败
#define 	HTD_ERR_UNZIP			0x0005		//解压缩失败
#define 	HTD_ERR_SIGN			0x0006		//数字签名错误

	
//可选项定义
#define 	OP_FLAG_ZIP 			0x0001		//数据压缩标志
#define 	OP_FLAG_SIGN			0x0002		//数字签名标志
												//数据格式是 1字节签名方式 
												//			签名数据
#define 	OP_FLAG_ENCRYPT 		0x0004		//加密标志
#define		OP_FLAG_ZLIB			0x0008		//ZLIB压缩

typedef struct _HexinTransData
{
	WORD	m_nFlag;		//数据标识	
	WORD	m_nOption;		//一些选项
	DWORD	m_dwId; 		//Session编号
	unsigned short	m_nHeadLen; //数据头长度
	unsigned long	m_nDataLen; 	
							//数据长度,这里是没有压缩的长度
							//这部分数据的格式是 4字节数据ID + 4字节数据长度 + 数据
							//数据部分都是字符串，长度不包括结束符，数据中也没有结束符								
	_HexinTransData()
	{
		memset(this, 0, sizeof(_HexinTransData));		
		memcpy(&m_nFlag, TMCOMM_FLAG, 2);
	}
} HexinTransData;

typedef CMap<DWORD, DWORD, void *, void *> CMapData;
//typedef CMapWordToPtr CMapData;

typedef struct tagHString
{
	int   m_nLen;
	int	  m_nMaxLen;
	char  m_pData[1];
} HString;


class CHexinPacket	
{
public:
	CHexinPacket();
	virtual ~CHexinPacket();

	enum OPTION 	//标志位定义
	{
		PS_BEGIN = 0, //定义开始

		PS_ZIP = 0,
		PS_SIGN,
		PS_ENCRYPT,

		PS_END //定义结束,需要定义其他的在这之前定义
	};

	enum SIGNTYPE
	{
		SIGN_HEXIN = 0, //核新加密的数字签名方式
		SIGN_SSL		//SSL的数字签名
	};

	static BOOL IsHexinPacket(char* pBuffer, long lSize)
	{
		if(lSize <= sizeof(HexinTransData) || pBuffer == NULL)
		{			
			return FALSE;
		}		
		if(memcmp(TMCOMM_FLAG, pBuffer, 2) != 0)
		{			
			return FALSE;
		}
		return TRUE;
	}
	
	static  BOOL IsTransMidPacket(char* pBuffer, long lSize)
	{
		if(lSize <= 16 || pBuffer == NULL)
			return FALSE;
		
		if(memcmp(pBuffer, "TMPD", 4) != 0)
			return FALSE;
		
		return TRUE;
	}
	
	//基本功能函数
	long	GetFieldLength(DWORD dwID); //得到一个数据项的长度,如果该数据项不存在,那么返回-1
	long	GetFieldLength(LPCTSTR field) {return GetFieldLength(ChangeID(field));}
	long	GetFieldValue(DWORD dwID, char* pBuffer, long lMaxSize);
	HString* GetFieldValue(DWORD dwID, BOOL bForce	);

	const char * GetFieldValue(DWORD dwID);
	const char * GetFieldValue(const char *szField);
	long GetFieldValue(const char *szField, char* pBuffer, long lMaxSize);
	CString 	GetFieldValueString(DWORD dwID);
	long		GetFieldValueLong(DWORD dwID);
	double		GetFieldValueDouble(DWORD dwID);	

	CString 	GetFieldValueString(const char *szField);
	long		GetFieldValueLong(const char *szField);
	double		GetFieldValueDouble(const char *szField);	

	BOOL SetFieldValueFormat(DWORD dwID, const char* lpszFormat, ...);
	//将字符串或是二进制数据
	BOOL SetFieldValue(DWORD dwID, const char* pszFieldValue, int nLen = 0);
	BOOL SetFieldValue(DWORD dwID, int	lData); //设置整型数据
	BOOL SetFieldValue(DWORD dwID, double fData);	//设置浮点型数据
	BOOL SetFieldValue(DWORD dwID, char  cData);
	BOOL SetFieldValue(DWORD dwID, const std::string& val) {
		return SetFieldValue(dwID, val.c_str());
	}

	BOOL SetFieldValue(const char *szField, const char* pszFieldValue, int nLen = 0);
	BOOL SetFieldValue(const char *szField, int lData);
	BOOL SetFieldValue(const char *szField, double fData);
	BOOL SetFieldValue(const char *szField, char  cData);
	BOOL SetFieldValue(const char *szField, const std::string& val) {
		return SetFieldValue(szField, val.c_str());
	}

	
	long GetBufferSize();							//得到打包时需要的最大缓冲区长度
	
	BOOL UnpacketData(char* pBuffer, long lSize);	//解数据包	
	//得到打包好的数据,得到的数据长度可能
	//默认不压缩，因为解压缩可能有问题
	BOOL PacketData(char* pBuffer, long& nMaxLen, BOOL bZip = FALSE, BOOL bZlibZip = FALSE);	


	BOOL UnpacketTransMidData(char* pBuffer, long lSize);	//解transmid包
	BOOL PacketTransMidData(char* pBuffer, long& nMaxLen, BOOL bZip = FALSE);	//打transmid包

	BOOL IsEmpty(){return m_map.IsEmpty();}
	
	void Empty();									//清空当前对象内容
	void Dump();

	//辅助功能函数
	short	GetOptionPos(OPTION nOpt);
	short	GetOptionLen(OPTION nOpt) {return m_nOpLength[nOpt];}

	WORD	GetOption() {return m_wOption;}
	void	SetOption(WORD wOption) {m_wOption = wOption;}

	void	SetSignType(SIGNTYPE nSignType){m_cSingType = nSignType;}
	DWORD	GetSId() { return m_dwSessionId; };
	void	SetSId(DWORD dwId) { m_dwSessionId = dwId;};

	DWORD	GetLastError(){return m_dwErrorCode;}
	BOOL	dup(CHexinPacket* pData, BOOL bDeleteOld = TRUE);	//将pData的数据复制到当前对象

	//从PACKET复制数据dwSourceID到dwDestID,如果dwDestID等于0，那么dwDestID就等于dwSourceID
	BOOL	CopyData(CHexinPacket& packet, DWORD dwSourceID, DWORD dwDestID = 0); 
	int 	CopyData(CHexinPacket& packet, DWORD* pdwID, int nCount); //从PACKET复制数据

	BOOL	CopyData(CHexinPacket& packet, LPCTSTR szSource, LPCTSTR szDest = NULL);
	BOOL	CopyData(CHexinPacket& packet, DWORD dwSourceID, LPCTSTR szDest);
	BOOL	CopyData(CHexinPacket& packet, LPCTSTR szSource, DWORD dwDestID);


	BOOL	IsExist(DWORD dwID);		//判断dwID数据项是否存在
	BOOL	IsExist(const TCHAR* pszField);
	
	POSITION GetStartPos()
	{
		return m_map.GetStartPosition();
	}

	DWORD	GetNextID(POSITION& pos)
	{
		HString* phs;
		DWORD	 dwID = 0;
		m_map.GetNextAssoc(pos, dwID, (void *&)phs);
		return dwID;
	}
public:
	//一些静态数据，可以控制整个程序中的数据格式	
	static short	m_nDecimal; 	//浮点型数据转换成字符串的小数点位数
	static DWORD	ChangeID(LPCTSTR pszField);
protected:
	void		SetErrorCode(DWORD error){m_dwErrorCode = error;}
	
	DWORD		m_dwErrorCode;		//错误信息
	WORD		m_wOption;			//数据包标志设置
	short		m_nOffset[16];		//每个标志对应数据的偏移量 只有大于0的偏移量才是有意义的
	short		m_nOpLength[16];	//每个标志数据的长度
	unsigned	short m_nHeadLen;

	unsigned	char  m_cSingType;		//数字签名方式	0－核新加密的数字签名 1－为SSL保留签名空间
	DWORD		m_dwSessionId;

	CMutex		m_mutex;				//内存释放的时候的加锁，保证多线程安全
public:
	unsigned	char* m_pszKey1;		//加密密钥
	unsigned	char* m_pszKey2;		//加密密钥
	unsigned	char* m_pszPrivKey; 	//签名私钥
	unsigned	char* m_pszPublicKey;	//验证签名的公钥

	CMapData	m_map;
};

#pragma pack()
#endif // !defined(AFX_HEXINPACKET_H__2330F150_7BC4_44BF_9BD6_C648CEC209B1__INCLUDED_)
