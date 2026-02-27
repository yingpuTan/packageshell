// HardwareInfo.h: interface for the CHardwareInfo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HARDWAREINFO_H__C8CB595F_BCB7_40A0_99D6_B79A1568E3D8__INCLUDED_)
#define AFX_HARDWAREINFO_H__C8CB595F_BCB7_40A0_99D6_B79A1568E3D8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <lm.h>
#include "Nb30.h"
#pragma comment(lib, "Netapi32.lib")
//add by lijinghui<68335>客户端取当前正在联网的MAC地址
#include <WINSOCK.H>

#define MALLOC(x) HeapAlloc(GetProcessHeap(), 0, (x))  
#define FREE(x) HeapFree(GetProcessHeap(), 0, (x))  
//end by lijinghui
// 下面的结构有一些是在NTDDK中定义的，如果有人因为安装了
// NTDDK而导致类型重定义的话，请将NTDDK的头文件调整一下
//
#pragma pack(1)
//  IOCTL commands
#define  DFP_GET_VERSION          0x00074080
#define  DFP_SEND_DRIVE_COMMAND   0x0007c084
#define  DFP_RECEIVE_DRIVE_DATA   0x0007c088

#define READ_ATTRIBUTE_BUFFER_SIZE  512
#define IDENTIFY_BUFFER_SIZE        512
#define READ_THRESHOLD_BUFFER_SIZE  512

#define  FILE_DEVICE_SCSI              0x0000001b
#define  IOCTL_SCSI_MINIPORT_IDENTIFY  ((FILE_DEVICE_SCSI << 16) + 0x0501)
#define  IOCTL_SCSI_MINIPORT 0x0004D008 

#define  SENDIDLENGTH  sizeof (SENDCMDOUTPARAMS) + IDENTIFY_BUFFER_SIZE

//网卡类型
#define MAC_MASK		0x000000FF

#define MAC_PCI			0x00000001 //物理网卡PCI
#define MAC_USB			0x00000002 //可移动物理网卡USB
#define MAC_PCMCIA		0x00000004 //可移动物理网卡PCMCIA
#define MAC_VIRTUAL		0x00000008 //虚拟网卡
#define MAC_WIRE		0x00000010 //有线
#define MAC_WIRELESS	0x00000020 //无线

//下面是zhengkejia加的
//是在0权限获处硬盘序列号时需要用到的一些结构

#define MACINFO_CPU 1
#define MACINFO_CPUID 2
#define MACINFO_MAC 3
#define MACINFO_HDD 4



typedef   enum   _STORAGE_BUS_TYPE   { 
	BusTypeUnknown   =   0x00, 
        BusTypeScsi, 
        BusTypeAtapi, 
        BusTypeAta, 
        BusType1394, 
        BusTypeSsa, 
        BusTypeFibre, 
        BusTypeUsb, 
        BusTypeRAID, 
        BusTypeMaxReserved   =   0x7F 
}   STORAGE_BUS_TYPE,   *PSTORAGE_BUS_TYPE; 
#pragma pack(4)
typedef enum _STORAGE_QUERY_TYPE {
    PropertyStandardQuery = 0,          // Retrieves the descriptor
    PropertyExistsQuery,                // Used to test whether the descriptor is supported
    PropertyMaskQuery,                  // Used to retrieve a mask of writeable fields in the descriptor
    PropertyQueryMaxDefined     // use to validate the value
} STORAGE_QUERY_TYPE, *PSTORAGE_QUERY_TYPE;
typedef enum _STORAGE_PROPERTY_ID {
    StorageDeviceProperty = 0,
    StorageAdapterProperty
} STORAGE_PROPERTY_ID, *PSTORAGE_PROPERTY_ID;
typedef struct _STORAGE_PROPERTY_QUERY {
    STORAGE_PROPERTY_ID PropertyId;
    STORAGE_QUERY_TYPE QueryType;
    UCHAR AdditionalParameters[1];
} STORAGE_PROPERTY_QUERY, *PSTORAGE_PROPERTY_QUERY;
#define IOCTL_STORAGE_QUERY_PROPERTY   CTL_CODE(IOCTL_STORAGE_BASE, 0x0500, METHOD_BUFFERED, FILE_ANY_ACCESS)
#pragma pack(4)
typedef struct _STORAGE_DEVICE_DESCRIPTOR {
    ULONG Version;
    ULONG Size;
    UCHAR DeviceType;
    UCHAR DeviceTypeModifier;
    BOOLEAN RemovableMedia;
    BOOLEAN CommandQueueing;
    ULONG VendorIdOffset;
    ULONG ProductIdOffset;
    ULONG ProductRevisionOffset;
    ULONG SerialNumberOffset;
    STORAGE_BUS_TYPE BusType;
    ULONG RawPropertiesLength;
    UCHAR RawDeviceProperties[1];
} STORAGE_DEVICE_DESCRIPTOR, *PSTORAGE_DEVICE_DESCRIPTOR;
char * flipAndCodeBytes (const char * str,int pos,int flip,char * buf);

//zhengkejia新加(上)2011 4.13 结束

typedef struct _GETVERSIONOUTPARAMS
{
	BYTE bVersion;      
	BYTE bRevision;   
	BYTE bReserved;    
	BYTE bIDEDeviceMap; 
	DWORD fCapabilities; 
	DWORD dwReserved[4]; 
} GETVERSIONOUTPARAMS, *PGETVERSIONOUTPARAMS, *LPGETVERSIONOUTPARAMS;

 
#define  CAP_IDE_ID_FUNCTION             1  
#define  CAP_IDE_ATAPI_ID                2  
#define  CAP_IDE_EXECUTE_SMART_FUNCTION  4 
typedef struct _IDEREGS
{
   BYTE bFeaturesReg;       
   BYTE bSectorCountReg;    
   BYTE bSectorNumberReg;   
   BYTE bCylLowReg;         
   BYTE bCylHighReg;        
   BYTE bDriveHeadReg;      
   BYTE bCommandReg;        
   BYTE bReserved;          
} IDEREGS, *PIDEREGS, *LPIDEREGS;

typedef struct _SENDCMDINPARAMS
{
   DWORD     cBufferSize;   
   IDEREGS   irDriveRegs;   
   BYTE bDriveNumber;       
                            
   BYTE bReserved[3];       
   DWORD     dwReserved[4]; 
   BYTE      bBuffer[1];    
} SENDCMDINPARAMS, *PSENDCMDINPARAMS, *LPSENDCMDINPARAMS;


#define  IDE_ATAPI_IDENTIFY  0xA1  
#define  IDE_ATA_IDENTIFY    0xEC  

typedef struct _DRIVERSTATUS
{
   BYTE  bDriverError;  
   BYTE  bIDEStatus;    
                        
   BYTE  bReserved[2];  
   DWORD  dwReserved[2];
} DRIVERSTATUS, *PDRIVERSTATUS, *LPDRIVERSTATUS;

typedef struct _SENDCMDOUTPARAMS
{
   DWORD         cBufferSize;   
   DRIVERSTATUS  DriverStatus;  
   BYTE          bBuffer[1];                                
} SENDCMDOUTPARAMS, *PSENDCMDOUTPARAMS, *LPSENDCMDOUTPARAMS;

typedef struct _IDSECTOR
{
   USHORT  wGenConfig;
   USHORT  wNumCyls;
   USHORT  wReserved;
   USHORT  wNumHeads;
   USHORT  wBytesPerTrack;
   USHORT  wBytesPerSector;
   USHORT  wSectorsPerTrack;
   USHORT  wVendorUnique[3];
   CHAR    sSerialNumber[20];
   USHORT  wBufferType;
   USHORT  wBufferSize;
   USHORT  wECCSize;
   CHAR    sFirmwareRev[8];
   CHAR    sModelNumber[40];
   USHORT  wMoreVendorUnique;
   USHORT  wDoubleWordIO;
   USHORT  wCapabilities;
   USHORT  wReserved1;
   USHORT  wPIOTiming;
   USHORT  wDMATiming;
   USHORT  wBS;
   USHORT  wNumCurrentCyls;
   USHORT  wNumCurrentHeads;
   USHORT  wNumCurrentSectorsPerTrack;
   ULONG   ulCurrentSectorCapacity;
   USHORT  wMultSectorStuff;
   ULONG   ulTotalAddressableSectors;
   USHORT  wSingleWordDMA;
   USHORT  wMultiWordDMA;
   BYTE    bReserved[128];
} IDSECTOR, *PIDSECTOR;
//zhengkejia加smart工能，在2003平台上只能超级权根才能获得硬盘序列号（这此暂时不知道有多大用处）
typedef struct _GETVERSIONINPARAMS {
	UCHAR    bVersion;               // Binary driver version.
	UCHAR    bRevision;              // Binary driver revision.
	UCHAR    bReserved;              // Not used.
	UCHAR    bIDEDeviceMap;          // Bit map of IDE devices.
	ULONG   fCapabilities;          // Bit mask of driver capabilities.
	ULONG   dwReserved[4];          // For future use.
} GETVERSIONINPARAMS, *PGETVERSIONINPARAMS, *LPGETVERSIONINPARAMS;

#pragma pack(1)
typedef struct _IDENTIFY_DATA {
    USHORT GeneralConfiguration;            // 00 00
    USHORT NumberOfCylinders;               // 02  1
    USHORT Reserved1;                       // 04  2
    USHORT NumberOfHeads;                   // 06  3
    USHORT UnformattedBytesPerTrack;        // 08  4
    USHORT UnformattedBytesPerSector;       // 0A  5
    USHORT SectorsPerTrack;                 // 0C  6
    USHORT VendorUnique1[3];                // 0E  7-9
    USHORT SerialNumber[10];                // 14  10-19
    USHORT BufferType;                      // 28  20
    USHORT BufferSectorSize;                // 2A  21
    USHORT NumberOfEccBytes;                // 2C  22
    USHORT FirmwareRevision[4];             // 2E  23-26
    USHORT ModelNumber[20];                 // 36  27-46
    UCHAR  MaximumBlockTransfer;            // 5E  47
    UCHAR  VendorUnique2;                   // 5F
    USHORT DoubleWordIo;                    // 60  48
    USHORT Capabilities;                    // 62  49
    USHORT Reserved2;                       // 64  50
    UCHAR  VendorUnique3;                   // 66  51
    UCHAR  PioCycleTimingMode;              // 67
    UCHAR  VendorUnique4;                   // 68  52
    UCHAR  DmaCycleTimingMode;              // 69
    USHORT TranslationFieldsValid:1;        // 6A  53
    USHORT Reserved3:15;
    USHORT NumberOfCurrentCylinders;        // 6C  54
    USHORT NumberOfCurrentHeads;            // 6E  55
    USHORT CurrentSectorsPerTrack;          // 70  56
    ULONG  CurrentSectorCapacity;           // 72  57-58
    USHORT CurrentMultiSectorSetting;       //     59
    ULONG  UserAddressableSectors;          //     60-61
    USHORT SingleWordDMASupport : 8;        //     62
    USHORT SingleWordDMAActive : 8;
    USHORT MultiWordDMASupport : 8;         //     63
    USHORT MultiWordDMAActive : 8;
    USHORT AdvancedPIOModes : 8;            //     64
    USHORT Reserved4 : 8;
    USHORT MinimumMWXferCycleTime;          //     65
    USHORT RecommendedMWXferCycleTime;      //     66
    USHORT MinimumPIOCycleTime;             //     67
    USHORT MinimumPIOCycleTimeIORDY;        //     68
    USHORT Reserved5[2];                    //     69-70
    USHORT ReleaseTimeOverlapped;           //     71
    USHORT ReleaseTimeServiceCommand;       //     72
    USHORT MajorRevision;                   //     73
    USHORT MinorRevision;                   //     74
    USHORT Reserved6[50];                   //     75-126
    USHORT SpecialFunctionsEnabled;         //     127
    USHORT Reserved7[128];                  //     128-255
} IDENTIFY_DATA, *PIDENTIFY_DATA;

void PrintIdeInfo (int drive, DWORD diskdata [256]);
BOOL DoIDENTIFY (HANDLE, PSENDCMDINPARAMS, PSENDCMDOUTPARAMS, BYTE, BYTE,
                 PDWORD);

#define  IDENTIFY_BUFFER_SIZE  512
#define SMART_RCV_DRIVE_DATA            CTL_CODE(IOCTL_DISK_BASE, 0x0022, METHOD_BUFFERED, FILE_READ_ACCESS | FILE_WRITE_ACCESS)
#define SMART_GET_VERSION               CTL_CODE(IOCTL_DISK_BASE, 0x0020, METHOD_BUFFERED, FILE_READ_ACCESS)

/////////////////////////////////////////////////////以上zhengkejia（加）

typedef struct _SRB_IO_CONTROL
{
   ULONG HeaderLength;
   UCHAR Signature[8];
   ULONG Timeout;
   ULONG ControlCode;
   ULONG ReturnCode;
   ULONG Length;
} SRB_IO_CONTROL, *PSRB_IO_CONTROL;

typedef struct _ASTAT_
{
	ADAPTER_STATUS adapt;
	NAME_BUFFER    NameBuff[30];
} ASTAT, * PASTAT;

typedef struct _UNICODE_STRING
{
	USHORT Length;
	USHORT MaximumLength;
	PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

typedef struct _OBJECT_ATTRIBUTES
{
	ULONG Length;
	HANDLE RootDirectory;
	PUNICODE_STRING ObjectName;
	ULONG Attributes;
	PVOID SecurityDescriptor;
	PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

typedef LONG	NTSTATUS;

typedef enum _SECTION_INHERIT
{
	ViewShare = 1,
	ViewUnmap = 2
} SECTION_INHERIT, *PSECTION_INHERIT;

#define InitializeObjectAttributes( p, n, a, r, s ) { \
	(p)->Length = sizeof( OBJECT_ATTRIBUTES ); \
	(p)->RootDirectory = r; \
	(p)->Attributes = a; \
	(p)->ObjectName = n; \
	(p)->SecurityDescriptor = s; \
	(p)->SecurityQualityOfService = NULL; \
}

typedef NTSTATUS (WINAPI *OpenSectionProc)(
											PHANDLE SectionHandle, 
											DWORD DesiredAccess, 
											POBJECT_ATTRIBUTES ObjectAttributes
											);

typedef NTSTATUS (WINAPI *MapViewOfSectionProc)(
											 HANDLE SectionHandle,
											 HANDLE ProcessHandle,
											 PVOID *BaseAddress,
											 ULONG ZeroBits,
											 ULONG CommitSize,
											 PLARGE_INTEGER SectionOffset,
											 PULONG ViewSize,
											 SECTION_INHERIT InheritDisposition,
											 ULONG AllocationType,
											 ULONG Protect
											 );

typedef NTSTATUS (WINAPI *UnmapViewOfSectionProc)(
													HANDLE ProcessHandle, 
													PVOID BaseAddress
  												);

typedef VOID (WINAPI *InitUnicodeStringProc)(
												IN OUT PUNICODE_STRING DestinationString,
												IN PCWSTR SourceString
											);


// 用于上下文联络的结构
typedef struct _PMCTXNT
{
	HMODULE hNtdll;
	HANDLE hMemory;
	PVOID pBuffer;
	DWORD dwAddr;
	DWORD dwLength;
	OpenSectionProc OpenSection;
	MapViewOfSectionProc MapViewOfSection;
	UnmapViewOfSectionProc UnmapViewOfSection;
	InitUnicodeStringProc InitUnicodeString;
	SYSTEM_INFO SystemInfo;
} PMCTXNT, *PPMCTXNT;

struct GDT_DESCRIPTOR
{
	WORD Limit_0_15;
	WORD Base_0_15;
	BYTE Base_16_23;
	BYTE Type         : 4;
	BYTE System       : 1;
	BYTE DPL          : 2;
	BYTE Present      : 1;
	BYTE Limit_16_19  : 4;
	BYTE Available    : 1;
	BYTE Reserved     : 1;
	BYTE D_B          : 1;
	BYTE Granularity  : 1;
	BYTE Base_24_31;
};

struct CALLGATE_DESCRIPTOR
{
	WORD Offset_0_15;
	WORD Selector;
	WORD ParamCount   : 5;
	WORD Unused       : 3;
	WORD Type         : 4;
	WORD System       : 1;
	WORD DPL          : 2;
	WORD Present      : 1;
	WORD Offset_16_31;
};

struct GDTR
{
	WORD wGDTLimit;
	DWORD dwGDTBase;
};

// LDT结构
typedef struct _LDT {
	WORD  Offset;
} LDT, *PLDT;

// 用于上下文联络的结构
typedef struct _PMCTX9X
{
	PVOID pBuffer;
	DWORD dwAddr;
	DWORD dwLength;
	WORD wSelector;
	GDT_DESCRIPTOR* pLdtEntry;
	SYSTEM_INFO SystemInfo;
} PMCTX9X, *PPMCTX9X;
#pragma pack()

////////////////////////////获取进程所对应的mac地址

#define   ANY_SIZE   1 
typedef   struct   {     
	DWORD dwState;     
	DWORD dwLocalAddr;     
	DWORD dwLocalPort;     
	DWORD dwRemoteAddr;     
	DWORD dwRemotePort;     
	DWORD dwOwningPid; 
}   MIB_TCPROW_OWNER_PID,     *PMIB_TCPROW_OWNER_PID; 

typedef   struct   {     
	DWORD                             dwNumEntries;     
	MIB_TCPROW_OWNER_PID       table[ANY_SIZE]; 
}   MIB_TCPTABLE_OWNER_PID,     *PMIB_TCPTABLE_OWNER_PID; 

typedef   enum   
{ 
    TCP_TABLE_BASIC_LISTENER, 
		TCP_TABLE_BASIC_CONNECTIONS, 
		TCP_TABLE_BASIC_ALL, 
		TCP_TABLE_OWNER_PID_LISTENER, 
		TCP_TABLE_OWNER_PID_CONNECTIONS, 
		TCP_TABLE_OWNER_PID_ALL, 
		TCP_TABLE_OWNER_MODULE_LISTENER, 
		TCP_TABLE_OWNER_MODULE_CONNECTIONS, 
		TCP_TABLE_OWNER_MODULE_ALL 
}TCP_TABLE_CLASS,     *PTCP_TABLE_CLASS; 

//add by lijinghui<68335>客户端取当前正在联网的MAC地址
typedef struct _SOCKET_ADDRESS {
    LPSOCKADDR lpSockaddr ;
    INT iSockaddrLength ;
} SOCKET_ADDRESS, *PSOCKET_ADDRESS, FAR * LPSOCKET_ADDRESS ;

typedef enum {
    IpPrefixOriginOther = 0,
		IpPrefixOriginManual,
		IpPrefixOriginWellKnown,
		IpPrefixOriginDhcp,
		IpPrefixOriginRouterAdvertisement,
} IP_PREFIX_ORIGIN;

typedef enum {
    IpSuffixOriginOther = 0,
		IpSuffixOriginManual,
		IpSuffixOriginWellKnown,
		IpSuffixOriginDhcp,
		IpSuffixOriginLinkLayerAddress,
		IpSuffixOriginRandom,
} IP_SUFFIX_ORIGIN;

typedef enum {
    IpDadStateInvalid    = 0,
		IpDadStateTentative,
		IpDadStateDuplicate,
		IpDadStateDeprecated,
		IpDadStatePreferred,
} IP_DAD_STATE;

typedef struct _IP_ADAPTER_UNICAST_ADDRESS {
    union {
        ULONGLONG Alignment;
        struct { 
            ULONG Length;
            DWORD Flags;
        };
    };
    struct _IP_ADAPTER_UNICAST_ADDRESS *Next;
    SOCKET_ADDRESS Address;
	
    IP_PREFIX_ORIGIN PrefixOrigin;
    IP_SUFFIX_ORIGIN SuffixOrigin;
    IP_DAD_STATE DadState;
	
    ULONG ValidLifetime;
    ULONG PreferredLifetime;
    ULONG LeaseLifetime;
} IP_ADAPTER_UNICAST_ADDRESS, *PIP_ADAPTER_UNICAST_ADDRESS;

typedef struct _IP_ADAPTER_ANYCAST_ADDRESS {
    union {
        ULONGLONG Alignment;
        struct { 
            ULONG Length;
            DWORD Flags;
        };
    };
    struct _IP_ADAPTER_ANYCAST_ADDRESS *Next;
    SOCKET_ADDRESS Address;
} IP_ADAPTER_ANYCAST_ADDRESS, *PIP_ADAPTER_ANYCAST_ADDRESS;


typedef struct _IP_ADAPTER_MULTICAST_ADDRESS {
    union {
        ULONGLONG Alignment;
        struct {
            ULONG Length;
            DWORD Flags;
        };
    };
    struct _IP_ADAPTER_MULTICAST_ADDRESS *Next;
    SOCKET_ADDRESS Address;
} IP_ADAPTER_MULTICAST_ADDRESS, *PIP_ADAPTER_MULTICAST_ADDRESS;

typedef struct _IP_ADAPTER_DNS_SERVER_ADDRESS {
    union {
        ULONGLONG Alignment;
        struct {
            ULONG Length;
            DWORD Reserved;
        };
    };
    struct _IP_ADAPTER_DNS_SERVER_ADDRESS *Next;
    SOCKET_ADDRESS Address;
} IP_ADAPTER_DNS_SERVER_ADDRESS, *PIP_ADAPTER_DNS_SERVER_ADDRESS;

#define MAX_ADAPTER_ADDRESS_LENGTH      8   
#define GAA_FLAG_SKIP_UNICAST       0x0001
#define GAA_FLAG_SKIP_ANYCAST       0x0002
#define GAA_FLAG_SKIP_MULTICAST     0x0004
#define GAA_FLAG_SKIP_DNS_SERVER    0x0008
#define GAA_FLAG_INCLUDE_PREFIX     0x0010
#define GAA_FLAG_SKIP_FRIENDLY_NAME 0x0020

typedef enum {
    IfOperStatusUp = 1,
		IfOperStatusDown,
		IfOperStatusTesting,
		IfOperStatusUnknown,
		IfOperStatusDormant,
		IfOperStatusNotPresent,
		IfOperStatusLowerLayerDown
} IF_OPER_STATUS;

typedef struct _IP_ADAPTER_PREFIX {
    union {
        ULONGLONG Alignment;
        struct {
            ULONG Length;
            DWORD Flags;
        };
    };
    struct _IP_ADAPTER_PREFIX *Next;
    SOCKET_ADDRESS Address;
    ULONG PrefixLength;
} IP_ADAPTER_PREFIX, *PIP_ADAPTER_PREFIX;

typedef struct _IP_ADAPTER_ADDRESSES {
    union {
        ULONGLONG Alignment;
        struct {
            ULONG Length;
            DWORD IfIndex;
        };
    };
    struct _IP_ADAPTER_ADDRESSES *Next;
    PCHAR AdapterName;
    PIP_ADAPTER_UNICAST_ADDRESS FirstUnicastAddress;
    PIP_ADAPTER_ANYCAST_ADDRESS FirstAnycastAddress;
    PIP_ADAPTER_MULTICAST_ADDRESS FirstMulticastAddress;
    PIP_ADAPTER_DNS_SERVER_ADDRESS FirstDnsServerAddress;
    PWCHAR DnsSuffix;
    PWCHAR Description;
    PWCHAR FriendlyName;
    BYTE PhysicalAddress[MAX_ADAPTER_ADDRESS_LENGTH];
    DWORD PhysicalAddressLength;
    DWORD Flags;
    DWORD Mtu;
    DWORD IfType;
    IF_OPER_STATUS OperStatus;
    DWORD Ipv6IfIndex;
    DWORD ZoneIndices[16];
    PIP_ADAPTER_PREFIX FirstPrefix;
} IP_ADAPTER_ADDRESSES, *PIP_ADAPTER_ADDRESSES;

typedef ULONG(WINAPI* PGetMACAddresses)(
								  ULONG  Family,
								  ULONG  Flags,
								  PVOID  Reserved,
								  PIP_ADAPTER_ADDRESSES AdapterAddresses,
								  PULONG SizePointer
								 );
//end by lijinghui

typedef DWORD (WINAPI*PGetExtendedTcpTable)(  
											PVOID pTcpTable,  
											PDWORD pdwSize,  
											BOOL bOrder,  
											ULONG ulAf,  
											TCP_TABLE_CLASS TableClass,  
											ULONG Reserved  
											);  

//UPUPUPUPUPUP//////////////////////////获取进程所对应的mac地址

const DWORD BIOS_PHY_ADDRESS = 	0x000F0000;					// BIOS所在的物理内存地址
const ULONG BIOS_PHY_SIZE =		65535;						// BIOS映射到内存的大小

const DWORD AWARD_SERIAL_ADDR = 0x000FEC71;					// AWARD序列号所在地址
const DWORD	AMI_SERIAL_ADDR	=	0x000FF478;					// AMI序列号所在地址

const char AMI_BIOS_SIG[] =		"American Megatrends Inc";	// AMI的BIOS特征字符串
const char AWARD_BIOS_SIG[] =	"Award Modular BIOS";		// AWARD的BIOS的特征字符串	
const char ERROR_COMPUTER_NAME[] = "Unable to Get Computer Name"; //获取不到计算机名称时的返回信息 xxd
const char ERROR_GUID_NAME[] = "Unable to Get Computer Name"; //生成GUID错误时的返回信息

const int WIN9X_IDE_SIZE = 1;

class CHardwareInfo : public CObject   
{
public:
	void GetCPUSerial(CString &strSerial);
	BOOL GetHardDiskSerial(CString &strSerial);
	BOOL GetBIOSSerialNumber(CString &strBIOS);
	static DWORD GetLastHardDiskVolumeID();
	CHardwareInfo();
	virtual ~CHardwareInfo();
	BOOL GetMACAddressNetBios(CString &strMAC, BOOL bGetMacByIp = FALSE, CString strLocalIP = _T(""));
	BOOL GetMACInfo(CString& strMACInfo, DWORD type = MAC_MASK^MAC_VIRTUAL);
	BOOL GetHDDInfo(CString& strHDDInfo);
	int GetActiveMacAddress(CString& strMACInfo);//add by lijinghui<68335>客户端取当前正在联网的MAC地址
	BOOL GetLocalIP(CString& strLocalIP);
	BOOL GetBiosDate(CString& strBiosDate);
	BOOL GetCpuBrand(CString& strCpuBrand);
	BOOL GetCpuID(CString& strCpuID);
	BOOL GetGUID(CString &strGUID);
	BOOL GetComputerName(CString &strComputerName);
	BOOL IsWin8();
	int  GetHardwareCode(CString& strUserCode, BOOL bEncode = TRUE, BOOL bGetMacByIp = FALSE, CString strLocalIP = _T(""));
	unsigned char* GetMachineCode(int* pnLength);
	char GetSystemDisk();//获得系统所在分区
	CString GetDiskInfo(char cDisk);//获取所在分区的具体信息
	static void SetNewHDDFormat(BOOL bNew){m_bNewHDDFormat = bNew;}
	//__Add_by_lirenbo_SEC_VER_<[57658]>[山西证券-PC需求]客户端增加采集C盘卷标号_BEGIN  [2017-3-17 13:55]
	BOOL GetVolumeSerial(CString &strVolumeSerial, CString &strVolumeName);  //获取系统盘卷标信息
	//__Add_by_lirenbo_SEC_VER_<[57658]>END
protected:
	void EmptyBuffer();

	int ReadDrivePortsInWin9X(void);
	int ReadPhysicalDriveInNT(void);
	int ReadIdeDriveAsScsiDriveInNT (void);
	
	char* ConvertToString (DWORD diskdata [256], int firstIndex, int lastIndex);
	void PrintIdeInfo (int drive, DWORD diskdata [256]);
	BOOL IsWinNT();
	bool CallRing0(PVOID pvRing0FuncAddr, WORD wPortAddr, PDWORD pdwPortVal, BYTE bSize);
	bool GetPortVal(WORD wPortAddr, PDWORD pdwPortVal, BYTE bSize);
	bool SetPortVal(WORD wPortAddr, DWORD dwPortVal, BYTE bSize);

	BOOL ReadPhyMemory(DWORD pPhyAddress,ULONG lReadSize,PBYTE pBuffer);
	BOOL ReadPhyMemoryNT(DWORD pPhyAddress,ULONG lReadSize,PBYTE pBuffer);
	BOOL ReadPhyMemory9X(DWORD pPhyAddress,ULONG lReadSize,PBYTE pBuffer);
	BOOL DoIDENTIFY (HANDLE, PSENDCMDINPARAMS, PSENDCMDOUTPARAMS, BYTE, BYTE,
		PDWORD);

	char	m_szDiskModelBuffer[256];				// 模块名称
	char	m_szDiskSerialBuffer[256];				// 硬盘序列号
	char	m_szDiskContrlBuffer[256];				// 硬盘控制器
	
	HANDLE	m_hDriver;
	BOOL	m_bIsWinNT;
	unsigned char m_szMachineCode[16];
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-20 9:52]
	unsigned char m_szMachineCodeEx[32];
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	unsigned char m_cMachineLength;	
	CString m_strMachineFormat;
	bool ReadPhysicalDriveInNTWithZeroRights (void);//zhengkejia加
	char *SConvertToString (DWORD diskdata [256],int firstIndex,int lastIndex,char* buf);//zhengkejia加（函数有部分与原有重复）
	void SPrintIdeInfo (int drive, DWORD diskdata [256]);//zhengkejia加（函数有部分与原有重复）
	bool ReadPhysicalDriveInNTUsingSmart (void);
	BOOL GetMACInfoFromTDXDll(CString& strMACInfo, UINT uCmd);
	bool GetProcessServerIP(CString& serverIP);
	static BOOL m_bNewHDDFormat;	// 新版HDD格式，只取硬盘序号

};





#endif // !defined(AFX_HARDWAREINFO_H__C8CB595F_BCB7_40A0_99D6_B79A1568E3D8__INCLUDED_)
