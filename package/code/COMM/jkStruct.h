
#if !defined(_JKSTRUCT_H_)
#define _JKSTRUCT_H_

#pragma	pack(1)

// JK -> JianKong 监控
#define JKCOMM_FLAG ((unsigned short)0xcfff)

#define JK_LOGIN		0x0001			//登录，验证身份
#define JK_INFO			0x0002			//监控服务主动发送的数据

//监控数据包头
struct JKDataHead
{
	unsigned short	m_nFlag;
	unsigned short	m_nHeadSize;
	unsigned short	m_nType;
	long			m_nId;
	
	JKDataHead()
	{
		memset(this, 0, sizeof(JKDataHead));
		m_nHeadSize = sizeof(JKDataHead);
		m_nFlag = JKCOMM_FLAG;
	}
};

//监控用户端请求包
//登录
struct JKLogin
{
	JKDataHead	m_head;
	
	char	m_szUserID[32];
	char	m_szPassword[32];
	
	JKLogin()
	{
		m_head.m_nType = JK_LOGIN;
		memset(m_szUserID, 0, sizeof(m_szUserID));
		memset(m_szPassword, 0, sizeof(m_szPassword));
	}
};

//监控服务应答数据包

//监控服务主动发送的数据
struct JKServerInfo
{
	JKDataHead	m_head;
	
	char	m_szProjet[32];	//项目名称

	long	m_lSize;			//数据长度
	char	m_szBuffer[1];		//数据，纯文本
								//格式 
								//Name1=Value1;Name2=Value2;... ;\r\n
								//每个数据项用‘；’分开。
								//每行数据用‘\r\n’分开。	
	JKServerInfo()
	{
		m_head.m_nType = JK_INFO;
		
		memset(m_szProjet, 0, sizeof(m_szProjet));
		m_lSize = 0;
	}
};

#pragma	pack()

#endif // _JKSTRUCT_H_