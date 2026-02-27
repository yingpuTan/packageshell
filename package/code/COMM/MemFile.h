//memfile.h  -- data struct for memory file management
//本接口支持三种形式的文件
//1、DISK：纯磁盘文件（WIN16、WIN32）
//2、MEM： 带内存缓冲的磁盘文件（WIN16、WIN32）
//   2.1  内存缓冲区最大1024K，最小32K。
//   2.2  当文件长度小于最大缓冲区时，文件全部缓冲。
//   2.3  当内存不足以分配最小缓冲区时，则使用纯磁盘文件。
//   2.4  不能实现多个进程共享文件。
//   2.5  适用于小内存或WIN16系统。
//3、MAP： 内存映象文件（WIN32）
//   3.1  实现多个进程共享文件。
//   3.2  文件长度固定。
//   3.3  适用于大内存系统。

#if defined(WIN16) || defined(WIN32)

#ifndef INC_MEMFILE_H
#define INC_MEMFILE_H

//打开方式
//打开时一定要指定长度

#define MF_OPEN_ONLY	0x80000000	//文件不存在时，打开失败。

#define MF_READ			0x00000100				//只读，文件不存在时，打开失败。
#define MF_WRITE		0x00000200				//只写。
#define MF_EMPTY		0x00000400				//清空文件内容，文件长度设为零或指定的长度。
#define MF_READWRITE	MF_READ | MF_WRITE		//读写。

#define MF_DISK			0x00000001		//纯磁盘文件
#define MF_MEMORY		0x00000002		//带内存缓冲的磁盘文件
#if defined(WIN32)
#define MF_MAPFILE		0x00000003		//内存映象文件
#define _huge
#endif //WIN32

//文件指针移动方式
#define MF_SEEK_SET		0		//文件头
#define MF_SEEK_CUR		1		//当前位置
#define MF_SEEK_END		2		//文件尾

class CMemoryFile : public CObject
{
public:
	CMemoryFile();
	~CMemoryFile(); 

	BOOL	Open(const char* fileName, DWORD dwOpenMode = MF_DISK | MF_READWRITE, DWORD dwFileLength = 0);
	DWORD	Read(void _huge* pBuffer, DWORD dwLength);
	DWORD	Write(void _huge* pBuffer, DWORD dwLength);
	DWORD	Seek(DWORD dwOffset, WORD wMode);
	void	Close();
	void	ForceClose();

	BOOL	SetLength(DWORD dwLength);
	DWORD	GetLength();
	DWORD	GetCurPos();

protected:
	BOOL	Lock();
	BOOL	UnLock();
	BOOL	ReOpen();
protected:
	FileOpenedData*		m_pOpenedData;	// DISK：不用 NULL		MEM：已打开文件数据结构指针
										// MAP：已打开文件数据结构指针
	HANDLE				m_hFile;		// 文件句柄
	DWORD				m_dwOpenMode;	// 打开方式

#if defined(WIN32)	//MAP方式专用
	DWORD		m_dwCurPos;
	
	HANDLE		m_hMapHandle;
	char*		m_pMapBuffer;
	HANDLE		m_hMapEvent;

	HANDLE		m_hCommHandle;
	HANDLE		m_hCommEvent;

#endif //WIN32
};

#endif //inc_memfile_h
#endif //defined(win16) || defined(win32)
