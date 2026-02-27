#ifndef _GETMACLIB_H
#define _GETMACLIB_H

//网卡类型
#define MAC_MASK		0x000000FF

#define MAC_PCI			0x00000001 //物理网卡PCI
#define MAC_USB			0x00000002 //可移动物理网卡USB
#define MAC_PCMCIA		0x00000004 //可移动物理网卡PCMCIA
#define MAC_VIRTUAL		0x00000008 //虚拟网卡
#define MAC_WIRE		0x00000010 //有线
#define MAC_WIRELESS	0x00000020 //无线

extern "C"
{
	/*函数GetMacAddrBuf说明：
	获取MAC地址，并放入到连续的缓冲区里面，6个字节为一个MAC地址中间没有分隔符

	参数说明：
		BYTE* pBuffReturn	存放MAC地址信息的缓冲区指针，如果传入NULL，将返回失败，由lResult带回需要的缓冲大小
		
		  long lBuffSize		存放MAC地址信息的缓冲区大小
		  
			long &lResult		返回写入缓冲区的大小
			
			  DWORD dwType		获取网卡的类型，默认是PCI网卡	
			  
				返回：TRUE 表示成功
	*/
	BOOL GetMacAddrBuf(BYTE* pBuffReturn,long lBuffSize,long &lResult,DWORD dwType=MAC_PCI);
	
	/*函数GetHardwareInfoBuffer说明：
	获取MAC地址及硬盘序列号，并放入到连续的缓冲区里面，
	 ___________________________________________________________________
	|1Byte|   MAC1   |    MAC2   |1Byte| 硬盘序列号1 |0x00| 硬盘序列号2 |
    |_____|__________|___________|_____|_____________|____|_____________|
	返回数据结构说明：
	1.第一个字节是表示Mac地址信息的长度
	2.MAC地址信息每6个字节一组，总共的长度由前面的第一个字节描述
	3.MAC地址信息后的一个字节表示后面硬盘信息的长度
	4.硬盘信息是一组字符串，多个硬盘之间用0x00隔开，总长度包括0x00

	参数说明：
		BYTE* pBuffReturn	存放MAC地址信息及硬盘序列号的缓冲区指针，如果传入NULL，将返回失败，由lResult带回需要的缓冲大小
		
		  long lBuffSize		存放MAC地址信息及硬盘序列号的缓冲区大小
		  
			long &lResult		返回写入缓冲区的大小
			
			  DWORD dwType		获取网卡的类型，默认是PCI网卡	
			  
				返回：TRUE 表示成功
	*/
	BOOL GetHardwareInfoBuffer(BYTE* pBuffReturn,long lBuffSize,long &lResult,DWORD dwType=MAC_PCI);

	/*函数GetMacAddr说明：
		以字符串的形式返回MAC地址，多个之间以分号隔开，如00-1C-C0-C0-91-05;00-1C-C1-C0-92-05

		参数说明：
			CString &strMacList 存放MAC地址的CString对象
			DWORD dwType  	获取网卡的类型，默认是PCI网卡
			int nEncrypt    返回的信息是否加密，默认是不加密，如果为1则会采用Base64加密后返回
	*/
	int GetMacAddr(CString &strMacList,DWORD dwType=MAC_PCI,int nEncrypt=0,CString sIp = "");

	//通过连接的远程地址获取本地IP

	BOOL GetLocalIpFromServerIp(CString sServerIp, CString& strLocalIp);
}

#endif