// ProcessMemFinder.cpp: implementation of the CProcessMemFinder class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ProcessMemFinder.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// 内存搜索
// pMemory 搜索的目标空间
// nMemorySize 搜索的目标大小
// pFind   进行匹配的内存
// nFindSize 进行匹配的内存长度
__inline PBYTE Memsearch(const PBYTE pMemory,int nMemorySize,const PBYTE pFind,int nFindSize)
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
/*================================================================
 函数描述:  缺省构造函数
				
 输入参数:		 

 返回值:     

 创建信息:	2004年4月29日 15:10 By ZhangYuBo  
=================================================================*/
CProcessMemFinder::CProcessMemFinder()
{
	m_hProcess = NULL;
}
/*================================================================
 函数描述: 重载构造函数
				
 输入参数: hProcess 为目标进程的句柄	 

 返回值:     

 创建信息:	2004年4月29日 15:10 By ZhangYuBo  
=================================================================*/
CProcessMemFinder::CProcessMemFinder(HANDLE hProcess)
{
	m_hProcess = NULL;
	Init(hProcess);
}
/*================================================================
 函数描述: 缺省析构函数
				
 输入参数:		 

 返回值:     

 创建信息:	2004年4月29日 15:13 By ZhangYuBo  
=================================================================*/
CProcessMemFinder::~CProcessMemFinder()
{

}

/*================================================================
 函数描述:	设置进程句柄以及其他初始化工作
				
 输入参数:	 hProcess 为目标进程的句柄	 

 返回值:     

 创建信息:	2004年4月29日 15:14 By ZhangYuBo  
=================================================================*/
void CProcessMemFinder::Init(HANDLE hProcess)
{
	m_hProcess = hProcess;	
}

/*================================================================
 函数描述:	查找指定内容在进程中的位置
				
 输入参数:	pFindContext	为需要找的指定内容数组
			nFindSize		数组的大小
			pStartPos		开始查找的地址,缺省是从进程的基地址开始找
	
 返回值:     

 创建信息:	2004年4月29日 15:14 By ZhangYuBo  
=================================================================*/
#define  PAGE_SIZE 0x1000	// 按页读内存的大小
PBYTE CProcessMemFinder::Find(const PBYTE pFindContext, int nFindSize,PBYTE pStartPos,PBYTE pEndPos)
{
	if(m_hProcess == NULL || pFindContext == NULL || nFindSize == 0 || pStartPos == NULL||pEndPos == NULL)
		return NULL;

	PBYTE pFoundAddr = NULL;
	BYTE bufPage[PAGE_SIZE] = {0};
	// 按页对齐的方式进行读取
	pStartPos = (PBYTE)((DWORD)pStartPos & 0xFFFFF000);
	DWORD dwReturn;
#ifdef _OUTPUTDEBUGSTRING
	{
		CString strMsg;
		strMsg.Format(_T("StartPos: 0x%X, EndPos: 0x%X\r\n"), (long)pStartPos, (long)pEndPos);
		OutputDebugString(strMsg);
	}
#endif
	while(pStartPos < pEndPos) 
	{
		if(ReadProcessMemory(m_hProcess,pStartPos,bufPage,PAGE_SIZE,&dwReturn))
		{
#ifdef _OUTPUTDEBUGSTRING
			OutputDebugString("ReadProcessMemory() Success!\r\n");
#endif
			pFoundAddr = Memsearch(bufPage,PAGE_SIZE,pFindContext,nFindSize);
			if(pFoundAddr)
			{
				pFoundAddr = pStartPos + (pFoundAddr - bufPage);
				break;
			}
		}
#ifdef _OUTPUTDEBUGSTRING
		else
		{
			CString strMsg;
			strMsg.Format(_T("ReadProcessMemory() Failed! At position:%d\r\n"), (long)pStartPos);
			OutputDebugString(strMsg);
		}
#endif
		pStartPos += PAGE_SIZE;
	}
	return pFoundAddr;
}

