#ifndef __JCOMM_H
#define __JCOMM_H
#pragma pack(1)
class CTableFile;

#define			XT_DATAREPLY		WM_USER + 2001 //给子窗口传递消息
struct CommPacket{
	short	m_nHeadSize;	//数据结构长度-1
	long	m_nDataLen;		//返回数据总长，不包括结构部分
	long	m_nTextLen;		//文本数据长度
	DWORD	m_dwZip;		//压缩信息，高四位代表压缩算法
							//低28位代表压缩后的长度，
							//如果为0那么表示未压缩

	//如果需要扩充其他字段，在此处添加，并给m_nHeadSize置正确的值
	char	m_szData[1];	//实际数据，
							//取数据指针的偏移量是 m_nHeadSize

	CommPacket(){
		memset(this, 0, sizeof(CommPacket));
		m_nHeadSize = sizeof(CommPacket) - 1;
	}
};
CString GetCommPacketText(void* pData, int nSize);
char*  GetCommPacketBinary(int& nBinaryLen, void* pData, int nSize);
CString GetCommand(const TCHAR *szLine, char *szMatch, char chEnd);
CString SetCommand(CString& strFull, CString strMatch, CString strCommand, char chEnd);
void FreePacket(char** pPacket);
size_t UnpacketData(void* pData, int nSize, char** pOut);

//加密密码
CString	 EncryptPassword(const TCHAR* pszSource);

//解密密码
CString  DecryptPassword(const TCHAR* pszSource);

int GetIntFromTable(CTableFile *p, LPCSTR szkey);
CString GetStringFromTable(CTableFile *p, LPCSTR szkey);

#pragma pack()
#endif