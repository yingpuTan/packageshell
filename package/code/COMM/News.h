
#if !defined(__NEWS__H__)
#define __NEWS__H__

#pragma pack(1)

#define USER_NEWS_MSG     WM_USER + 10001  // 新闻传送
#define USER_NEWSASK_MSG  WM_USER + 10002  // 新闻请求
#define USER_NEWSDELETE_MSG  WM_USER + 10003  // 删除新闻

struct PAGEINFO
{
	int nStart;
	int	nEnd;
};

struct NewsAsk
{
	short nType;
	short nLen;
};

// 表格
#define LVEX_NONE				0xFF
#define LVEX_CASE				0
#define LVEX_NOCASE				1
#define LVEX_NUM				2
#define LVEX_TIME				3
#define LVEX_NOSORT				4
#define LVEX_LAST				4	//increment this if you add more types

#define	COL_NONO		0x1000
#define	COL_IMAGE		0x2000
#define	COL_UNDELINE	0x4000
#define	COL_SYMBOL		0x8000

struct ADDPKLINE_ASK
{
	CodeInfo	pCode;
	int			nType;
	char		cTech[10];
	long		lColor;
	BOOL		bChuQuan;
	BOOL		bValidate;
};

struct ADDPKLine_Switch  // 增加k线选项
{
	BOOL  bPKLine;
	BOOL  bAVG1;
	BOOL  bAVG2;
	BOOL  bAVG3;
	ADDPKLine_Switch()
	{
		memset(this,0,sizeof(ADDPKLine_Switch));
	}
};

struct ADDPKLine_Ask_Config
{
	unsigned char	 PacketIndex;
	int				 nAddPos;
	int				 nDestPos;

};

//
#ifndef S_MulQuantitySequence
#define S_MulQuantitySequence
struct CMulQuantitySequence
{
	int m_nSize;
	int m_nStart;
	long m_lReference;
	long m_lMax;
	long m_lMin;
	int m_nSeqs;
	long **m_ppValues;
};
#endif

#pragma pack()

#endif // !defined(__NEWS__H__)
