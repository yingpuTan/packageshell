//memfile.cpp  -- data struct for memory file management
#include "stdafx.h"
#include "memfile.h"

#define MAX_FILES			16			// 同时打开的文件个数 （MEM，MAP）      
#define MAX_BUFFER_SIZE		0x100000	// 缓冲区最大字节数
#define MIN_BUFFER_SIZE		0x008000	// 缓冲区最小字节数

//内存缓冲区数据结构
struct FileBuffer
{
	DWORD	m_dwFilePosition;
	DWORD	m_dwBuferLength;
	char	m_pData[1];
};

//已打开文件数据结构
struct FileOpenedData
{
	char			m_strFileName[256];  //文件名
	HANDLE			m_hHandle;   //MEM：缓冲区句柄		MAP：不用
	DWORD			m_dwLength;  //MEM：缓冲区长度		MAP：映射文件长度
	WORD volatile	m_wLockMode; //MEM：读写加锁标志	MAP：强制关闭标志
	WORD volatile	m_wUsers;    //已打开的文件个数

	FileOpenedData()
	{
		memset(this, 0, sizeof(FileOpendData));
		m_wLockMode = FALSE;
	}
};

#if defined(WIN32)
CMemoryFile*	pOpenedFile[MAx_FILES];
int nCurMapOpened = 0;
#endif

FileOpenedData  fodData[MAX_FILES];
int	nCurOpened = 0;
FileOpenedData* FindOpenedFile(const char* fileName)
{
	for(int i = 0; i < nCurOpened; i++)
	{
		if(_stricmp(fodData[i].m_strFileName, fileName) == 0)
		{
			return &fodData[i];
		}
	}
	return NULL;
}

CMemoryFile::CMemoryFile()
{
	m_pBuffer = NULL;
	m_hHandle = NULL;
	m_dwLength = 0;
	m_dwCurPos = 0;
	m_dwOpenMode = MF_DISK;
}

CMemoryFile::~CMemoryFile()
{
}

BOOL CMemoryFile::Open(const char* fileName, DWORD dwOpenMode, DWORD dwFileLength)
{
	Close();
	m_dwOpenMode = MF_DISK;
	if(_access(fileName, 0) != 0)
	{
		if((dwOpenMode & MF_OPEN_ONLY) || !(dwOpenMode & MF_WRITE))
		{
			return FALSE;
		}
#if defined(WIN16)
		HFILE hFile = _lcreat(fileName, 0);
		if(hFile == HFILE_ERROR)
		{
			return FALSE;
		}
		_lclose(hFile);
#endif //WIN16
#if defined(WIN32)
		HANDLE hFile = CreateFile(fileName, GENERIC_READ | GENERIC_WRITE,
						FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CREATE_NEW,
						FILE_ATTRIBUTE_NORMAL, NULL);
		if(hFile == INVALID_HANDLE_VALUE)
		{
			return FALSE;
		}
		CloseHandle(hFile);
#endif  //WIN32
	}
#if defined(WIN16)
	int nOpenMode = 0;
	if((dwOpenMode & MF_WRITE) && (dwOpenMode & MF_READ))
	{
		nOpenMode = OF_READWRITE;
	}
	else if(dwOpenMode & MF_WRITE)
	{
		nOpenMode = OF_WRITE;
	}
	else if(dwOpenMode & MF_READ)
	{
		nOpenMode = OF_READ;
	}
	else
	{
		return FALSE;
	}
	m_hFile = (HHANDLE)_lopen(fileName, nOpenMode | OF_SHARE_DENY_NONE);
	if(m_hFile == HFILE_ERROR)
	{
		return FALSE;
	}
#endif //WIN16
#if defined(WIN32)
	DWORD dwOpenMode = 0;
	DWORD dwAccessMode = 0;
	DOWRD dwProtect = 0;
	if((dwOpenMode & MF_WRITE) && (dwOpenMode & MF_READ))
	{
		dwOpenMode   = GENERIC_READ | GENERIC_WRITE;
		dwAccessMode = FILE_MAP_ALL_ACCESS;
		dwProtect    = PAGE_READWRITE;
	}
	else if(dwOpenMode & MF_WRITE)
	{
		dwOpenMode   = GENERIC_WRITE;
		dwAccessMode = FILE_MAP_WRITE;
		dwProtect    = PAGE_READWRITE;
	}
	else if(dwOpenMode & MF_READ)
	{
		dwOpenMode   = GENERIC_READ;
		dwAccessMode = FILE_MAP_READ;
		dwProtect    = PAGE_READONLY;
	}
	else
	{
		return FALSE;
	}
	m_hFile = CreateFile(fileName, dwOpenMode, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, 
						OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if(m_hFile == HFILE_ERROR)
	{
		return FALSE;
	}
#endif  //WIN32
	if((dwOpenMode & 0xFF) == MF_MEMORY)
	{
		FileOpenedData* pfoData = FindOpenedFile(fileName);
		if(pfoData == NULL)
		{
			DWORD dwLen = dwFileLength > 0 ? dwFileLength : GetLength();
			if((dwLen <= 0) || (nCurOpened >= MAX_FILES))
			{
				Close();
				return FALSE;
			}
			dwLen += (sizeof(FileBuffer) - sizeof(char));
			BOOL bFullBuffer = TRUE;
			if(dwLen > MAX_BUFFER_SIZE)
			{
				dwLen = MAX_BUFFER_SIZE;
				bFullBuffer = FALSE;
			}
			HGLOBAL hBuffer = NULL;
			DWORD dwRealLen = dwLen; 
			do
			{
				hBuffer = GlobalAlloc(GHND, dwRealLen);
				if(hBuffer != NULL)
				{
					break;
				}
				dwRealLen /= 2;
			}while(dwRealLen >= MIN_BUFFER_SIZE);
			if(hBuffer == NULL)
			{
				dwOpenMode &= 0xFFFFFF00;
				dwOpenMode |= MF_DISK;
			}
			else
			{
				if(dwRealLen != dwLen)
				{
					bFullBuffer = FALSE;
				}
				FileBuffer _huge* pfBuffer = (FileBuffer _huge*)GlobalLock(hBuffer);
				if(bFullBuffer)
				{
					pfBuffer->m_dwFilePosition = 0;
					pfBuffer->m_dwBufferLength = dwRealLen - (sizeof(FileBuffer) - sizeof(char));
					_hread((HFILE)m_hHandle, pfBuffer, pfBuffer->m_dwBufferLength);
				}
				GlobalUnLock(hBuffer);
			
				strcpy(fodData[nCurOpened].m_strFileName, fileName);
				fodData[nCurOpened].m_hHandle    = hBuffer;
				fodData[nCurOpened].m_dwLength   = dwRealLen;
				fodData[nCurOpened].m_wLockMode  = FALSE;
				fodData[nCurOpened].m_wUsers     = 1;
				nCurOpened++;			
			}
		} 
		else
		{
			pfoData->m_wUsers++;
		}
	}
#if defined(WIN32)
	else if((dwOpenMode & 0xFF) == MF_MAPFILE)
	{
		m_hMapHandle = OpenFileMapping(dwAccessMode, FALSE, fileName);
		if(m_hMapHandle == NULL)
		{
			CloseHandle(m_hFile);
			m_hFile = CreateFile(fileName, dwOpenMode, 0, NULL, 
						OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
			if(m_hFile == HFILE_ERROR)
			{
				return FALSE;
			}
			m_hMapHandle = CreateFileMapping(m_hFile, NULL,
							dwProtect, 0 , dwFileLength, fileName);
		}
	}
#endif  //WIN32
	m_dwOpenMode = dwOpenMode;

}

			HGLOBAL hBuffer = GlobalAlloc(GHND, dwFileLength);
			if(hBuffer == NULL)
			{
				Close();
				return FALSE;
			}
			void _huge* pBuffer = (void _huge*)GlobalLock(hBuffer);
			
			while(pfoData->m_wLockMode);
			pfoData->m_wLockMode = TRUE;
			
			void _huge* pOldBuffer = (void _huge*)GlobalLock(pfoData->m_hHandle);
			hmemcpy(pBuffer, pOldBuffer, pfoData->m_dwLength);
			GlobalUnLock(hBuffer);
			GlobalUnLock(pfoData->m_hHandle);
			GlobalFree(pfoData->m_hHandle);
			pfoData->m_hHandle    = hBuffer;			
			pfoData->m_dwLength   = dwFileLength;
			
			pfoData->m_wLockMode = FALSE;
		}
		m_pBuffer = (void _huge*)pfoData;
		m_dwLength = pfoData->m_dwLength;
		_lclose(m_hHandle);
		m_hHandle = NULL;

	
DWORD CMemoryFile::Read(void _huge* pBuffer, DWORD dwLength)
{
#if defined(WIN16)
	if(m_dwOpenMode == MF_DISK)
	{
		if(m_hHandle == NULL)
		{
			return 0;
		}
		return _hread((HFILE)m_hHandle, pBuffer, dwLength);
	}
	else if(m_dwOpenMode == MF_MEMORY)
	{
		if(m_pBuffer == NULL)
		{
			return 0;
		}
		FileOpenedData* pfoData = (FileOpenedData*)m_pBuffer;
		while(pfoData->m_wLockMode);
		pfoData->m_wLockMode = TRUE;
			
		char _huge* pFileBuffer = (char _huge*)GlobalLock(pfoData->m_hHandle);
		DWORD dwLen = min(dwLength, GetLength() - m_dwCurPos);
		hmemcpy(pBuffer, pFileBuffer + m_dwCurPos, dwLen);
		m_dwCurPos += dwLen;
		GlobalUnLock(pfoData->m_hHandle);
		
		pfoData->m_wLockMode = FALSE;
		return dwLen;
	}
#endif //WIN16


#if defined(WIN32)
#endif  //WIN32
}

DWORD CMemoryFile::Write(void _huge* pBuffer, DWORD dwLength)
{
}

DWORD CMemoryFile::Seek(DWORD dwOffset, WORD wMode)
{
	_llseek
}

DWORD CMemoryFile::GetLength() 
{ 
	DWORD dwCur = Seek(0L, MF_SEEK_CUR);
	m_dwLength  = Seek(0L, MF_SEEK_END);
	Seek(dwCur, MF_SEEK_SET);
	
	return m_dwLength; 
}

void CMemoryFile::Close()
{
}
