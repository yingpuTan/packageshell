// TransMidPacket.h: interface for the CTransMidPacket class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRANSMIDPACKET_H__F64BFFFD_6F6D_47B9_B2F7_2E625105A0EE__INCLUDED_)
#define AFX_TRANSMIDPACKET_H__F64BFFFD_6F6D_47B9_B2F7_2E625105A0EE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma pack(1)
#include <afxtempl.h>
//通讯格式定义
//注意:字段名在传送中会被转成固定长度，命名时不需要考虑长度,
//     而字段值会被原样发送,所以命名时应注意长度
//字段名 
#define		CF_COMMAND			_T("COMMAND")	//请求类型
#define		CF_FILENAME			_T("FILENAME")  //文件名
#define		CF_FILEVER			_T("FILEVER")   //文件版本
#define		CF_FILEINFO			_T("FILEINFO")  //非执行文件的文件信息 格式是： 文件类型；其他信息
												//DBF文件		DBF；总记录条数；每条记录长度；
												//普通文件		TXT；文件总长度
#define		CF_SENDFLAG			_T("SENDFLAG")	//取文件的返回信息，空或0-普通传送 1增量传送

#define		CF_REPLY			_T("REPLY")     //应答 第一位0成功,其他失败,后面跟失败原因

//_T("COMMAND")字段值定义 
#define		CM_TEST				_T("TS")		//连接测试
#define		CM_UF_CHECK			_T("UF_CHK")	//升级文件确认
#define		CM_UF_SEND			_T("UF_SEND")	//传送升级文件
#define		CM_GET_CJK			_T("GET_CJK")	//取成交回报库
#define		CM_RESTART			_T("RESTART")	//重新启动程序

//取营业部信息定义
#define		CJK_SHAHB			_T("SHAHB")		//上海A股成交回报
#define		CJK_SHBHB			_T("SHBHB")		//上海B股成交回报
#define		CJK_SZAHB			_T("SZAHB")		//深圳A股成交回报
#define		CJK_SZBHB			_T("SZBHB")		//深圳B股成交回报
#define		YYB_LOG				_T("YYBLOG")	//营业部日志
#define		YYB_INI				_T("INI")		//与营业部可执行程序同名的INI文件，在程序当前目录下

#define		HQ_SHOW128			_T("HQ_SHOW128")
#define		HQ_SJSHQ			_T("HQ_SJSHQ")
#define		HQ_GZLX				_T("HQ_GZLX")

#define		OP_ZIPPACKET		0x0001	//压缩数据

//数据的传输格式:
//说明：在数据头部分可以增加其他的数据，添加的位置在头之后，在数据之前
//		数据的入口是在m_nOption中指示的，存放顺序按m_nOption从低到高位
//      的顺序放在整个数据包的最后面，每个数据的格式是2个字节数据长度＋
//		数据
 
typedef struct _TransData
{
	char	m_szFlag[4];	//数据包标志 "TMPD" = "TransMidPacketData"
	WORD	m_nOption;		//一些选项
	short	m_nHeadLen;		//结构头长度
	long	m_nDataLen;		//返回数据长度，这部分是原来写入INFOEXCH.DBF中的部分
							//这部分数据的格式是 4字节数据ID + 2字节数据长度 + 数据
							//数据部分都是字符串，长度不包括结束符，数据中也没有结束符							
	long	m_nAddLen;		//附加数据长度，这是原来多行查询的数据
	char	m_szData[1];	//数据，
	_TransData()
	{
		memset(this, 0, sizeof(_TransData));
		m_nHeadLen = sizeof(_TransData) - 1;
		memcpy(m_szFlag, _T("TMPD"), 4);
	}
}TransData;

typedef CMap<DWORD, DWORD, CString, CString> CMapDbf;

class CTransMidPacket : public CObject  
{
public:
	long	GetFieldValue(const TCHAR* pszFieldName, char* pBuffer, long lMaxSize);
			//将数据项的内容拷贝到pBuffer中,返回拷贝内容的长度
	long	GetFieldLength(const TCHAR* pszFieldName);	//得到一个数据项的长度,如果该数据项不存在,那么返回-1
	CString GetFieldValue(const TCHAR* pszFieldName);//得到数据项的内容
	char*	GetAddData(long& nLen);	//得到附加数据

	BOOL SetFieldValue(const TCHAR* pszFieldName, TCHAR cValue);
	BOOL SetFieldValue(const TCHAR* pszFieldName, const TCHAR* pszFieldValue,int nLen = 0);
	BOOL SetAddData(char* pData, long lSize);

	BOOL UnpacketData(char* pBuffer, long lSize);	//解数据包
	long GetBufferSize();	//得到打包时需要的最大缓冲区长度
	BOOL PacketData(char* pBuffer, long& nMaxLen);	//得到打包好的数据,得到的数据长度可能
													//比GetBufferSize返回的值小,因为数据可能被压缩

	BOOL Dup(CTransMidPacket* pData, BOOL bDeleteOld = TRUE);	
								//将pData的内容复制到当前对象,
								//bDeleteOld说明是否删除原来的数据
	void Empty();						//清空当前对象内容
	CTransMidPacket();
	virtual ~CTransMidPacket();

protected:
	CMapDbf	m_map;
	char*	m_pAddData;
	int		m_nAddDataLen;
	
	short	m_nSignLen;		//数据签名的长度，在
};
#pragma pack()
#endif // !defined(AFX_TRANSMIDPACKET_H__F64BFFFD_6F6D_47B9_B2F7_2E625105A0EE__INCLUDED_)
