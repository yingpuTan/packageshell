//////////////////////////////////////////////////////////////////////////
// 功能说明:
// 目前能取得网卡的MAC地址、AWARD 和 AMI 的BIOS信息、硬盘的硬件序列号、硬盘
// 最后一个逻辑分区的ID，CPU的ID信息
// Write by zyb
//////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "HardwareInfo.h"
#include "Tools.h"
#include "GetMacLib.h"
#include "HardwareConfig.h"
#include "winioctl.h"
#include "mminstall.h"
#include "CRegExp.h"//xxd

#include <vector>
#include <algorithm>

#include "../xiadan/resource.h"
#include <winsock.h>
#pragma comment(lib,"ws2_32.lib")
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

using namespace std;

typedef void* PAdapterAddress;//add by lijinghui<68335>客户端取当前Mac地址
extern BOOL DigestPacket(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);

//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:44]
extern BOOL m_bCryptedByGM ;          // 是否国密算法加密
extern BOOL DigestPacketEx(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);
//__Add_by_lirenbo_SEC_VER_<[53402]>END

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
// Define global buffers.
BYTE IdOutCmd [sizeof (SENDCMDOUTPARAMS) + IDENTIFY_BUFFER_SIZE - 1];
//
// Ring0状态下的端口读取函数
//
__declspec(naked) void Ring0GetPortVal()
{
	_asm
	{
		Cmp CL, 1
			Je ByteVal
			Cmp CL, 2
			Je WordVal
			Cmp CL, 4
			Je DWordVal
			
ByteVal:
		
		In AL, DX
			Mov [EBX], AL
			Retf
			
WordVal:
		
		In AX, DX
			Mov [EBX], AX
			Retf
			
DWordVal:
		
		In EAX, DX
			Mov [EBX], EAX
			Retf
	}
}
//
// Ring0状态下的端口写函数
//
__declspec(naked) void Ring0SetPortVal()
{
	_asm
	{
		Cmp CL, 1
			Je ByteVal
			Cmp CL, 2
			Je WordVal
			Cmp CL, 4
			Je DWordVal
			
ByteVal:
		
		Mov AL, [EBX]
			Out DX, AL
			Retf
			
WordVal:
		
		Mov AX, [EBX]
			Out DX, AX
			Retf
			
DWordVal:
		
		Mov EAX, [EBX]
			Out DX, EAX
			Retf
	}
}
// 内存搜索算法
// pMemory 搜索的目标空间
// nMemorySize 搜索的目标大小
// pFind   进行匹配的内存
// nFindSize 进行匹配的内存长度
// 目前的性能:按字节搜索每秒在700MB-1G左右的速度
inline PBYTE Memsearch(const PBYTE pMemory,int nMemorySize,const PBYTE pFind,int nFindSize)
{
    BYTE *cp, *s1, *s2, *endp;
    cp = pMemory;
    endp = (BYTE*)(pMemory + (nMemorySize - nFindSize));
	PBYTE fEnd = (BYTE*)(pFind + nFindSize);
    while(cp <= endp)
    {
        s1 = cp;
        s2 = pFind;
        while ((s2 < fEnd)&&(s1 <= endp)&&(*s1 == *s2))
		{
			s1++, s2++;
		}
        if(s2 == fEnd)
			return cp;
        cp ++;
    }
    return(NULL);
}
//
// 初始化NT下物理内存读写
//
static BOOL _fastcall InitNT(PPMCTXNT ppmctx)
{
	ppmctx->hNtdll = NULL;
	ppmctx->hMemory = NULL;
	
	if (!(ppmctx->hNtdll = LoadLibrary("ntdll.dll")))
	{
		return FALSE;
	}
	
	// 以下从NTDLL获取我们需要的几个函数指针
    if (!(ppmctx->OpenSection = (OpenSectionProc)GetProcAddress(ppmctx->hNtdll, "ZwOpenSection")))
    {
        return FALSE;
    }
	
    if (!(ppmctx->MapViewOfSection = (MapViewOfSectionProc)GetProcAddress(ppmctx->hNtdll, "ZwMapViewOfSection")))
    {
        return FALSE;
    }
	
    if (!(ppmctx->UnmapViewOfSection = (UnmapViewOfSectionProc)GetProcAddress(ppmctx->hNtdll, "ZwUnmapViewOfSection")))
    {
        return FALSE;
    }
	
    if (!(ppmctx->InitUnicodeString = (InitUnicodeStringProc)GetProcAddress(ppmctx->hNtdll, "RtlInitUnicodeString")))
    {
        return FALSE;
    }
	
	GetSystemInfo(&ppmctx->SystemInfo);
	
	// 以下打开内核对象
    WCHAR PhysicalMemoryName[] = L"\\Device\\PhysicalMemory";
    UNICODE_STRING PhysicalMemoryString;
    OBJECT_ATTRIBUTES attributes;
    ppmctx->InitUnicodeString(&PhysicalMemoryString, PhysicalMemoryName);
    InitializeObjectAttributes(&attributes, &PhysicalMemoryString, 0, NULL, NULL);
    NTSTATUS status = ppmctx->OpenSection(&ppmctx->hMemory, SECTION_MAP_READ, &attributes );
	
	return (status >= 0);
}
//
// 释放
//
static void _fastcall ExitNT(PPMCTXNT ppmctx)
{
	if (ppmctx->hMemory != NULL)
	{
		CloseHandle(ppmctx->hMemory);
	}
	
	if (ppmctx->hNtdll != NULL)
	{
		FreeLibrary(ppmctx->hNtdll);
	}
}

static BOOL _fastcall ReadNT(PPMCTXNT ppmctx)
{
	DWORD mask;				// 内存分页大小减1
	DWORD outlen;			// 输出页面总长度
	PVOID vaddress;			// 映射的虚地址
    NTSTATUS status;		// NTDLL函数返回的状态
    LARGE_INTEGER base;		// 物理内存基地址
	
    vaddress = 0;
	mask = ppmctx->SystemInfo.dwPageSize - 1;
	outlen = ppmctx->dwLength + (ppmctx->dwAddr & mask);
    base.QuadPart = (ULONGLONG)(ppmctx->dwAddr & ~mask);
	
	// 映射物理内存地址到当前进程的虚地址空间
    status = ppmctx->MapViewOfSection(ppmctx->hMemory,
        (HANDLE) -1,
        (PVOID *)&vaddress,
        0,
        ppmctx->dwLength,
        &base,
        &outlen,
        ViewShare,
        0,
        PAGE_READONLY);
	
	if (status < 0)
	{
		return FALSE;
	}
	
	// 虚地址加上距离基址的偏移量
	vaddress = (PCHAR)vaddress + (ppmctx->dwAddr & mask);
	
	// 当前进程的虚地址空间中，复制数据到输出缓冲区
	memcpy(ppmctx->pBuffer, vaddress, ppmctx->dwLength); 
	
	// 完成访问，取消地址映射
    status = ppmctx->UnmapViewOfSection((HANDLE)-1, (PVOID)vaddress);
	
	return (status >= 0);
}

// initialize
static BOOL _fastcall Init9X(PPMCTX9X ppmctx)
{
	GDTR gdt;
	LDT ldt;
	WORD wIndex;
	GDT_DESCRIPTOR* pGdtEntry;
	GDT_DESCRIPTOR* pLdtEntry;
	
	GetSystemInfo(&ppmctx->SystemInfo);
	
	/* 限制范围 */
	if (ppmctx->dwAddr >= 0x100000)
	{
		return FALSE;
	}
	
	_asm sgdt [gdt];		/* 全局描述符表 */
	_asm sldt [ldt];		/* 局部描述符表 */
	
	/* 局部描述符表索引 */
	pGdtEntry = (GDT_DESCRIPTOR *)(gdt.dwGDTBase + ldt.Offset);
	
	/* 局部描述符表入口 */
	pLdtEntry = (GDT_DESCRIPTOR *)((DWORD)pGdtEntry->Base_0_15 + 
		((DWORD)pGdtEntry->Base_16_23 << 16) + 
		((DWORD)pGdtEntry->Base_24_31 << 24));
	
	ppmctx->wSelector = 0;
	ppmctx->pLdtEntry = NULL;
	
	/* 跳过前面的保留项 */
	wIndex = 7;
	pLdtEntry += 7;
	
	/* 在局部描述符表中搜索可用的空闲项，找到后使用该项 */
	while (wIndex <= 0x7ff)
	{
		wIndex++;
		pLdtEntry++;
		
		/* 找到空闲项，造出我们需要的段描述符 */
		if (pLdtEntry->Present == 0)
		{
			memset(pLdtEntry, 0, sizeof(*pLdtEntry));
			
			/* 将欲访问的地址作为段的基址，段上限放到最大 */
			pLdtEntry->Base_0_15   = (WORD)ppmctx->dwAddr;
			pLdtEntry->Limit_0_15  = (WORD)0xffff;
			pLdtEntry->Base_16_23  = (BYTE)(ppmctx->dwAddr >> 16);
			pLdtEntry->Base_24_31  = (BYTE)(ppmctx->dwAddr >> 24);
			pLdtEntry->Limit_16_19 = 0x0f;
			pLdtEntry->Type        = 2;
			pLdtEntry->DPL         = 3;
			pLdtEntry->Present     = 1;
			pLdtEntry->System      = 1;
			pLdtEntry->Available   = 1;
			
			ppmctx->wSelector = wIndex * 8 + 7;		/* 段选择器*/
			ppmctx->pLdtEntry = pLdtEntry;			/* LDT入口 */
			
			return TRUE;
		}
	}
	
	return FALSE;
}

// terminate
static void _fastcall Exit9X(PPMCTX9X ppmctx)
{
	/* 释放段描述符 */
	if (ppmctx->pLdtEntry != NULL)
	{
		memset(ppmctx->pLdtEntry, 0, sizeof(GDT_DESCRIPTOR));
	}
}

static BOOL _fastcall Read9X(PPMCTX9X ppmctx)
{
	DWORD i;
	UCHAR cRead;
	WORD wSelector;
	
	wSelector = ppmctx->wSelector;
	
	/* 复制数据字节，用寄存器gs作为段选择器 */ 
	_asm push gs;
	_asm mov gs, wSelector;
	for (i = 0; i < ppmctx->dwLength; i++) 
	{
		_asm mov edx, i;
		_asm mov al, gs:[edx];
		_asm mov cRead, al;
		
		((UCHAR *)ppmctx->pBuffer)[i] = cRead;
	}
	_asm pop gs;
	
	return TRUE;
}


BOOL CHardwareInfo::m_bNewHDDFormat = FALSE;

//////////////////////////////////////////////////////////////////////////
CHardwareInfo::CHardwareInfo()
{
	m_bIsWinNT = IsWinNT();
	m_hDriver = NULL;
	m_cMachineLength = 0;
	memset(m_szMachineCode,0,sizeof(m_szMachineCode));
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:44]
	memset(m_szMachineCodeEx,0,sizeof(m_szMachineCodeEx));
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	m_strMachineFormat = _T("BIOS:%s,HDD:%s,MAC:%s,PI:%s,VOL:%s,VOLNAME:%s");
	EmptyBuffer();
}

CHardwareInfo::~CHardwareInfo()
{
	
}

//修改-冯 广发-东兴需求#236# 2011/12/27
//从通达信dll获取硬件特征码
BOOL CHardwareInfo::GetMACInfoFromTDXDll(CString& strMACInfo, UINT uCmd)
{
	//修改-冯 广发-东兴需求#236# 2011/12/27
	CString strMachineInfo = "";
	HINSTANCE hRasDll = LoadLibrary(_T("GetMachineInfo.dll"));
	if (hRasDll)
	{
		typedef LPSTR (*MYFUNC)(LPSTR);
		MYFUNC GetMachineinfo = NULL;
		GetMachineinfo = (MYFUNC)GetProcAddress(hRasDll,"GetMachineinfo");
		if(GetMachineinfo)
		{
			char asMachineInfo[4000] = {0};
			GetMachineinfo(asMachineInfo);
			strMachineInfo.Format("%s",asMachineInfo);
		}
		FreeLibrary(hRasDll);
	}
	
	if(!strMachineInfo.IsEmpty())
	{
		CRegExp exPage(_T("([^;]+);([^;]+);([^;]+);([^;]+);([^;]+)"));
		strMachineInfo.Replace(";;","; ;");

		BOOL bMatch = exPage.Exec(strMachineInfo);
		if(bMatch)
		{
			strMACInfo = exPage.GetMatch(uCmd);
			if(strMACInfo.CompareNoCase(" ") == 0)
				strMACInfo = "";
			if(!strMACInfo.IsEmpty())
				return TRUE;
		}
	}
	return FALSE;
}

BOOL CHardwareInfo::GetCpuID(CString& strCpuID)
{
	if(GetMACInfoFromTDXDll(strCpuID, MACINFO_CPUID) == TRUE)
		return TRUE;
	return FALSE;
}

BOOL CHardwareInfo::GetMACInfo(CString& strMACInfo , DWORD type)
{
	if(GetMACInfoFromTDXDll(strMACInfo, MACINFO_MAC) == TRUE)
		return TRUE;

	int nRet = GetMacAddr(strMACInfo, type);

	return nRet > 0;
}

//add by lijinghui<68335>客户端取当前正在联网的MAC地址
int CHardwareInfo::GetActiveMacAddress(CString& strMACInfo)
{
	int nRet = 0;
	DWORD dwSize = 0;  
	DWORD dwRetVal = 0;  
	PIP_ADAPTER_ADDRESSES pAddresses = NULL;  
	ULONG outBufLen = 0;  
	PIP_ADAPTER_ADDRESSES pCurrAddresses = NULL;  
	outBufLen = sizeof (IP_ADAPTER_ADDRESSES);  
	pAddresses = (IP_ADAPTER_ADDRESSES *) MALLOC(outBufLen); 
	
	HINSTANCE hLibrary = GetModuleHandle("Iphlpapi.dll");//首先判断dll是否之前被导入
	if (hLibrary == NULL)
	{
		hLibrary = LoadLibrary("Iphlpapi.dll"); 
	}
	PGetMACAddresses  pGetAdaptersAddresses = NULL;
	pGetAdaptersAddresses = (PGetMACAddresses)GetProcAddress(hLibrary, "GetAdaptersAddresses"); 
	if (pGetAdaptersAddresses && pGetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_PREFIX, NULL, pAddresses, &outBufLen)== ERROR_BUFFER_OVERFLOW) 
	{ 
		FREE(pAddresses);  
		pAddresses = (IP_ADAPTER_ADDRESSES *) MALLOC(outBufLen);  
	}
	else
	{
		pAddresses = NULL;
	}
	
	if (pAddresses != NULL) 
	{  	 
		dwRetVal = pGetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_PREFIX, NULL, pAddresses, &outBufLen);  
		
		if (dwRetVal == NO_ERROR) 
		{  
			pCurrAddresses = pAddresses;  
			while (pCurrAddresses) 
			{ 
				CString TempMac = _T("");
				if(pCurrAddresses->OperStatus == 1)
				{
					TempMac.Format("%02X-%02X-%02X-%02X-%02X-%02X;",
						pCurrAddresses->PhysicalAddress[0],
						pCurrAddresses->PhysicalAddress[1],
						pCurrAddresses->PhysicalAddress[2],
						pCurrAddresses->PhysicalAddress[3],
						pCurrAddresses->PhysicalAddress[4],
						pCurrAddresses->PhysicalAddress[5]);	
				}
				if( TempMac != "00-00-00-00-00-00;")	
				{
					nRet++;
					strMACInfo +=TempMac;
				}
				pCurrAddresses = pCurrAddresses->Next;  
			}  
		} 
	 FREE(pAddresses);//释放动态库资源
	 FreeLibrary(hLibrary);
	}
	UINT nPos = strMACInfo.Find(";");
	if (nPos>0)
	{
		strMACInfo = strMACInfo.Left(nPos);
	}
	return nRet;
}
//end by lijinghui

// 取硬盘序列号
BOOL CHardwareInfo::GetHDDInfo(CString& strHDDInfo)
{
	if(GetMACInfoFromTDXDll(strHDDInfo, MACINFO_HDD) == TRUE)
		return TRUE;

	CString strHDDSerial;
	BOOL bRet = GetHardDiskSerial(strHDDSerial);
	if(bRet)
	{
		strHDDSerial.TrimLeft();
		strHDDSerial.TrimRight();
		strHDDSerial.Replace("=", "＝");
		strHDDInfo = strHDDSerial;
	}

	return bRet;

	// 20090916 以下代码暂时先不使用
/*
	long lResult = 0;
	GetHardwareInfoBuffer(NULL, 0, lResult);

	if(lResult <= 0)
	{
		return FALSE;
	}

	long lBuffer = lResult + 1;
	unsigned char* pszBuffer = new unsigned char[lBuffer];
	memset(pszBuffer, 0, lBuffer);

	if(GetHardwareInfoBuffer(pszBuffer, lBuffer, lResult))
	{
		BYTE cHead = (BYTE)pszBuffer[0];

		unsigned char* pHDD = &pszBuffer[1] + (int)cHead;

		BYTE cHead2 = (BYTE)pHDD[0];

		int nLen = (int)cHead2;
		for(int i=1; i<=nLen; i++)
		{
			if(pHDD[i] == '\0')
			{
				pHDD[i] = '|';
			}
		}

		if(pszBuffer)
		{
			delete[] pszBuffer;
			pszBuffer = NULL;
		}

		strHDDInfo = CString((char*)&pHDD[1], nLen);
		strHDDInfo.Replace(" ", "");
		return TRUE;
	}

	if(pszBuffer)
	{
		delete[] pszBuffer;
		pszBuffer = NULL;
	}
	return FALSE;*/
}

BOOL CHardwareInfo::GetBiosDate(CString& strBiosDate)
{
    CHardwareConfig hardwareConfig;
	std::basic_string<TCHAR> bios;
	if (hardwareConfig.GetBiosDate(bios))
	{
		strBiosDate = bios.c_str();
		int nPos = strBiosDate.ReverseFind('/') + 1;
		CString strYear = strBiosDate.Mid(nPos);
		CString strMonDay = strBiosDate.Left(nPos);

		if(atol(strYear) > 80)
		{
			strYear.Insert(0, "19");
		}
		else
		{
			strYear.Insert(0, "20");
		}

		strBiosDate = strMonDay + strYear;
		return TRUE;
	}
	return FALSE;
}

BOOL  CHardwareInfo::GetCpuBrand(CString& strCpuBrand)
{
    CHardwareConfig hardwareConfig;
	std::basic_string<TCHAR> cpu;
	if(hardwareConfig.GetCpuBrand(cpu))
	{
		int nCount = hardwareConfig.GetCpuCoreNumber();
		strCpuBrand = cpu.c_str();
		if(nCount > 1)
		{
			CString strCount;
			strCount.Format("*%d", nCount);
			strCpuBrand += strCount;
		}
		return TRUE;
	}
	return FALSE;
}

//
// 取机器的特征代码
//
unsigned char* CHardwareInfo::GetMachineCode(int *pnLength)
{
	if(m_cMachineLength == 0)
	{
		//m_cMachineLength = sizeof(m_szMachineCode);	
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:45]
		if (m_bCryptedByGM)
		{
			if(GetCodecVersion() == VERSION_1)
				m_cMachineLength = sizeof(m_szMachineCodeEx);
			else
				m_cMachineLength = sizeof(m_szMachineCode);	
		} 
		else
		{
			m_cMachineLength = sizeof(m_szMachineCode);	
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		CString szTemp;
		do 
		{
			// 取BIOS信息
			if(GetBIOSSerialNumber(szTemp))
			{
				break;
			}
			
			// 取硬盘物理序列号
			if(GetHardDiskSerial(szTemp))
			{
				break;
			}

			// MAC
			if(GetMACAddressNetBios(szTemp))
			{
				break;
			}

			// 取最后一个分区的ID
			DWORD dwIDESerial = GetLastHardDiskVolumeID();
			// 为了防止伪造混合CPUID
			CString strCPUSerial;
			GetCPUSerial(strCPUSerial);
			szTemp.Format("%d-%s",dwIDESerial,strCPUSerial);
		}
		while(FALSE);
		//DigestPacket((unsigned char *)szTemp.GetBuffer(0), szTemp.GetLength(), m_szMachineCode);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:45]
		if (m_bCryptedByGM)
		{
			//DigestPacketEx((unsigned char *)szTemp.GetBuffer(0), szTemp.GetLength(), m_szMachineCode);
			if(GetCodecVersion() == VERSION_1)
				DigestPacketEx((unsigned char *)szTemp.GetBuffer(0), szTemp.GetLength(), m_szMachineCodeEx);
			else
				DigestPacket((unsigned char *)szTemp.GetBuffer(0), szTemp.GetLength(), m_szMachineCode);
		} 
		else
		{
			DigestPacket((unsigned char *)szTemp.GetBuffer(0), szTemp.GetLength(), m_szMachineCode);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
	}
	if(pnLength != NULL)
	{
		*pnLength = m_cMachineLength;
	}

	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:46]
	if (m_bCryptedByGM)
	{
		if(GetCodecVersion() == VERSION_1)
			return m_szMachineCodeEx;
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	
	return m_szMachineCode;
}
extern unsigned char* GetUserMachineCode(int* pnLength);
int CHardwareInfo::GetHardwareCode(CString& strUserCode, BOOL bEncode/* = TRUE*/, BOOL bGetMacByIp/* = FALSE*/, CString strLocalIP/* = _T("")*/)
{
	int nLength = 0;
	CString strBIOS, strHDD, strMAC, strSystemDiskInfo;
	
	// 取BIOS信息
	GetBIOSSerialNumber(strBIOS);
	strBIOS = GetMD5String(strBIOS);
	
	// 取硬盘物理序列号
	if(GetHardDiskSerial(strHDD))
	{
		//add_by_zhangqizeng[62978]_东北双硬盘绑定硬盘序列号获取问题
		strHDD.TrimLeft();
		strHDD.TrimRight();
		strHDD.Replace("=", "＝");
		//end_by_zhangqizeng[62978]_东北双硬盘绑定硬盘序列号获取问题
		strHDD = GetMD5String(strHDD);
	}
	else
	{
		strHDD.Format("Err:%08X",GetLastError());
	}
	
	// MAC
	GetMACAddressNetBios(strMAC, bGetMacByIp, strLocalIP);
	
	//系统盘和系统盘信息
	char cDisk = GetSystemDisk();
	strSystemDiskInfo = "";
	if (cDisk != ' ')
	{
		strSystemDiskInfo = GetDiskInfo(cDisk);
	}
	
	//__Add_by_lirenbo_SEC_VER_<[57658]>[山西证券-PC需求]客户端增加采集C盘卷标号_BEGIN  [2017-3-17 14:36]
	//系统盘系列号
	CString strVolumeSerial = _T("");
	CString strVolumeName = _T("");
	GetVolumeSerial(strVolumeSerial, strVolumeName);
	//__Add_by_lirenbo_SEC_VER_<[57658]>END
	
	strUserCode.Format(m_strMachineFormat, strBIOS, strHDD, strMAC, strSystemDiskInfo, strVolumeSerial, strVolumeName);		
	nLength = strUserCode.GetLength();
	return nLength;
}
//
// 清空缓冲
//

//获得系统所在分区
char CHardwareInfo::GetSystemDisk()
{
	char cSysDisk = ' ';
	//获取系统所在系统
	UINT nSize = GetSystemDirectory(NULL, 0);
	char *strPath = new char[nSize];
	strPath[0] = ' ';
	if (GetSystemDirectory(strPath, nSize) != 0)
	{
		//path[0]系统盘符号
		cSysDisk = strPath[0];	
	}
	else
	{	
		cSysDisk = ' ';
	}

	//释放资源
	if (strPath != NULL)
	{
		delete[] strPath;
		strPath = NULL;
	}
	return cSysDisk;
}

//__Add_by_lirenbo_SEC_VER_<[57658]>[山西证券-PC需求]客户端增加采集C盘卷标号_BEGIN  [2017-3-17 14:09]
BOOL CHardwareInfo::GetVolumeSerial(CString &strVolumeSerial, CString &strVolumeName)
{
	//系统盘和系统盘信息
	char cDisk = GetSystemDisk();
	if (cDisk == ' ')  //获取系统盘失败默认C盘
	{
		cDisk = 'C';
	}

	//获取卷标
	char szLable[64];
	char szFSName[64];
	DWORD dwSerialNumber;
	DWORD dxMaxLength;
	DWORD dwFlags;
	int nVolumeSerialLen = 0;

	memset(szLable, 0, 64);

	CString strPath(cDisk);
	strPath += _T(":\\");

	if (GetVolumeInformation(strPath, szLable, 64, &dwSerialNumber, &dxMaxLength, &dwFlags, szFSName, 64) )
	{
		strVolumeSerial.Format(_T("%x"), dwSerialNumber);
		strVolumeName.Format(_T("%s"), szLable);

		//补足8位
		CString strVolumeSerialTmp = strVolumeSerial;
		nVolumeSerialLen = strVolumeSerial.GetLength();
		if(nVolumeSerialLen < 8)
		{			
			strVolumeSerialTmp = CString('0', (8 - nVolumeSerialLen)) + strVolumeSerial;
			
			strVolumeSerial = strVolumeSerialTmp;
		}

		return TRUE;
	}

	return FALSE;
}
//__Add_by_lirenbo_SEC_VER_<[57658]>END

//获取所在分区的具体信息
CString CHardwareInfo::GetDiskInfo(char cDisk)
{
	CString strSystemDisk;

	//获取系统盘所在的大小
	char strSizeDir[3] = {cDisk, ':', '\0'};
	
	ULARGE_INTEGER uLargeFreeBytesCaller;
	ULARGE_INTEGER uLargeTotalBytes;
	ULARGE_INTEGER uLargeFreeBytes;
	
	//获取磁盘大小
	BOOL fResult = GetDiskFreeSpaceEx(
		strSizeDir,
		&uLargeFreeBytesCaller,
		&uLargeTotalBytes,
		&uLargeFreeBytes
		);
	
	__int64 i64TotalBytes = 0;
	__int64 i64FreeBytes = 0;
	int nTotalCapacity = 0;
	int nFreeCapacity = 0;
	
	if (fResult)
	{
		//数据转化
		i64TotalBytes = uLargeTotalBytes.QuadPart;
		i64FreeBytes = uLargeFreeBytes.QuadPart;
		nTotalCapacity = i64TotalBytes / (1<<30);
		nFreeCapacity = i64FreeBytes / (1<<30);
	}
	
	//存储所在盘符的分区文件系统类型
	LPTSTR lpFileSystemNameBuffer = new char[10];
	//文件系统标志
	DWORD dFileSystemFlags = 0;
	
	//构建盘符字符串
	char strDiskFileName[4];
	strDiskFileName[0] = strSizeDir[0];
	strDiskFileName[1] = ':';
	strDiskFileName[2] = '\\';
	strDiskFileName[3] = 0;//字符串结束
	
	//获取盘符文件格式
	BOOL nRet = GetVolumeInformation(
		strDiskFileName,
		NULL,
		0,
		NULL,
		NULL,
		&dFileSystemFlags,
		lpFileSystemNameBuffer,
		10);
	
	CString strFormat("");
	if (nRet)
	{
		strFormat = lpFileSystemNameBuffer;
	}
	
	//释放资源
	if (lpFileSystemNameBuffer != NULL)
	{
		delete[] lpFileSystemNameBuffer;
		lpFileSystemNameBuffer = NULL;
	}
	
	//构建格式
	strSystemDisk.Format("%c,%s,%d", cDisk, strFormat, nTotalCapacity);
	//释放资源
	return strSystemDisk;
}

void CHardwareInfo::EmptyBuffer()
{
	memset(m_szDiskModelBuffer,0,sizeof(char)*256);	
	memset(m_szDiskSerialBuffer,0,sizeof(char)*256);
	memset(m_szDiskContrlBuffer,0,sizeof(char)*256);
}
//
// 判断是不是NT
//
BOOL CHardwareInfo::IsWinNT()
{
	OSVERSIONINFO OSVersionInfo;
	OSVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&OSVersionInfo);
	return OSVersionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT;
}
//
// 判断是不是WIN8
//
BOOL CHardwareInfo::IsWin8()
{
	OSVERSIONINFO OSVersionInfo;
	OSVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&OSVersionInfo);
	return ((OSVersionInfo.dwMajorVersion == 6) && (OSVersionInfo.dwMinorVersion == 2));
}
//
// 读取硬盘序列号的接口
//
BOOL CHardwareInfo::GetHardDiskSerial(CString &strSerial)
{
	try
	{
		EmptyBuffer();
		strSerial = "00000000";
		BOOL bRet = FALSE;
		if(m_bIsWinNT)
		{
			if(ReadPhysicalDriveInNT())
			{
				bRet = TRUE;
			}
			else
			{
				// 读失败可能是因为没有权限
				if(ReadIdeDriveAsScsiDriveInNT())
				{
					bRet = TRUE;
				}
			}
		}
		else
		{
			if(ReadDrivePortsInWin9X())
			{
				bRet = TRUE;
			}
		}

		if(bRet)
		{
			strSerial.Format("%s", m_szDiskSerialBuffer);
		}
		else
		{
			bool ret=false;
			ret=ReadPhysicalDriveInNTWithZeroRights();
			if(ret!=false)
			{
				strSerial=m_szDiskSerialBuffer;
				return ret;
			}
			else
			{
				ret=ReadPhysicalDriveInNTUsingSmart();
				if(ret!=false)
				{
					strSerial=m_szDiskSerialBuffer;
					return ret;
				}
			}		
		}

		return bRet;
	}
	catch (...) 
	{
		return FALSE;
	}
}
//
// 得到机器的网卡地址
//
BOOL CHardwareInfo::GetMACAddressNetBios(CString &strMAC, BOOL bGetMacByIp/* = FALSE*/, CString strLocalIP/* = _T("")*/)
{
	//修改-冯 广发-东兴需求#236# 2011/12/27 
	//int nRet = GetMacAddr(strMAC, MAC_PCI);  //old

	//__Add_by_lirenbo_SEC_VER_<[48128]>[长城证券-PC交易]长城证券PC客户端获取有效MAC地址_BEGIN  [2016-10-17 9:38]
	int nRet = 0;
	if (bGetMacByIp)
	{
		CString StrIp = _T("");
		GetProcessServerIP(StrIp);
		nRet = GetActiveMacAddress(strMAC);
	
		if (strMAC.IsEmpty())
			nRet= GetMacAddr(strMAC, MAC_PCI,0,StrIp);

		if(nRet <= 0 && !strLocalIP.IsEmpty())
		{
			nRet = GetMacAddr(strMAC, MAC_PCI, 0, strLocalIP);
		}

		if (nRet <= 0)
		{
			nRet = GetMacAddr(strMAC, MAC_PCI);
		}
	}
	else
	{
		//取当前正在联网的网卡地址，如果没取到按以前的逻辑获取所有的网卡地址
		nRet = GetActiveMacAddress(strMAC);
		if (strMAC.IsEmpty())
			nRet = GetMacAddr(strMAC, MAC_PCI);
	}
	//__Add_by_lirenbo_SEC_VER_<[46692]>END

	if(nRet <= 0)
	{
		//这里要改，获取网卡并排序
		CString ServerIp = "";
		
		CString strTcpMac;
		strTcpMac.LoadString(IDS_TCP_MAC);
		
		int nRet = -1;
		if(strTcpMac == "1")
		{
			GetProcessServerIP(ServerIp);
			nRet= GetMacAddr(strMAC, MAC_PCI,0,ServerIp);
			
		}
		else
		{
			CString strMacAll;
			nRet = GetMacAddr(strMacAll, MAC_PCI, 0, "");
			vector<CString> vec;
			int start = 0;
			int next = -1;
			next = strMacAll.Find(";", start);
			while (next >= 0) 
			{
				CString strTmp;
				strTmp = strMacAll.Mid(start, next - start);
				vec.push_back(strTmp);
				start = next + 1;
				next = strMacAll.Find(";", start);
			}
			
			if(nRet >0)
			{
				sort(vec.begin(), vec.end());
				strMAC = vec[0];
			}
			
		}
	}

	if(nRet <= 0 || strMAC == "00-00-00-00-00-00")
	{
		GetMACInfo(strMAC);
	}
	int nPos = strMAC.Find(";");
	if(nPos > 0)
	{
		strMAC = strMAC.Left(nPos);
	}
	strMAC.MakeUpper();

	return nRet > 0;
/*
	ASTAT Adapter;
    NCB ncb;
    UCHAR uRetCode;
    LANA_ENUM lana_enum;
	strMAC = "00-00-00-00-00-00";
	
    memset( &ncb, 0, sizeof(ncb) );
    ncb.ncb_command = NCBENUM;
    ncb.ncb_buffer = (unsigned char *) &lana_enum;
    ncb.ncb_length = sizeof(lana_enum);
	uRetCode = Netbios( &ncb );
	if (uRetCode || lana_enum.length < 1)
		return FALSE;
	
    memset( &ncb, 0, sizeof(ncb) );
    ncb.ncb_command = NCBRESET;
	ncb.ncb_lana_num = lana_enum.lana[0];    
	uRetCode = Netbios( &ncb );
	if (uRetCode)
		return FALSE;
	
	memset( &ncb, 0, sizeof(ncb) );
    ncb.ncb_command = NCBASTAT;
    ncb.ncb_lana_num = lana_enum.lana[0];
	strcpy((char *)ncb.ncb_callname, "*");
	ncb.ncb_buffer = (unsigned char *) &Adapter; 
    ncb.ncb_length = sizeof(Adapter);
	uRetCode = Netbios( &ncb );
	
	if (uRetCode)
		return FALSE;

	strMAC.Format("%02X-%02X-%02X-%02X-%02X-%02X",
		Adapter.adapt.adapter_address[0],
		Adapter.adapt.adapter_address[1],
		Adapter.adapt.adapter_address[2],
		Adapter.adapt.adapter_address[3],
		Adapter.adapt.adapter_address[4],
		Adapter.adapt.adapter_address[5]);
	return TRUE;
	*/
}
//
// 按照某种优先级得到机器的局域网地址
// 202.*，172.*，168.*，192.*，127.*
//
BOOL CHardwareInfo::GetLocalIP(CString &strLocalIP)
{

	long lResult = 0;
	long nNetCardNum = 0;
	GetMacAddrBuf(NULL,0,lResult,MAC_MASK^MAC_VIRTUAL);
	
	if(lResult > 0)
	{
		nNetCardNum = lResult/6;
	}
	

	WORD   wVersionRequested   =   MAKEWORD(2, 2);   
	WSADATA   wsaData;   
	if(WSAStartup(wVersionRequested, &wsaData))   
	{     
		return   FALSE;   
	}   

	//////////////////   
	//   Get   host   name.   
	//   
	char   hostname[256];   
	int   res = gethostname(hostname,   sizeof(hostname));   
	if(res != 0)   
	{     
		return   FALSE;   
	}    

	////////////////   
	//   Get   host   info   for   hostname.     
	//   
	hostent*   pHostent = gethostbyname(hostname);   
	if (pHostent==NULL)   
	{     
		return   FALSE;   
	}   

	hostent&   he   =   *pHostent;   
/////////////////////////////////////////////////////////////////
	//如果只有一块网卡的时候
	if(nNetCardNum == 1)
	{
		sockaddr_in   sa;  
		memcpy (&sa.sin_addr.s_addr,   he.h_addr_list[0],he.h_length); 
		strLocalIP = inet_ntoa(sa.sin_addr);
		return TRUE;
	}	
/////////////////////////////////////////////////////////////////
	//根据进程占用的TCP连接获取本地IP;
	CString strServerIP;	
	GetProcessServerIP(strServerIP);
	CString strLocal;
	if(!strServerIP.IsEmpty())
	{
		GetLocalIpFromServerIp(strServerIP, strLocal);
	}
	
    if(!strLocal.IsEmpty())
	{
		strLocalIP = strLocal;
		return TRUE;
	}
/////////////////////////////////////////////////////////////////////
//以据旧的方式获取本地IP
	//////////////////   
	//   Parse   the   hostent   information   returned   
	//   
	//printf("name=%s\naliases=%s\naddrtype=%d\nlength=%d\n",   he.h_name,   he.h_aliases,   he.h_addrtype,   he.h_length);   

	char * IPArray[5] = {"202", "172", "168", "192", "127"};
	sockaddr_in   sa;   
	for(int   nAdapter=0;   he.h_addr_list[nAdapter];   nAdapter++)   
	{   
		memcpy (&sa.sin_addr.s_addr,   he.h_addr_list[nAdapter],he.h_length);   
		//   Output   the   machines   IP   Address.   
		CString strIP = inet_ntoa(sa.sin_addr);
		for (int i=0; i<sizeof(IPArray)/sizeof(IPArray[0]); ++i)
		{
			if (IPArray[i] == strLocalIP.Mid(0, 3))
			{
				break;
			}
			if (IPArray[i] == strIP.Mid(0, 3))
			{
				strLocalIP = strIP;
				break;
			}
		}
	}   
	//////////////////   
	//   Terminate   windows   sockets   API   
	//   
	if(!strLocalIP.IsEmpty())
		return TRUE;

	WSACleanup();  	
	return   FALSE;   
}
//
// 取得最后一个逻辑分区的磁盘ID,因为这个相对稳定
// 如果直接取C盘的话，用户可能会经常Format
//
DWORD CHardwareInfo::GetLastHardDiskVolumeID()
{
	DWORD dwSerialNumber = 0;
	char szBuffer[128] = {0};
	
	// 得到所有的逻辑磁盘
	int nReturnLength = GetLogicalDriveStrings(128,szBuffer);
	if(nReturnLength == 0 || szBuffer[0] == '\0')
		return dwSerialNumber;
	
	char *p = NULL;
	// 因为结尾有两个\0\0所以要减掉2
	for(int i = nReturnLength - 1 - 2; i >= 0; i --)
	{
		if(szBuffer[i] == '\0'||i == 0)
		{
			if(i == 0)
			{
				p = szBuffer;
			}
			if(GetDriveType(p) == DRIVE_FIXED)
			{
				GetVolumeInformation(p,NULL,NULL,&dwSerialNumber,NULL,NULL,NULL,NULL); 	
				break;
			}
		}
		p = &szBuffer[i];
	}
	return dwSerialNumber;
}
// 得到BIOS的序列号，目前只能支持AMI的和AWARD的BIOS
// 其他型号的因为没有工业标准所以暂时取不到
// 
BOOL CHardwareInfo::GetBIOSSerialNumber(CString &strBIOS)
{
	try
	{
		BOOL bRet = FALSE;
		strBIOS = "000000000000000000000000000000";
		PBYTE pBuffer = new BYTE[BIOS_PHY_SIZE + 4];
		do 
		{
			// 从物理内存中读取从0xF0000开始的64K字节
			bRet = ReadPhyMemory(BIOS_PHY_ADDRESS,BIOS_PHY_SIZE,pBuffer);
			if(!bRet)
				break;
			
			PBYTE pFind = NULL;
			// 先搜索AWARD的标志
			pFind = Memsearch(pBuffer,BIOS_PHY_SIZE,(PBYTE)AWARD_BIOS_SIG,strlen(AWARD_BIOS_SIG));
			if(pFind != NULL)
			{
				strBIOS.Format("%s-%s",AWARD_BIOS_SIG,(char*)(pBuffer + (AWARD_SERIAL_ADDR - BIOS_PHY_ADDRESS)));
				bRet = TRUE;
				break;
			}
			else
			{
				// 可能不是AWARD的BIOS，再用AMI的特征进行扫描
				pFind = Memsearch(pBuffer,BIOS_PHY_SIZE,(PBYTE)AMI_BIOS_SIG,strlen(AMI_BIOS_SIG));
				if(pFind != NULL)
				{
					strBIOS.Format("%s-%s",AMI_BIOS_SIG,(char*)(pBuffer + (AMI_SERIAL_ADDR - BIOS_PHY_ADDRESS)));
					bRet = TRUE;
					break;
				}
			}		
		}
		while(FALSE);
		delete []pBuffer;
		return bRet;
	}
	catch (...) 
	{
		return FALSE;
	}
}
// 读取物理内存，WinNT/2K/2K3需要有Administrator权限
// pPhyAddress		欲读取的物理内存地址
// lReadSize		欲读取的物理内存大小
// pBuffer			缓冲区指针
BOOL CHardwareInfo::ReadPhyMemory(DWORD pPhyAddress,ULONG lReadSize,PBYTE pBuffer)
{
	BOOL ret;
	try
	{
		if (m_bIsWinNT)
		{
			ret = ReadPhyMemoryNT(pPhyAddress,lReadSize,pBuffer);
		}
		else
		{
			ret = ReadPhyMemory9X(pPhyAddress,lReadSize,pBuffer);
		}
		return ret;	
	}
	catch (...) 
	{
		return FALSE;
	}
}
//
// Only For NT/2K/2K3
//
BOOL CHardwareInfo::ReadPhyMemoryNT(DWORD pPhyAddress, ULONG lReadSize, PBYTE pBuffer)
{
	__try
	{
		PMCTXNT pmctx;
		pmctx.pBuffer = pBuffer;
		pmctx.dwAddr = pPhyAddress;
		pmctx.dwLength = lReadSize;
		if (!InitNT(&pmctx))
		{
			return FALSE;
		}
		if (!ReadNT(&pmctx))
		{
			ExitNT(&pmctx);	
			return FALSE;
		}
		ExitNT(&pmctx);
		return TRUE;
	}
	__except(1)
	{
		return FALSE;
	}
}
//
// Only For 9X/ME
//
BOOL CHardwareInfo::ReadPhyMemory9X(DWORD pPhyAddress,ULONG lReadSize,PBYTE pBuffer)
{
	__try
	{
		PMCTX9X pmctx;
		pmctx.pBuffer = pBuffer;
		pmctx.dwAddr = pPhyAddress;
		pmctx.dwLength = lReadSize;
		if (!Init9X(&pmctx))
		{
			return FALSE;
		}	
		if (!Read9X(&pmctx))
		{
			Exit9X(&pmctx);	
			return FALSE;
		}
		Exit9X(&pmctx);
		return TRUE;	
	}
	__except(1)
	{
		return FALSE;
	}
}
//
// WinNT
//
int CHardwareInfo::ReadPhysicalDriveInNT(void)
{
	__try
	{
		int done = FALSE;
		int drive = 0;
		
		HANDLE hPhysicalDriveIOCTL = 0;
		char driveName [256];
		
		sprintf (driveName, "\\\\.\\PhysicalDrive%d", drive);
		hPhysicalDriveIOCTL = CreateFile (driveName,
			GENERIC_READ | GENERIC_WRITE, 
			FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
			OPEN_EXISTING, 0, NULL);
		if (hPhysicalDriveIOCTL != INVALID_HANDLE_VALUE)
		{
			GETVERSIONOUTPARAMS VersionParams;
			DWORD               cbBytesReturned = 0;
			memset ((void*) &VersionParams, 0, sizeof(VersionParams));
			if ( ! DeviceIoControl (hPhysicalDriveIOCTL, DFP_GET_VERSION,
				NULL, 
				0,
				&VersionParams,
				sizeof(VersionParams),
				&cbBytesReturned, NULL) )
			{
				
			}
			if (VersionParams.bIDEDeviceMap > 0)
			{
				BYTE             bIDCmd = 0;   // IDE or ATAPI IDENTIFY cmd
				SENDCMDINPARAMS  scip;
				bIDCmd = (VersionParams.bIDEDeviceMap >> drive & 0x10) ? IDE_ATAPI_IDENTIFY : IDE_ATA_IDENTIFY;
				memset (&scip, 0, sizeof(scip));
				memset (IdOutCmd, 0, sizeof(IdOutCmd));
				if ( DoIDENTIFY (hPhysicalDriveIOCTL, 
					&scip, 
					(PSENDCMDOUTPARAMS)&IdOutCmd, 
					(BYTE) bIDCmd,
					(BYTE) drive,
					&cbBytesReturned))
				{
					DWORD diskdata [256];
					int ijk = 0;
					USHORT *pIdSector = (USHORT *)
						((PSENDCMDOUTPARAMS) IdOutCmd) -> bBuffer;
					
					for (ijk = 0; ijk < 256; ijk++)
						diskdata [ijk] = pIdSector [ijk];
					
					PrintIdeInfo (drive, diskdata);					
					done = TRUE;
				}
                 

			}
			
			CloseHandle (hPhysicalDriveIOCTL);
		}
		
		return done;
	}
	__except(1)
	{
		return FALSE;
	}
}

int CHardwareInfo::ReadIdeDriveAsScsiDriveInNT (void)
{
	__try
	{
		int done = FALSE;
		int controller = 0;
		
		HANDLE hScsiDriveIOCTL = 0;
		char   driveName [256];
		
		sprintf (driveName, "\\\\.\\Scsi%d:", controller);
		hScsiDriveIOCTL = CreateFile (driveName,
			GENERIC_READ | GENERIC_WRITE, 
			FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
			OPEN_EXISTING, 0, NULL);
		if (hScsiDriveIOCTL != INVALID_HANDLE_VALUE)
		{
			int drive = 0;
			
			for (drive = 0; drive < 2; drive++)
			{
				char buffer [sizeof (SRB_IO_CONTROL) + SENDIDLENGTH];
				SRB_IO_CONTROL *p = (SRB_IO_CONTROL *) buffer;
				SENDCMDINPARAMS *pin =
					(SENDCMDINPARAMS *) (buffer + sizeof (SRB_IO_CONTROL));
				DWORD dummy;
				
				memset (buffer, 0, sizeof (buffer));
				p -> HeaderLength = sizeof (SRB_IO_CONTROL);
				p -> Timeout = 10000;
				p -> Length = SENDIDLENGTH;
				p -> ControlCode = IOCTL_SCSI_MINIPORT_IDENTIFY;
				strncpy ((char *) p -> Signature, "SCSIDISK", 8);
				
				pin -> irDriveRegs.bCommandReg = IDE_ATA_IDENTIFY;
				pin -> bDriveNumber = drive;
				
				if (DeviceIoControl (hScsiDriveIOCTL, IOCTL_SCSI_MINIPORT, 
					buffer,
					sizeof (SRB_IO_CONTROL) +
					sizeof (SENDCMDINPARAMS) - 1,
					buffer,
					sizeof (SRB_IO_CONTROL) + SENDIDLENGTH,
					&dummy, NULL))
				{
					SENDCMDOUTPARAMS *pOut =
						(SENDCMDOUTPARAMS *) (buffer + sizeof (SRB_IO_CONTROL));
					IDSECTOR *pId = (IDSECTOR *) (pOut -> bBuffer);
					if (pId -> sModelNumber [0])
					{
						DWORD diskdata [256];
						int ijk = 0;
						USHORT *pIdSector = (USHORT *) pId;
						
						for (ijk = 0; ijk < 256; ijk++)
							diskdata [ijk] = pIdSector [ijk];
						
						PrintIdeInfo (controller * 2 + drive, diskdata);
						
						done = TRUE;
					}
				}
			}
			CloseHandle (hScsiDriveIOCTL);
		}
		
		return done;
	}
	__except(1)
	{
		return FALSE;
	}
}
//
// Win9x读取硬盘信息的函数
//
int CHardwareInfo::ReadDrivePortsInWin9X (void)
{
	__try
	{
		int done = FALSE;
		int drive = 0;
		
		DWORD diskdata [256] = {0};
		WORD  baseAddress = 0x1f0;   
		DWORD portValue = 0;
		int waitLoop = 0;
		int index = 0;		
		waitLoop = 100000;
		while (--waitLoop > 0)
		{
			GetPortVal((WORD) (baseAddress + 7), &portValue, (BYTE) 1);
			
			if ((portValue & 0x40) == 0x40) 
				break;
			
			if ((portValue & 0x01) == 0x01) 
				break;
		}
		
		// 没有读到
		if (waitLoop < 1)
			return done;
		
		SetPortVal ((WORD) (baseAddress + 6), 0xA0, 1);	
		SetPortVal ((WORD) (baseAddress + 7), 0xEC, 1);
		
		waitLoop = 100000;
		while (--waitLoop > 0)
		{
			GetPortVal ((WORD) (baseAddress + 7), &portValue, 1);
			if ((portValue & 0x48) == 0x48)
				break;
			
			if ((portValue & 0x01) == 0x01) 
				break;
		}
		
		
		if (waitLoop < 1 || portValue & 0x01) 
			return done;
		
		for (index = 0; index < 256; index++)
		{
			diskdata [index] = 0;   //  init the space
			GetPortVal (baseAddress, &(diskdata [index]), 2);
		}
		
		PrintIdeInfo (drive, diskdata);
		done = TRUE;
		
		return done;
	}
	__except(1)
	{
		return FALSE;
	}
}
//
// Win9x进入系统特权级别Ring0的函数
//
bool CHardwareInfo::CallRing0(PVOID pvRing0FuncAddr, WORD wPortAddr, PDWORD pdwPortVal, BYTE bSize)
{
	struct GDT_DESCRIPTOR *pGDTDescriptor;
	struct GDTR gdtr;
	WORD CallgateAddr[3];
	WORD wGDTIndex = 1;
	
	_asm Sgdt [gdtr]
		
	pGDTDescriptor = (struct GDT_DESCRIPTOR *)(gdtr.dwGDTBase + 8);
	
	for (wGDTIndex = 1; wGDTIndex < (gdtr.wGDTLimit / 8); wGDTIndex++)
	{
		if (pGDTDescriptor->Type == 0     &&
			pGDTDescriptor->System == 0   &&
			pGDTDescriptor->DPL == 0      &&
			pGDTDescriptor->Present == 0)
		{
			struct CALLGATE_DESCRIPTOR *pCallgate;
			
			pCallgate =	(struct CALLGATE_DESCRIPTOR *) pGDTDescriptor;
			pCallgate->Offset_0_15 = LOWORD(pvRing0FuncAddr);
			pCallgate->Selector = 0x28;
			pCallgate->ParamCount =	0;
			pCallgate->Unused = 0;
			pCallgate->Type = 0xc;
			pCallgate->System = 0;
			pCallgate->DPL = 3;
			pCallgate->Present = 1;
			pCallgate->Offset_16_31 = HIWORD(pvRing0FuncAddr);
			
			CallgateAddr[0] = 0x0;
			CallgateAddr[1] = 0x0;
			CallgateAddr[2] = (wGDTIndex << 3) | 3;
			
			_asm Mov DX, [wPortAddr]
			_asm Mov EBX, [pdwPortVal]
			_asm Mov CL, [bSize]
			_asm Call FWORD PTR [CallgateAddr]
								
			memset(pGDTDescriptor, 0, 8);
			return true;
		}
		pGDTDescriptor++; 
	}
	return false;
}

bool CHardwareInfo::GetPortVal(WORD wPortAddr, PDWORD pdwPortVal, BYTE bSize)
{
	return CallRing0((PVOID)Ring0GetPortVal, wPortAddr, pdwPortVal, bSize);
}

bool CHardwareInfo::SetPortVal(WORD wPortAddr, DWORD dwPortVal, BYTE bSize)
{
	return CallRing0((PVOID)Ring0SetPortVal, wPortAddr, &dwPortVal, bSize);
}
//
// 将取得的结果转换成字符形式
//
void CHardwareInfo::PrintIdeInfo (int drive, DWORD diskdata [256])
{
	strcpy (m_szDiskModelBuffer,
		ConvertToString (diskdata, 27, 46));
	strcpy (m_szDiskSerialBuffer,
		ConvertToString (diskdata, 10, 19));
	strcpy (m_szDiskContrlBuffer,
		ConvertToString (diskdata, 23, 26));
}

char *CHardwareInfo::ConvertToString (DWORD diskdata [256], int firstIndex, int lastIndex)
{
	static char string [1024];
	int index = 0;
	int position = 0;
	
	for (index = firstIndex; index <= lastIndex; index++)
	{
		string [position] = (char) (diskdata [index] / 256);
		position++;
		
		string [position] = (char) (diskdata [index] % 256);
		position++;
	}
	
	string [position] = '\0';
	
	for (index = position - 1; index > 0 && ' ' == string [index]; index--)
		string [index] = '\0';
	
	return string;
}


BOOL CHardwareInfo::DoIDENTIFY (HANDLE hPhysicalDriveIOCTL, PSENDCMDINPARAMS pSCIP,
                 PSENDCMDOUTPARAMS pSCOP, BYTE bIDCmd, BYTE bDriveNum,
                 PDWORD lpcbBytesReturned)
{
	pSCIP -> cBufferSize = IDENTIFY_BUFFER_SIZE;
	pSCIP -> irDriveRegs.bFeaturesReg = 0;
	pSCIP -> irDriveRegs.bSectorCountReg = 1;
	pSCIP -> irDriveRegs.bSectorNumberReg = 1;
	pSCIP -> irDriveRegs.bCylLowReg = 0;
	pSCIP -> irDriveRegs.bCylHighReg = 0;
	pSCIP -> irDriveRegs.bDriveHeadReg = 0xA0 | ((bDriveNum & 1) << 4);
	pSCIP -> irDriveRegs.bCommandReg = bIDCmd;
	pSCIP -> bDriveNumber = bDriveNum;
	pSCIP -> cBufferSize = IDENTIFY_BUFFER_SIZE;
	return ( DeviceIoControl (hPhysicalDriveIOCTL, DFP_RECEIVE_DRIVE_DATA,
		(LPVOID) pSCIP,
		sizeof(SENDCMDINPARAMS) - 1,
		(LPVOID) pSCOP,
		sizeof(SENDCMDOUTPARAMS) + IDENTIFY_BUFFER_SIZE - 1,
		lpcbBytesReturned, NULL) );
}
//
// 取CPU序列号
//
void CHardwareInfo::GetCPUSerial(CString &strSerial)
{
	DWORD   t,m,b;
    __asm
    {
        mov     eax,1  
		cpuid           
		mov     t,eax
		mov     eax,3
		cpuid
		mov     m,edx
		mov     b,ecx
    }
	strSerial.Format("%08X-%08X-%08X",t,m,b);
}
//下面是zhengkejia加      0权限获取硬盘号

char * flipAndCodeBytes (const char * str,
			 int pos,
			 int flip,
			 char * buf)
{
   int i;
   int j = 0;
   int k = 0;

   int nChg = 1;

   buf [0] = '\0';
   if (pos <= 0)
      return buf;

   if ( ! j)
   {
      char p = 0;
      // First try to gather all characters representing hex digits only.
      j = 1;
      k = 0;
      buf[k] = 0;
      for (i = pos; j && str[i] != '\0'; ++i)
      {
	 char c = tolower(str[i]);

	 if (isspace(c))
	    c = '0';
	 ++p;
	 buf[k] <<= 4;

	 if (c >= '0' && c <= '9')
	    buf[k] |= (unsigned char) (c - '0');
	 else if (c >= 'a' && c <= 'f')
	    buf[k] |= (unsigned char) (c - 'a' + 10);
	 else
	 {
	    j = 0;
	    break;
	 }

	 if (p == 2)
	 {
	    if (buf[k] != '\0' && ! isprint(buf[k]))
	    {
	       j = 0;
	       break;
	    }
	    ++k;
	    p = 0;
	    buf[k] = 0;
	 }

      }
   }

   if ( ! j)
   {
      // There are non-digit characters, gather them as is.
      j = 1;
      k = 0;
	  nChg = 0;
      for (i = pos; j && str[i] != '\0'; ++i)
      {
	     char c = str[i];

	     if ( ! isprint(c))
	     {
	        j = 0;
	        break;
	     }

	     buf[k++] = c;
      }
   }

   if ( ! j)
   {
      // The characters are not there or are not printable.
      k = 0;
   }

   buf[k] = '\0';

   if (flip && nChg)
      // Flip adjacent characters
      for (j = 0; j < k; j += 2)
      {
	     char t = buf[j];
	     buf[j] = buf[j + 1];
	     buf[j + 1] = t;
      }

   // Trim any beginning and end space
   i = j = -1;
   for (k = 0; buf[k] != '\0'; ++k)
   {
      if (! isspace(buf[k]))
      {
	     if (i < 0)
	        i = k;
	     j = k;
      }
   }

   if ((i >= 0) && (j >= 0))
   {
      for (k = i; (k <= j) && (buf[k] != '\0'); ++k)
         buf[k - i] = buf[k];
      buf[k - i] = '\0';
   }
   return buf;
}

//#1194 建投 By xuxiaodong, 增加CPU序列号、计算机名以及GUID
BOOL CHardwareInfo::GetGUID(CString &strGUID)
{
	const int nGuidLen = 64;
	char chBuf[nGuidLen];
	ZeroMemory(chBuf, nGuidLen);  
	BOOL bRet = FALSE;
	
	GUID guid;
	CoInitialize(NULL);
	
	if(S_OK == CoCreateGuid(&guid))  
	{  
		_snprintf(chBuf, 64,  
			"{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",  
			guid.Data1,  
			guid.Data2,  
			guid.Data3,  
			guid.Data4[0], guid.Data4[1],  
			guid.Data4[2], guid.Data4[3],  
			guid.Data4[4], guid.Data4[5],  
			guid.Data4[6], guid.Data4[7]);  
		strGUID.Format("%s", chBuf);
		bRet = TRUE;
	}
	else
	{
		strGUID.Format("%s", ERROR_GUID_NAME);
		bRet = FALSE;
	}
	
	CoUninitialize();  
	return bRet;
}

BOOL CHardwareInfo::GetComputerName(CString &strComputerName)
{
	const int nBufferSize = MAX_COMPUTERNAME_LENGTH +1;
	char chBuf[nBufferSize];
	ZeroMemory(chBuf, nBufferSize);
	
	DWORD dwRet = nBufferSize;
	
	BOOL bRet = ::GetComputerName(chBuf, &dwRet);
	
	//bRet = FALSE;
	//如果获取不成功, 或者长度为0, 返回出错信息
	if (!bRet || (dwRet <= 0))
	{
		strComputerName.Format("%s", ERROR_COMPUTER_NAME);
		return FALSE;
	}
	else
	{
		strComputerName.Format("%s", chBuf);
		return TRUE;
	}
}
//#1194

bool CHardwareInfo::ReadPhysicalDriveInNTWithZeroRights (void)
{
	bool done = FALSE;
	int drive = 0;
	HANDLE hPhysicalDriveIOCTL = 0;
	char driveName [256];
	sprintf (driveName, "\\\\.\\PhysicalDrive%d", drive);
	hPhysicalDriveIOCTL = CreateFile (driveName, 0,
		FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
		OPEN_EXISTING, 0, NULL);
	if (hPhysicalDriveIOCTL != INVALID_HANDLE_VALUE)
	{ 
		STORAGE_PROPERTY_QUERY query;
		DWORD cbBytesReturned = 0;
		char buffer [10000];
		memset ((void *) & query, 0, sizeof (query));
		query.PropertyId = StorageDeviceProperty;
		query.QueryType = PropertyStandardQuery;
		
		memset (buffer, 0, sizeof (buffer));
		
		if ( DeviceIoControl (hPhysicalDriveIOCTL, IOCTL_STORAGE_QUERY_PROPERTY,
			& query,
			sizeof (query),
			& buffer,
			sizeof (buffer),
			& cbBytesReturned, NULL) )
		{         
			STORAGE_DEVICE_DESCRIPTOR * descrip = (STORAGE_DEVICE_DESCRIPTOR *) & buffer;
			char serialNumber [1000];
			flipAndCodeBytes (buffer,
				descrip -> SerialNumberOffset,
				1, serialNumber );
			memset(m_szDiskSerialBuffer,0,256);
			if (0 ==m_szDiskSerialBuffer[0] &&
				(isalnum (serialNumber [0]) || isalnum (serialNumber [19])))
			{
				strcpy (m_szDiskSerialBuffer, serialNumber);
				if(m_szDiskSerialBuffer[0]!='\0')
				done = TRUE;
			}
		}
		CloseHandle (hPhysicalDriveIOCTL);
	}
	return done;
}

//zhengkejia加smart获取硬盘序列号
void CHardwareInfo::SPrintIdeInfo (int drive, DWORD diskdata [256])
{
	char serialNumber [1024];
	char modelNumber [1024];
	char revisionNumber [1024];
	char bufferSize [32];
	
	__int64 sectors = 0;
	__int64 bytes = 0;
	
	//  copy the hard drive serial number to the buffer
	SConvertToString (diskdata, 10, 19, serialNumber);
	SConvertToString (diskdata, 27, 46, modelNumber);
	SConvertToString (diskdata, 23, 26, revisionNumber);
	sprintf (bufferSize, "%u", diskdata [21] * 512);
	memset(m_szDiskSerialBuffer,0,256);
	if (0 == m_szDiskSerialBuffer[0] &&
		//  serial number must be alphanumeric
		//  (but there can be leading spaces on IBM drives)
		(isalnum (serialNumber [0]) || isalnum (serialNumber [19])))
	{
		strcpy (m_szDiskSerialBuffer, serialNumber);
	//	strcpy (HardDriveModelNumber, modelNumber);
	}
	
}

char *CHardwareInfo::SConvertToString (DWORD diskdata [256],
					   int firstIndex,
					   int lastIndex,
					   char* buf)
{
	int index = 0;
	int position = 0;
	
	//  each integer has two characters stored in it backwards
	for (index = firstIndex; index <= lastIndex; index++)
	{
		//  get high byte for 1st character
		buf [position++] = (char) (diskdata [index] / 256);
		
		//  get low byte for 2nd character
		buf [position++] = (char) (diskdata [index] % 256);
	}
	
	//  end the string 
	buf[position] = '\0';
	
	//  cut off the trailing blanks
	for (index = position - 1; index > 0 && isspace(buf [index]); index--)
		buf [index] = '\0';	
	return buf;
}

bool CHardwareInfo::ReadPhysicalDriveInNTUsingSmart (void)
{
	bool done = FALSE;
	int drive = 0;
	HANDLE hPhysicalDriveIOCTL = 0;
	char driveName [256];
	
	sprintf (driveName, "\\\\.\\PhysicalDrive%d", drive);
	
	//  Windows NT, Windows 2000, Windows Server 2003, Vista
	hPhysicalDriveIOCTL = CreateFile (driveName,
		GENERIC_READ | GENERIC_WRITE, 
		FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE, 
		NULL, OPEN_EXISTING, 0, NULL);
	if (hPhysicalDriveIOCTL != INVALID_HANDLE_VALUE)
	{
		GETVERSIONINPARAMS GetVersionParams;
		DWORD cbBytesReturned = 0;
		
		// Get the version, etc of PhysicalDrive IOCTL
		memset ((void*) & GetVersionParams, 0, sizeof(GetVersionParams));
		
		if ( ! DeviceIoControl (hPhysicalDriveIOCTL, SMART_GET_VERSION,
			NULL, 
			0,
			&GetVersionParams, sizeof (GETVERSIONINPARAMS),
			&cbBytesReturned, NULL) )
		{         
			
		}
		else
		{
			
			ULONG CommandSize = sizeof(SENDCMDINPARAMS) + IDENTIFY_BUFFER_SIZE;
			PSENDCMDINPARAMS Command = (PSENDCMDINPARAMS) malloc (CommandSize);
            #define ID_CMD          0xEC            // Returns ID sector for ATA
			Command -> irDriveRegs.bCommandReg = ID_CMD;
			DWORD BytesReturned = 0;
			if (  DeviceIoControl (hPhysicalDriveIOCTL, 
				SMART_RCV_DRIVE_DATA, Command, sizeof(SENDCMDINPARAMS),
				Command, CommandSize,
				&BytesReturned, NULL) )
			{
				DWORD diskdata [256];
				USHORT *pIdSector = (USHORT *)
					(PIDENTIFY_DATA) ((PSENDCMDOUTPARAMS) Command) -> bBuffer;
				
				for (int ijk = 0; ijk < 256; ijk++)
					diskdata [ijk] = pIdSector [ijk];
				
				PrintIdeInfo (drive, diskdata);
				done = TRUE;
			}
		
			CloseHandle (hPhysicalDriveIOCTL);
			free (Command);
		}
	}
	
	
	return done;
}


bool CHardwareInfo::GetProcessServerIP(CString& serverIP)
{
	MIB_TCPTABLE_OWNER_PID* tableTCP = NULL; 
	WSADATA   WSAData; 
	HINSTANCE  hLibrary = LoadLibrary( "Iphlpapi.dll "); 
	PGetExtendedTcpTable  pFuncGetTCPTable; 
	pFuncGetTCPTable = (PGetExtendedTcpTable)::GetProcAddress(hLibrary, "GetExtendedTcpTable"); 
	WSAStartup(MAKEWORD(1,1), &WSAData); 
	DWORD   dwSize=0; 	
    DWORD CurrentProcessId = GetCurrentProcessId();
	try
	{
		pFuncGetTCPTable(&tableTCP,&dwSize,FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0);   //函数调用	
		tableTCP = (MIB_TCPTABLE_OWNER_PID*)new BYTE[dwSize];
		pFuncGetTCPTable(tableTCP,&dwSize, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0); 
	}
	catch(...)
	{
		return false;
		
	}
	for(int j = 0; j<tableTCP->dwNumEntries; j++)
	{
		DWORD TcpId = TcpId = tableTCP->table[j].dwOwningPid;
		
		if(TcpId == CurrentProcessId)
		{
			serverIP = inet_ntoa(*(in_addr*)&tableTCP->table[j].dwRemoteAddr);//远程IP
			return true;
		}
	}
	return false;
}




