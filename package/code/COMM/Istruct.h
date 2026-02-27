//						核新证券委托系统调用接口   1.0 版
//	1、外部调用者(简称调用者)通过函数通用向核新证券委托系统调用接口(简称接口)传递数据。
//	2、接口通过消息向通用者传递数据。
/////////////////////////////////////////////////////////////////////////////
#ifndef INC_IXDSTRUCT_H
#define INC_IXDSTRUCT_H

#ifdef __cplusplus
extern "C" {
#endif

//数据结构
//请求包
#pragma pack(1)

#ifdef _USE_IXIADANDLL

#define XT_REPLY			(unsigned short)0x8000		//应答
#define XT_PLAINTEXT		(unsigned short)0x4000		//明文

#define XT_CHECK_ACCOUNT	(unsigned short)0x1000		//校验股东

#define XT_WEITUO			(unsigned short)0x0100		//买卖委托
#define XT_CHG_PWD			(unsigned short)0x0001		//改变密码(注意这里有讲究，细节看代码)
#define XT_MAIRU			(unsigned short)0x0002		//买入
#define XT_MAICHU			(unsigned short)0x0003		//卖出
#define XT_CHEXIAO			(unsigned short)0x0004		//撤消

#define XT_WEITUO_MAIRU		(unsigned short)(XT_WEITUO | XT_MAIRU)	//委托买入
#define XT_WEITUO_MAICHU	(unsigned short)(XT_WEITUO | XT_MAICHU)	//委托卖出


#define XT_ZHUANZHANG_TOQUANSHANG	(unsigned short)0x000B	//银行转帐: 至券商
#define XT_ZHUANZHANG_TOBANK		(unsigned short)0x000C	//银行转帐: 至银行

#define XT_NEWSTOCK			(unsigned short)0x000E		//新股买卖
#define XT_CHG_TONGXUN		(unsigned short)0x000F		//修改通讯密码

#define XT_SYS_LOGIN		(unsigned short)0x0010
#define XT_SYS_LOGIN2		(unsigned short)0x0080
#define XT_SYS_KILL			(unsigned short)0x0028

#define XT_WEITUO_ZHUANGU	(unsigned short)0x0201		//委托转股
#define XT_WEITUO_HUISHOU	(unsigned short)0x0202		//委托回售
#define XT_EXTEND			(unsigned short)0x0203		//扩展请求，请求类型填入m_cExtend域。
														//具体分类参见‘接口文档’。

#define XT_QU_ZIJINYUE		(unsigned short)0x0005		//查询资金余额

#define XT_QU_STOCKINFO		(unsigned short)0x0401		//股票实时行情
#define XT_QU_STOCKINFO2	(unsigned short)0x0402		//股票其他数据，如涨跌停板等
#define XT_QU_STOCK_QUICK	(unsigned short)0x0405		//股票实时行情(个人理财用，不校验用户)

#define XT_QU_YHZJ			(unsigned short)0x0403		//查询银行资金余额
#define XT_CHG_YHMM			(unsigned short)0x0404		//修改银行转帐密码


#define XT_NEW_QUERY		(unsigned short)0x0600		//新版查询

#define XT_NEW_QU_GUPIAO		(unsigned short)0x0601		//查询股票余额
#define XT_NEW_QU_CHENGJIAO		(unsigned short)0x0602		//查询成交
#define XT_NEW_QU_WEITUO		(unsigned short)0x0603		//查询委托
#define XT_NEW_QU_BANK			(unsigned short)0x0604		//查询银行
#define XT_NEW_QU_ACCOUNT		(unsigned short)0x0605		//查询帐户
#define XT_NEW_QU_DZD			(unsigned short)0x0606		//查询对帐单
#define XT_NEW_QU_JGD			(unsigned short)0x0607		//查询交割单
#define XT_NEW_QU_ZJMX			(unsigned short)0x0608		//查询资金明细
#define XT_NEW_QU_ZQLS			(unsigned short)0x0609		//查询证券流水
#define XT_NEW_QU_GRXX			(unsigned short)0x060A		//查询个人信箱
#define XT_NEW_QU_ZZC			(unsigned short)0x060B		//查询总资产，包括所有股票和资金
#define XT_NEW_QU_XGPH			(unsigned short)0x060C		//查询新股的配号
#define XT_NEW_QU_YHLS			(unsigned short)0x060D		//查询银行流水帐
#define XT_NEW_QU_GPLS			(unsigned short)0x060E		//查询股票历史数据收盘价格
#define XT_NEW_QU_ZZBF			(unsigned short)0x060F		//查询主站并发
#define XT_NEW_QU_SJTJ          (unsigned short)0x0610		//监控的时间统计请求

//开放基金查询
#define	XT_NEW_QU_JJ			(unsigned short)0x0611		//查询基金余额
#define	XT_NEW_QU_JJWT			(unsigned short)0x0612		//查询基金委托
#define	XT_NEW_QU_JJCJ			(unsigned short)0x0613		//查询基金成交
#define	XT_NEW_QU_JJGG			(unsigned short)0x0614		//查询基金公告信息
#define	XT_NEW_QU_JJINFO		(unsigned short)0x0615		//查询基金信息

	
#define XT_RAW_DATA				(unsigned short)0x0700		//无格式数据	请别删除，CGIWT用 /*余翔*/
#define XT_STAT_DETAIL			(unsigned short)0x0711		//统计明细委托情况
#define XT_REMOTE_SETUP			(unsigned short)0x0712		//远程配置
#define XT_STAT_CURRENCY		(unsigned short)0x0713		//按币种统计

#define XT_LONG_DATA			(unsigned short)0x0714		//发送带附加数据的请求包

#define XT_JIJIN			(unsigned short)0x0800		//开放基金查询

//#define XT_JIJIN_INFO		(unsigned short)0x0801		//查询基金信息
#define XT_JIJIN_RENGOU		(unsigned short)0x0802		//基金认购
#define XT_JIJIN_SHENGOU	(unsigned short)0x0803		//基金申购
#define XT_JIJIN_SHUHUI		(unsigned short)0x0804		//基金赎回
#define XT_JIJIN_CHEXIAO	(unsigned short)0x0805		//撤销委托
#define XT_JIJIN_TRANS		(unsigned short)0x0806		//基金转换
#define XT_JIJIN_INVEST		(unsigned short)0x0807		//甚至再投资

//由主站执行的主站数据库应用请求
#define XT_HXDB				(unsigned short)0x0A00		//新版主站自带数据库上的应用请求
#define XT_HXDB_MAIRU		(unsigned short)0x0A01		//由委托主站记忆并且发起的买入，详细类别在CXiaDanRequest2::m_cExtend：'2'代表多日委托，'3'代表止损委托，'4'代表止赢委托。其余同普通委托
#define XT_HXDB_MAICHU		(unsigned short)0x0A02		//由委托主站记忆并且发起的卖出，详细类别同上
#define XT_HXDB_CHEXIAO		(unsigned short)0x0A03		//由委托主站记忆并且发起的撤销，详细类别同上
#define XT_HXDB_SQGD		(unsigned short)0x0A04		//申请股东
#define XT_HXDB_QXSQGD		(unsigned short)0x0A05		//取消申请股东
#define XT_HXDB_SQZJ		(unsigned short)0x0A06		//申请资金
#define XT_HXDB_QXSQZJ		(unsigned short)0x0A07		//取消申请资金

#define XT_HXDB_QU_DUORIWT	(unsigned short)0x0A21		//查询多日委托
#define XT_HXDB_QU_ZSZYWT	(unsigned short)0x0A22		//查询止损止赢委托
#define XT_HXDB_QU_KSQGD	(unsigned short)0x0A23		//查询可申请股东
#define XT_HXDB_QU_SQGDLS	(unsigned short)0x0A24		//查询申请股东历史
#define XT_HXDB_QU_SQZJ		(unsigned short)0x0A25		//查询申请资金
#define XT_HXDB_QU_DETAIL	(unsigned short)0x0A30		//查询明细，子类别在查询起始日期，查询参数serial_no放在查询结束日期

//扩展请求类型
#define XT_EX_MRJG			'1'		//修改成本价
#define XT_EX_PLCB			'2'		//批量撤买
#define XT_EX_PLCS			'3'		//批量撤卖
#define XT_EX_QUERY         '4'     //查询扩展请求类型
#define XT_EX_QUSTOCKINFO   'Q'     //查询股票信息

//返回值
#define XD_SECCESS					0
#define XD_ERROR_INVALID			-1	//m_szReturnText中返回错误信息

#define XD_SECCESS_ALL				3	//股东校验合法
                                        //m_szReturnText中返回合法的交易所
//消息定义
////////////////////////////////////////////////////////////////////////////////////////////
//Notify Message : DLL ==> User

// OnThisMessage(WPARAM wParam, LPARAM lParam)
// wParam : not used
// lParam : pointer to struct CNI_General or derived struct

#define CEV_START_CONNECT	0x0001			//开始连接
#define CEV_CONNECT_PROMPT	0x0100			//连接时的提示信息
#define CEV_CONNECT_FAIL	0x0002			//连接失败
#define CEV_CONNECT_SUCC	0x0004			//连接成功
#define CEV_DISCONNECTED	0x0008			//连接断开
#define CEV_RECEIVE_DATA	0x0020			//接收完数据
#define CEV_IDLE			0x0200			//空闲时主机发送的检查数据包
#define CEV_KEY_PWD			0x0800
#define CEV_RECONNECT		0x1000
#define CEV_CERT            0x2000
#define CEV_NOCERT          0x4000
#define CEV_LOGIN_ACCOUNT	0x8000

#define CERT_REBIND         0x1
#define CERT_NORMAL         0x2

#define YU_CONNECT_FAIL		0x0222			//自定义连接失败

struct CNI_General
{
	int m_nSize; // size of structure
	long m_lCommID;		//连接ID
	int m_nEvent; // CEV_...
};

struct CNI_ConnectPrompt			//连接时的提示信息
{
	struct CNI_General m_hd;
	const TCHAR *m_pszPrompt;
};

struct CNI_ConnectFail				//连接失败
{
	struct CNI_General m_hd;
	BOOL m_bServerContacted;
	const TCHAR FAR *m_pszErrorText;
};

struct CNI_ConnectSucc				//连接成功
{
	struct CNI_General m_hd;
	int m_nMaxConnectTime;	// unit: minute
};

struct CNI_Disconnected				//连接断开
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
	const char* m_pszData; // if m_bFile is TRUE, m_pszData points to file name
};

struct CNI_KeyPwd
{
	struct CNI_General m_hd;
	TCHAR m_szKeyPwd[32];	
};

struct CNI_LoginAccount
{
	struct CNI_General m_hd;
	int   m_nControl;
	TCHAR m_szLoginAccount[32];	
};
#endif
	
struct IXiaDanRequest
{	
	unsigned short	m_nType;				//请求类型
	long			m_nId;					//请求包标志
	
	TCHAR	m_strAccount[16];			//请求帐户、查询用股东帐户
	TCHAR	m_strPwd[16];				//柜台密码
	TCHAR	m_strPwd2[16];				//通讯密码
	TCHAR    m_NewPwd[16];				//新密码

	TCHAR m_cSetCode;				//交易市场
	TCHAR m_szStockCode[7];			//股票代码
									//银行代码
	double m_fWeiTuoPrice;			//委托价格
									//银证转帐：转帐金额。
	long m_nWeiTuoAmount;			//委托数量
	TCHAR m_szHeTongBianHao[16];		//合同编号
		
	long m_lBeginPage;				//查询：起始页码
	long m_lBeginDate;				//查询：起始日期(19990821)
	long m_lEndDate;				//查询：终止日期(19990931)
	
	TCHAR m_szSFZHM[32];				//身份证号码
	TCHAR m_szYHZH[32];				//银行帐户
	long m_lYHZJLS;					//银行资金流水号
	
	TCHAR m_szGDXM[32];				//银行转帐：转帐密码
	char  m_cExtend;
	
	//2002/07/27 银证通，增加的数据
	TCHAR m_szZJZH[16];
	TCHAR m_szSHZH[16];
	TCHAR m_szSZZH[16];

    TCHAR m_szYYBID[8];             //营业部ID/2003/04/29
	IXiaDanRequest()
	{
		memset(this, 0, sizeof(IXiaDanRequest));
	}
};

struct IXiaDanRawData
{	
	long	m_nId;					//请求包标志
	int		m_nLen;					//数据长度
	char*	m_pBuffer;				//数据缓冲区
	IXiaDanRawData()
	{
		memset(this, 0, sizeof(IXiaDanRawData));
	}
};

//应答包：应答数据有多种，各种包的头都是 IXiaDanReply
//应答数据中的可选数据
//身份认证
#define IXO_MULITACCOUNT		0x0001			//此用户下有多个股东
#define XO_NEEDCHG_JYPWD		0x0002			//用户必须修改交易密码，才能做其他操作
#define XO_NEEDCHG_TXPWD		0x0004			//用户必须修改通讯密码，才能做其他操作

struct IXiadanOtherData
{
	char	m_szSetName[51];	//交易所信息
	char	m_szYybName[17];	//营业部名称
	long	m_lOptions;			//某些选项
	double	m_fKYYE;			//可用资金余额
};

//查询股票
struct IXiadanStockData
{
	char	m_szReserved[3];	//保留
	long	m_lCanbuy;			//可买量(单位:股)
	float	m_fLimit;			//涨跌停板限制
	char	m_szStockPYJC[5];	//拼音简称
	char	m_cCodeType;		//证券类型
	char	m_szStockCode[7];	//证券代码
	double	m_fPrevClose;		//前收盘
	double	m_fOpen;			//今开盘
	double	m_fMaxPrice;		//最高价
	double	m_fMinPrice;		//最低价
	long	m_lTotal;			//成交量(单位:股)
	double	m_fMoney;			//成交金额(单位:元)
	long	m_lOptions;			//某些选项
	double	m_fKYYE;			//可用资金余额
};

//查询总资产，包括所有股票和资金
struct IXiadanMoneyData
{
	char	m_szReserved[36];	//保留	
	double	m_fZJYE;			// 8			资金余额
	double	m_fDJYE;			// 8 +  8 = 16	冻结余额		
	double	m_fCXYE;			// 8 + 16 = 24	撤消余额
	double	m_fHZYE;			// 8 + 24 = 32	回转余额
//
	long	m_lOptions;			// 4 + 32 = 36  某些选项
	double	m_fKYYE;			// 8 + 36 = 44  可用资金余额
	double  m_fZZC;             //////2003/05/28 主站传最大并发
};

//其他请求
struct IXiadanUsefulData
{
	char	m_szReserved[19];		//保留		
//请求包中的部分重要数据
	char    m_cExtend;
	char	m_cSetCode;				
	char	m_szStockCode[7];		
	float	m_fWeiTuoPrice;			
	long	m_nWeiTuoAmount;		
	char	m_szHeTongBianHao[16];	
	char	m_szNewPwd[16];			
//
	long	m_lOptions;				// 某些选项
	double	m_fKYYE;				// 可用资金余额
};

struct IXiaDanReply
{
	long			m_nId;					//请求包标志
	unsigned short	m_nType;				//请求类型
	short			m_nReturnCode;			//返回代码
	union
	{
		char				m_szReturnText[80]; //返回信息
		IXiadanOtherData	m_xoData;
		IXiadanStockData	m_xsData;
		IXiadanUsefulData	m_xuData;
		IXiadanMoneyData	m_xmData;
	};

	char			m_szAccount[16];		//请求帐户
	char			m_szZJZH[16];			//资金帐户
	char			m_szSHZH[16];			//上海帐户
	char			m_szSZZH[16];			//深圳帐户
	char			m_szJJZH[16];			//基金帐户
	char			m_szGDXM[11];			//股东姓名
};

struct IXDWeiTuoInfo	//委托返回数据
{
	IXiaDanReply	m_hd;
	char			m_szHTBH[16];	//合同编号
};
		
struct IXDZiJinYuEInfo		//资金余额查询返回数据
{
	IXiaDanReply m_hd;
	double m_fZJYE;		//资金余额
	double m_fDJYE;		//冻结余额
	double m_fCXYE;		//撤消余额
	double m_fHZYE;		//回转余额
	double m_fKYYE;		//可用余额
};
		
struct IXDStockInfoOld			//股票行情
{
	IXiaDanReply	m_hd;
	char			m_szStockName[9];		//股票名称
	double			m_fNewPrice;			//最新价
	double			m_fSH_Index_Price;		//上证价格
	double			m_fSH_Index_Money;		//上证成交金额
	long			m_fSH_Index_Volume;		//上证成交量
	double			m_fSZ_Index_Price;		//深证价格
	double			m_fSZ_Index_Money;		//深证成交金额
	long			m_fSZ_Index_Volume;		//深证成交量
	double			m_fBuyPrice[6];			//买1-3价,卖1-3	
	long			m_lBuyCount1[6];		//买量1-3,卖量1-3
	char            m_cIsPeishou;           //是否是配售股票0不是，1是
};

struct IXDStockInfo : public IXDStockInfoOld		//扩充买卖盘 
{
	double			m_fAddPrice[4];			//买4-5价,卖4-5
	long			m_lAddCount[4];			//买量4-5,卖量4-5
};	

struct IXDQueryInfo			//查询
{
	IXiaDanReply	m_hd;
	long			m_lSize;			//数据长度
	char			m_szBuffer[1];		//数据
};

//版本信息
typedef struct tagHXTRADEVERSIONINFO
{
	char    szProductName[40];          //产品名称，不超过20个汉字
	char    szCompanyName[40];          //公司名称，不超过20个汉字
	DWORD   dwVersion;                  //版本号，0x01020304为版本1.2.3.4，简称1.23
	char    szLegalCopyright[40];       //版权信息，不超过20个汉字
	char    szLegalTrademarks[40];      //注册商标，不超过20个汉字
	char    szDescription[80];          //描述信息，不超过40个汉字
	BYTE    wProtocolType;				//支持的协议类型,0:INTERNET 1:MODERM 2:162
} HXTRADEVERSIONINFO;

struct IXDConnectStruct			//连接时输入的数据结构
{
	short	m_nSize;			//= sizeof(IXDConnectStruct)
	LPCTSTR	m_pszIP;			//主机的IP地址
	short	m_nPort;			//主机的端口号
	IXDConnectStruct()
	{
		m_nSize = sizeof(IXDConnectStruct);
		m_pszIP = NULL;
		m_nPort = 0;
	}
};

struct IXDNewConnectStruct
{
	short	m_nSize;			//= sizeof(IXDConnectStruct)
	LPCTSTR	m_pszIP;			//主机的IP地址
	short	m_nPort;			//主机的端口号
	CString m_strCryptProtocal;	//加密协议
	IXDNewConnectStruct()
	{
		m_nSize = sizeof(IXDNewConnectStruct);
		m_pszIP = NULL;
		m_nPort = 0;
		m_strCryptProtocal = "Hexin";
	}
};

struct IXDBindCertConnectStruct : public IXDNewConnectStruct
{
	CString m_strCertName;
};

struct IXDSendDetailStatInfo
{
	IXiaDanReply		m_hd;
	short				m_nRecordLen;	//结构 CXDDetailStatInfo 的长度
	long				m_lSize;		//记录数
	char				m_xdStat[1];
};

#ifdef _USE_IXIADANDLL
//初始化：
	//输入：版本信息、通讯设置文件名
	//输出：成功与否。GetLastErrorMessage() 返回错误信息。
BOOL WINAPI hxInit(HXTRADEVERSIONINFO* pVersionInfo,  LPCTSTR lpszProfile=NULL);

//结束：
BOOL WINAPI hxTerminateTrade();

//断开连接：
	//输入：连接ID。
	//输出：无。
void WINAPI hxDisConnet(long lID);
//创建连接：
	//输入：接收消息的窗口、消息ID、其他结构（预定义）。
	//输出：<= 0：连接失败。GetLastErrorMessage() 返回错误信息。
	//	      >  0：连接ID，每次通讯时，填入m_nId域。
	// pStruct : IXDConnectStruct
long WINAPI hxConnect(HWND hWnd,UINT uMsgID,void* pStruct);

//创建连接：
	//输入：接收消息的窗口、消息ID、其他结构（预定义）。
	//输出：<= 0：连接失败。GetLastErrorMessage() 返回错误信息。
	//	      >  0：连接ID，每次通讯时，填入m_nId域。
	// pStruct : IXDConnectStruct
	//强制拨号的连接
long WINAPI hxForceDialConnect(HWND hWnd,UINT uMsgID,void* pStruct);

//创建连接：直接带加密协议的连接
	//输入：接收消息的窗口、消息ID、其他结构（预定义）。
	//输出：<= 0：连接失败。GetLastErrorMessage() 返回错误信息。
	//	      >  0：连接ID，每次通讯时，填入m_nId域。
	// pStruct : IXDNewConnectStruct
	//pszServerName : 主站名称
long WINAPI hxConnect2(HWND hWnd,UINT uMsgID,void* pStruct, const char* pszServerName = NULL);

//创建连接：直接带加密协议、绑定证书连接
	//输入：接收消息的窗口、消息ID、其他结构（预定义）。
	//输出：<= 0：连接失败。GetLastErrorMessage() 返回错误信息。
	//	      >  0：连接ID，每次通讯时，填入m_nId域。
	// pStruct : IXDBindCertConnectStruct
	//pszServerName : 主站名称
long WINAPI hxBindCertConnect(HWND hWnd,UINT uMsgID,void* pStruct, const char* pszServerName = NULL);

//请求数据：
	//输入：请求类型、请求数据包、数据包长度、版本号(E??)NULL使用缺省、
    //      无效、无效。
	//输出：成功与否。GetLastErrorMessage() 返回错误信息。
long WINAPI hxExchangeData(UINT nType, void* pInData, int cbInSize,
                              void* pOutData, int cbOutSize, int* cbBytesRet);
//通讯设置：
void WINAPI SetCommOptions();

//取最后一次调用时的错误信息：
BOOL WINAPI GetLastErrorMessage(TCHAR* pBuffer, DWORD dwSize);

//SSL
BOOL TSSLCrypt(BOOL bNeedCert);

#endif

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif
