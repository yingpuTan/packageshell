//*************************************************************************
// Copyright (c)2002  杭州核新软件技术有限公司
// All rights reserved.
// 
// 文件名称：tdefine.h
// 摘    要：委托客户周边通用通讯格式定义
// 
//           定义说明
//              宏定义   T_xxxx
//              结构     Txxx       （Trader)
//              函数     Txxx(...)   (Trader)
// 相关文件：xdcomm.h, commapi.h
// 当前版本：1.0
// 完成日期：2002 年3 月27 日
//*************************************************************************
// 1  通讯数据流
//
//  +------+  TCommConnect(...) +------------------------+
//  |      |  ----------------> |                        |
//  |      |  TCommSendReq(..)  |                        |
//  | 委托 |  ----------------> |                        |
//  | 客户 |                    |      通讯接口库        | <=> 通讯层通讯报文<=>委托主站
//  | 周边 |    消息通知        |                        |
//  |      |  <-----------------| SendMessage(hwnd, uMsg |
//  |      |  TCommDisconnect(.)|                        |
//  |      |  ----------------> |                        |
//  +------+                    +------------------------+
// 
// 2  本文档定义的是程序与通讯库的数据交换结构，并不是实际通讯的报文结构。
//    在网络上通讯的报文结构由通讯层决定，委托周边不关心通讯层到底是如何通讯
//
// 3  在委托周边使用Connect时，将接收的窗口和响应的消息作为参数传入，当通讯接口
//    库有数据包返回时，将消息发到相关的窗口。 
//    在委托周边的窗口处理消息函数OnCommNotify(WPARAM wParam, LPARAM lParam)
//    lParam参数是一个(CNI_General*) 定义见 ==> commapi.h。
//    CNI_General结构中的m_lCommID 为连接ID值(TCommConnect返回值)
//    CNI_General结构中的m_nEvent 通讯通知事件，不同的Event使用不同的结构CNI_xxxx
//    在CNI_ReceiveData结构中m_pszData存放应答数据包TReply??
//    
// 3  请求使用接口函数 TCommSendReq来发送请求。
// 
// 4  接口使用结构中的成员的类型说明
//    char m_xx[len]  表示该成员是字符类型，填该成员时需要左对齐，不足len长度自动补'\0'
//    long, double    C语言的缺省数据类型
//
// 5  查询返回数据结构说明
//    (1) 使用HeXin DBF 结构, 见defines.h
//        包括下面的请求类型
//	        XT_NEW_QU_ACCOUNT:      查询多帐号
//	        XT_NEW_QU_CHENGJIAO:    查股票成交
//	        XT_NEW_QU_ZJMX:         查资金明细
//    
//    (2) 使用下面的结构
//          记录长度(long)，记录1，记录2， ，记录n 
//         数据连续存放，上面的逗号不包括在数据中，记录是定长。第一个long存放
//         每条记录的长度
//   
//*************************************************************************
#ifndef  _TDEFINE_H
#define  _TDEFINE_H

#include <string.h>

// 所有的结构按字节对齐
#pragma pack(1)            

// 目前通讯版头结构（2002/3/30) 
#define T_VERSION   0x10000 


//************************************************************************* 
// 建立通讯连接的信息 
struct TConnectInfo
{
    TCHAR *m_szHostName;    // 主站IP
    TCHAR *m_szHostPort;    // 主站Port
    TCHAR *m_szOption;      // 描述客户端信息的参数
    TCHAR  m_cCrypted;      // 加密协议 '0' 不加密，'1' 核新加密，'2' SSL ＋通讯密码, '3'SSL＋证书
    TCHAR  m_szVerion[10];  // 使用该通讯接口产品的版本号。例如
                            // E07是Sxiadan, D07是 xiadan.dll
    HWND   m_hWnd;          // 注册窗口
    UINT   m_uMsgID;        // 注册应答消息               
};



//************************************************************************* 
// 请求报文头 -  所有请求的都需要的数据
struct TReqHead
{
    DWORD m_dwPacketSize;   //请求包大小
    DWORD m_dwVersion;      //请求包版本号
    WORD  m_wType;          //请求类型(参照原来XDCOMM.H中的交易码定义)

    TCHAR m_szID[32];       //本次通讯唯一不变ID,一般是资金帐号
    TCHAR m_cIDType;        //帐号类型
    TCHAR m_szTraPwd[16];  // ID对应的交易密码
    TCHAR m_szComPwd[16];  // ID对应的通讯密码
    TCHAR m_szOption[32];   //ID的一些参考数据。当客户端连接LocalServer时，前四个字节用来放lCommID
    TCHAR m_szSession[32];  //用来保存从接口返回信息，例如从接口返回一个帐号
                            //以后每次都发送
	TCHAR m_szYYBID[8];     //营业部ID
    
    TReqHead()
    {
        memset(this, 0, sizeof(TReqHead));
        m_dwVersion  = T_VERSION;
    }
};

// 应答报文头
struct TReplyHead
{
    DWORD m_dwPacketSize;   //返回包大小
    DWORD m_dwVersion;      //请求包版本号
	WORD  m_wType;          //交易类型(参照原来XDCOMM.H中的交易码定义)
    
    short m_nReturnCode;    //返回码
    TCHAR m_szErrMsg[80];   //返回信息

    TCHAR m_szID[32];       //本次通讯唯一不变ID,一般是资金帐号
    TCHAR m_szSession[32];  //用来保存从接口返回信息
    
    TReplyHead()
    {
        memset(this, 0, sizeof(TReplyHead));
        m_dwVersion = T_VERSION;
    }
};



//************************************************************************* 
// 买入、卖出请求 -  所有请求的都需要的数据
struct TReqTrade
{
    TReqHead    m_hd;
    TCHAR       m_cSetCode;         //市场代码
    TCHAR       m_cOption;          //一些参数      ‘0’代表普通交易，‘1’代表批量交易
    TCHAR       m_szCode[16];       //交易股票代码
    long        m_lAmount;          //交易总数量
    double      m_fPrice;           //交易价格
    TCHAR       m_szAccount[32];    //交易帐号，可以是股东帐号，也可以是银行的帐号
    TCHAR       m_szOther[16];      //其他数据：存放到CXiadanRequest2::m_szNewPwd
	TCHAR		m_szGdxm[16];		//股东姓名

    //批量用
    long        m_lStart;           //起始帐号
    long        m_lZHNumber;        //使用帐号数
    long        m_lEvery;           //单笔数量，卖出时代表单笔最大卖出
    TReqTrade()
    {
        memset(this, 0, sizeof(TReqTrade));
        m_hd.m_dwPacketSize = sizeof(TReqTrade);
    }
};

struct TReplyTrade
{
	TReplyHead  m_hd;
    TCHAR       m_szHTBH[32];         //查询数据
};

//************************************************************************* 
// 查询请求
struct TReqQuery
{
    TReqHead    m_hd;
    TCHAR       m_cSetCode;         //市场代码
    TCHAR       m_szAccount[32];    //查询所需要的帐号
	TCHAR       m_szStockCode[7];   //股票代码
    TCHAR       m_cOption;          //一些参数
    TCHAR       m_szBeginDate[9];
    TCHAR       m_szEndDate[9];
	TCHAR		m_szGDXM[32];		//某些银行查询资金需要密码;查询需要的开始终止页码
    TReqQuery()
    {
        memset(this, 0, sizeof(TReqQuery));
    }
};


struct TReplyQuery
{
    TReplyHead  m_hd;
    TCHAR       m_cData;         //查询数据		(资金余额比较特殊，请注意相关代码 by wsq)
};

struct TZiJinYuEInfo			//资金余额查询返回数据
{
	char   m_szKyye[20];		//可用余额，为向下兼容用，应确保以'\0'结尾

	char   m_cCurrency;			//币种
	double m_fZJYE;				//资金余额
	double m_fDJYE;				//冻结余额
	double m_fCXYE;				//撤消余额
	double m_fHZYE;				//回转余额
	double m_fKYYE;				//可用余额
	double m_fZzc;				//总资产

	TZiJinYuEInfo()
	{
		memset(this, 0, sizeof(TZiJinYuEInfo));
	}
};


struct TStockInfo
{
	long	m_lCanbuy;			//可买量(单位:股)
	float	m_fLimit;			//涨跌停板限制
	TCHAR   m_szStockPYJC[5];	//拼音简称
	TCHAR   m_cCodeType;		//证券类型
	TCHAR	m_szStockCode[7];	//证券代码
	double	m_fPrevClose;		//前收盘
	double	m_fOpen;			//今开盘
	double	m_fMaxPrice;		//最高价
	double	m_fMinPrice;		//最低价
	long	m_lTotal;			//成交量(单位:股)
	double	m_fMoney;			//成交金额(单位:元)
	long	m_lOptions;			//某些选项
	double	m_fKYYE;			//可用资金余额
};
 

struct TStockNowOld
{	
	TCHAR           m_szStockName[9];       //股票名称
	double			m_fNewPrice;			//最新价
	double			m_fSH_Index_Price;		//上证价格
	double			m_fSH_Index_Money;		//上证成交金额
	long			m_fSH_Index_Volume;		//上证成交量
	double			m_fSZ_Index_Price;		//深证价格
	double			m_fSZ_Index_Money;		//深证成交金额
	long			m_fSZ_Index_Volume;		//深证成交量
	double			m_fPrice[6];			//买1-3价,卖1-3
	long			m_lCount[6];			//买量1-3,卖量1-3	
	char            m_cIsPeishou;           //是否是配售股票0不是，1是
	TStockNowOld()
	{
		memset(this, 0, sizeof(TStockNowOld));
	}
};

struct TStockNow : public TStockNowOld
{
	double			m_fAddPrice[4];			//买4-5价,卖4-5
	long			m_lAddCount[4];			//买量4-5,卖量4-5
	TStockNow()
	{
		memset(this, 0, sizeof(TStockNow));
	}
};

struct TReplyQryStock
{
    TReplyHead  m_hd;
	TStockInfo  m_si;
	TStockNow   m_sn;
};

//************************************************************************* 
// 其它请求 -  既不是买卖委托，也不是查询的请求，比如撤单、修改密码等

#define PT_GTMM			'0'			//柜台密码
#define PT_TXMM			'1'			//通讯密码
#define PT_ZZMM			'2'			//转帐密码
#define PT_ZJMM			'3'			//资金密码

struct TReqOther
{
    TReqHead    m_hd;
    TCHAR       m_szAccount[32];	//交易帐号，可以是股东帐号，也可以是银行的帐号
    TCHAR       m_cSetCode;			//市场代码

    TCHAR       m_szHTBH[16];		//撤单：    合同编号

	TCHAR		m_cPwdType;			//修改密码：要修改的密码类别 例如：PT_GTMM 柜台密码
									//注意修改通讯时，新旧密码都需要先digest再传进来
    TCHAR       m_szPwdOld[16];		//修改密码：旧密码
    TCHAR       m_szPwdNew[16];		//修改密码：新密码	

	double		m_fMoney;			//银证转帐：转帐金额
	TCHAR		m_szPwdYZZZ[32];	//银证转帐：银证转帐密码

    TCHAR       m_szOther[16];		//其他数据：修改转帐密码和资金密码时，存放银行代码
	TCHAR		m_szSFZHM[32];		//身份证号码
	TCHAR		m_szBankAccount[32];//银行帐户

    TReqOther()
    {
        memset(this, 0, sizeof(TReqOther));
        m_hd.m_dwPacketSize = sizeof(TReqOther);
    }
};

struct TReplyOther
{
	TReplyHead  m_hd;
    TCHAR       m_szHTBH[32];		//合同编号
    TCHAR       m_szOther[16];		//其他数据：登录时存放股东姓名
};


struct TReqLongData
{
	TReqHead m_hd;
	short	 m_nSize;		//数据长度
	void*	 m_pszData;	//数据指针
};

struct TReplyLongData
{
	TReplyHead	m_hd;
	long		m_nSize;	//数据长度
	char		m_szData[1];//数据
};

////////////////统计请求
struct TReqTongJi
{
	TReqHead m_hd;
	char m_flag;             //         '1'是实时的时间/人数分布统计 
	                         //请求类型 '2'是在线时间长短/人数分布统计
	                         //         'E'是错误标记,错误信息放在m_strNum中
	char m_day[10];          //查询日期
	char m_startTime[10];    //统计起始日期
	char m_endTime[10];      //统计结束日期
	int  m_ntime;            //统计时间间隔（以分钟计算）
	int  m_nNum;             //记录条数
	char m_strNum[100];      //统计完后的在线人数，以;间隔，#结束 例：20;30;40;50;#
	long m_nstart;           //查询开始时间
    long m_nend;             //查询结束时间

	TReqTongJi()
	{
      memset(this,0x0,sizeof(TReqTongJi));
	}
};

struct TReplyTongJi
{
	TReplyHead	m_hd;
	char m_strNum[100];        //统计完后的在线人数，以;间隔，#结束 例：20;30;40;50;#
	TReplyTongJi()
	{
      memset(this,0x0,sizeof(TReplyTongJi));
	}
};
#ifdef __cplusplus
extern "C" {
#endif

// Init Commucation Data At First
int TCommInit(TCHAR *szInit);

int TCommFree();

// Connect Remote Server, Make Connection.
// Return connect ID, If failed ID=0
DWORD TCommConnect(TConnectInfo *p, const char* pszServerName = NULL); 

DWORD TBindCertConnect(TConnectInfo *p, const char* pszCertName, const char* pszServerName = NULL);		

// Send Transaction Packet
int TCommSendReq(DWORD dwConnectID, void *pPacket, int cbSize);

// Disconnect Commucation
int TCommDisconnect(DWORD dwConnectID); 

// 设置主站参数
int TCommSetup(const TCHAR* pBuffer);

// 得到配置信息
int TCommGetSetting(long lOperator, const TCHAR* pszParam, TCHAR* pBuf, int nLen);

//SSL
BOOL TSSLCrypt(BOOL bNeedCert);

//获取证书列表
int TGetCertNameList(char* pszCertNameList, int nSize);

//绑定证书
int TFindCert(LPCTSTR pszFilter, LPCTSTR pszPass);

#ifdef __cplusplus
}
#endif 

#endif