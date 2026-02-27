// DataTrans.cpp: implementation of the CDataTrans class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DataTrans.h"
#include "hexinxml.h"
#include "tools.h"
#include "xdcomm.h"
#include "defines.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CMapDWordToString CDataTrans::m_mapID;
CString CDataTrans::m_str3Mask;

BOOL CDataTrans::DWordToString(WORD dwType, WORD dwData, CString& strData)
{
	DWORD dwKey = MAKELONG(dwType, dwData);
	TCHAR *pValue = NULL;
	if(m_mapID.Lookup(dwKey, pValue))
	{
		strData = pValue;
		return TRUE;
	}
	return FALSE;
}

void CDataTrans::Init()
{
	if(!m_mapID.IsEmpty())
	{
		return;
	}
	m_mapID.InitHashTable(29);

#ifdef _DEBUG
	WORD dwType[3];
	dwType[0] = WT_REQUESTSIGN;
	dwType[1] = WT_CZLB;
	dwType[2] = WT_FIELD_NAME;
	BOOL bHaveSameSection = FALSE;
	for(int i=0; i<3; i++)
	{
		for(int j=0; j<3; j++)
		{
			if(i != j && dwType[i] == dwType[j])
			{
				bHaveSameSection = TRUE;
			}
		}
	
	}
	ASSERT(!bHaveSameSection);
#endif

	//请求状态
	m_mapID.SetAt(MAKELONG(WT_REQUESTSIGN, RE_READY),	_tcsdup(TEXT("尚未执行")));
	m_mapID.SetAt(MAKELONG(WT_REQUESTSIGN, RE_SENDING), _tcsdup(TEXT("正在执行")));
	m_mapID.SetAt(MAKELONG(WT_REQUESTSIGN, RE_SUCCESS), _tcsdup(TEXT("请求成功")));
	m_mapID.SetAt(MAKELONG(WT_REQUESTSIGN, RE_FAILED),	_tcsdup(TEXT("请求失败")));
	
	//操作类别
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_QU_STOCKINFO),	_tcsdup(TEXT("取实时行情")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_WEITUO_MAIRU),	_tcsdup(TEXT("买入")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_WEITUO_MAICHU),	_tcsdup(TEXT("卖出")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_CHEXIAO),		_tcsdup(TEXT("撤单")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_QU_ZIJINYUE),	_tcsdup(TEXT("查资金余额")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_GUPIAO),	_tcsdup(TEXT("查询股票")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_CHENGJIAO),	_tcsdup(TEXT("查询成交")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_WEITUO),	_tcsdup(TEXT("查询委托")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_BANK),	_tcsdup(TEXT("查询银行")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_ACCOUNT),	_tcsdup(TEXT("查询帐号")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_DZD),		_tcsdup(TEXT("查对帐单")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JGD),		_tcsdup(TEXT("查交割单")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_ZJMX),	_tcsdup(TEXT("查资金明细")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_ZQLS),	_tcsdup(TEXT("查证券流水")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_GRXX),	_tcsdup(TEXT("查个人信箱")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_ZZC),		_tcsdup(TEXT("查总资产")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_XGPH),	_tcsdup(TEXT("查新股配号")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_YHLS),	_tcsdup(TEXT("查银行流水")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_GPLS),	_tcsdup(TEXT("查股票历史")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_ZZBF),	_tcsdup(TEXT("查主站并发")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JJ),		_tcsdup(TEXT("查基金余额")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JJWT),	_tcsdup(TEXT("查基金委托")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JJCJ),	_tcsdup(TEXT("查基金成交")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JJGG),	_tcsdup(TEXT("查基金公告")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_NEW_QU_JJINFO),	_tcsdup(TEXT("查基金信息")));

	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MAIRU),		_tcsdup(TEXT("主站买入")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MAICHU),	_tcsdup(TEXT("主站卖出")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_SQGD),		_tcsdup(TEXT("申请股东")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_SQZJ),		_tcsdup(TEXT("申请资金")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_CHEXIAO),	_tcsdup(TEXT("主站撤销")));
	//m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_KSQGD),	_tcsdup(TEXT("查可申请股东")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_SQGD),	_tcsdup(TEXT("查申请股东")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_SQZJ),	_tcsdup(TEXT("查申请资金")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_DUORIWT),_tcsdup(TEXT("查多日委托")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_ZSZYWT),	_tcsdup(TEXT("查止损止赢委托")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_QU_DETAIL),	_tcsdup(TEXT("查询记录明细")));
	
	//以下是字段名称，摘自Sxiadan项目的TableQueryList.cpp
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZQDM),			_tcsdup(_T("证券代码")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZQMC),			_tcsdup(_T("证券名称")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RIQI),			_tcsdup(_T("日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_NOTE),			_tcsdup(_T("备注")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GDZH),			_tcsdup(_T("股东帐户")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GDXM),			_tcsdup(_T("股东姓名")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_JYS),			_tcsdup(_T("交易市场")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CZLB),			_tcsdup(_T("操作")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FSJE),			_tcsdup(_T("发生金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FSSL),			_tcsdup(_T("发生数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_YE),		_tcsdup(_T("资金余额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_DJJE),		_tcsdup(_T("冻结金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_CXJE),		_tcsdup(_T("撤消金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_HZJE),		_tcsdup(_T("回转金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_KYYE),		_tcsdup(_T("可用金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_YE),		_tcsdup(_T("股票余额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_DJSL),		_tcsdup(_T("冻结数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_HZSL),		_tcsdup(_T("回转数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_CXSL),		_tcsdup(_T("撤消数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_KYYE),		_tcsdup(_T("可用余额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_MRJG),		_tcsdup(_T("成本价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_MRCB),		_tcsdup(_T("成本金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_ZXJG),		_tcsdup(_T("市价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_SZ),		_tcsdup(_T("市值")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_WTSL),		_tcsdup(_T("委托数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_WTJG),		_tcsdup(_T("委托价格")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WTSL),			_tcsdup(_T("委托数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WTJG),			_tcsdup(_T("委托价格")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_CJSL),		_tcsdup(_T("成交数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_CJJG),		_tcsdup(_T("成交均价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_CJBH),		_tcsdup(_T("成交编号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_CJJE),		_tcsdup(_T("成交金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FY_SXF),		_tcsdup(_T("手续费")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FY_YHF),		_tcsdup(_T("印花税")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FY_QTZF),		_tcsdup(_T("其他杂费")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_HTBH),			_tcsdup(_T("合同编号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MDSL),			_tcsdup(_T("每单数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_BK_CODE),		_tcsdup(_T("银行代码")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_BK_NAME),		_tcsdup(_T("银行名称")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WT_RQ),		_tcsdup(_T("委托日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WT_SJ),		_tcsdup(_T("委托时间")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CJ_RQ),		_tcsdup(_T("成交日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CJ_SJ),		_tcsdup(_T("成交时间")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_LS_RQ),		_tcsdup(_T("日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_LS_ZY),		_tcsdup(_T("摘要")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_LS_JF),		_tcsdup(_T("借方(收入)")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_LS_DF),		_tcsdup(_T("贷方(支出)")));

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_PROFIT),	_tcsdup(_T("盈亏")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GPB_JYRI),		_tcsdup(_T("结余日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GPB_SYJY),		_tcsdup(_T("上月结余")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GPB_DRFSB),	_tcsdup(_T("当日发生买")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GPB_DRFSS),	_tcsdup(_T("当日发生卖")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WT_FANGSHI),	_tcsdup(_T("委托方式")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZHMC),			_tcsdup(_T("帐户名称")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_QCSL),		_tcsdup(_T("期初数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_QMSL),		_tcsdup(_T("期末数量")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_QCZJ),		_tcsdup(_T("期初资金余额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CJ_CJBS),		_tcsdup(_T("成交笔数")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_XX_XXNR),		_tcsdup(_T("详细内容")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_XX_ZT),		_tcsdup(_T("主题")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_BCJE),		_tcsdup(_T("本次金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_BCYE),		_tcsdup(_T("余额")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_BBJ),		_tcsdup(_T("保本价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CJ_PH),		_tcsdup(_T("起始配号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GP_SJSL),		_tcsdup(_T("清算数量")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_LSH),		_tcsdup(_T("流水号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FY_GHF),		_tcsdup(_T("过户费")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MK_CODE),		_tcsdup(_T("市场代码")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MK_CODELEN),	_tcsdup(_T("代码长度")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MK_DEFAULT),	_tcsdup(_T("缺省市场")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MK_KEYCODE),	_tcsdup(_T("关键代码")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_SCMC),			_tcsdup(_T("市场名称")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CURRENCY),		_tcsdup(_T("货币单位")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_OPTION),		_tcsdup(_T("接口设置")));

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ISMAINACCOUNT), _tcsdup(_T("是否主帐号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_JIESUANJIA),	_tcsdup(_T("结算价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_JINGJIA),		_tcsdup(_T("净价")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_YJLIXI),		_tcsdup(_T("应计利息")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_SHUIFEI),		_tcsdup(_T("税费")));

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ST_ZSZ),		_tcsdup(_T("总市值")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJ_ZCC),		_tcsdup(_T("总资产")));
	

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_BK_OPTION),	_tcsdup(_T("银行选项")));

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_CODE),			_tcsdup(_T("基金代码")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_NAME),			_tcsdup(_T("基金名称")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_BUY_PRICE),	_tcsdup(_T("申购价格")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_SALE_PRICE),	_tcsdup(_T("赎回价格")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_MIN_SGJE),		_tcsdup(_T("最小申购金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_MIN_RGJE),		_tcsdup(_T("最小认购金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_MIN_SHSL),		_tcsdup(_T("最小赎回数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_JJZJE),		_tcsdup(_T("基金总金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_STATE),		_tcsdup(_T("基金状态")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_JJJZ),			_tcsdup(_T("基金净值")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_DQFE),			_tcsdup(_T("当前份额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_JJZH),			_tcsdup(_T("基金帐号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_JJFE),			 _tcsdup(_T("基金份额")));
			
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_GGBT),			_tcsdup(_T("公告标题")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_GGRQ),			_tcsdup(_T("公告日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_GGNR),			_tcsdup(_T("公告内容")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_JJGS),			_tcsdup(_T("基金公司")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, JJ_YWZL),			_tcsdup(_T("业务种类")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_ZJZH),			_tcsdup(_T("资金帐号")));	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_DEPTNAME),		_tcsdup(_T("营业部")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_IP	),			_tcsdup(_T("主站地址")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_COMMID	),		_tcsdup(_T("连接ID")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_PORT),			_tcsdup(_T("端口号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_CRYPT),		_tcsdup(_T("加密协议")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GDZHSIGN),		_tcsdup(_T("帐号标识")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_NUMBER	),		_tcsdup(_T("序号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_REQUESTSIGN),	_tcsdup(_T("请求标志")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RE_TIME),		_tcsdup(_T("请求时间")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_AN_TIME),		_tcsdup(_T("应答时间")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_REQUEST_ID),	_tcsdup(_T("请求ID")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_DATE_BEGIN),	_tcsdup(_T("起始日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_DATE_END),		_tcsdup(_T("中止日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_PAGE_NUM),		_tcsdup(_T("请求页面")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_BK_ZZJE),		_tcsdup(_T("转帐金额")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_YKBL),			_tcsdup(_T("盈亏比例(%)")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GZBZQ_KYSL),	_tcsdup(_T("标准券可用数")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_GZBZQ_LBSM),	_tcsdup(_T("标准券类别")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_YX_QSRQ),		_tcsdup(_T("有效起始日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_YX_JZRQ),		_tcsdup(_T("有效截止日期")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_LICENCE),		_tcsdup(_T("用户协议")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_MK_SJWT),		_tcsdup(_T("市价委托")));
	
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RZFZ),	_tcsdup(_T("融资负债")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RQFZ),	_tcsdup(_T("融券负债")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_HKFS),	_tcsdup(_T("还款方式")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RZED),	_tcsdup(_T("融资额度")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RQED),	_tcsdup(_T("融券额度")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_YYRZ),	_tcsdup(_T("预约融资")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_DBZC),	_tcsdup(_T("担保资产")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_FZZE),	_tcsdup(_T("负债总额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_BRFH),	_tcsdup(_T("本日返还")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_BRRQ),	_tcsdup(_T("本日融券")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RQXE),	_tcsdup(_T("融券限额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_RZXE),	_tcsdup(_T("融资限额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_ZKBL),	_tcsdup(_T("折扣比率")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_ZCGD),	_tcsdup(_T("转出股东")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_ZRGD),	_tcsdup(_T("转入股东")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_HZFX),	_tcsdup(_T("划转方向")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_HZSL),	_tcsdup(_T("划转数量")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_LX),		_tcsdup(_T("利息")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_FY),		_tcsdup(_T("费用")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_RZRQ_KYBZJ),	_tcsdup(_T("交易所可用保证金")));

	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_WT_DDLX),		_tcsdup(_T("订单类型")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_INIT_DATE),	_tcsdup(_T("初始化日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_SQBH),			_tcsdup(_T("申请编号")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_JJ_SGJE),		_tcsdup(_T("申购金额")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FUND_DATE),	_tcsdup(_T("扣款日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_DEAL_DATE),	_tcsdup(_T("处理日期")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_DEAL_FLAG),	_tcsdup(_T("处理标志")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FAIL_TIME),	_tcsdup(_T("累计失败次数")));
	m_mapID.SetAt(MAKELONG(WT_FIELD_NAME, WT_FAIL_TIME_ZJ),	_tcsdup(_T("失败次数")));
	
	////短信
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MG_CON),		_tcsdup(_T("短信定制")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MG_CANCEL),		_tcsdup(_T("短信取消")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MG_QUERRY),		_tcsdup(_T("短信业务查询")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MG_REGEDIT),	_tcsdup(_T("短信手机注册")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_CHECK_REG),	_tcsdup(_T("查询短信手机注册")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, WT_PAGE_NUM),			_tcsdup(_T("请求页面")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_CANCEL_REG),	_tcsdup(_T("注销手机注册")));
    m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_MODIFY_REG),	_tcsdup(_T("修改短信注册信息")));
    m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_RETURN_REG),	_tcsdup(_T("手机短信呼入")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_SCAN_CJHB),	_tcsdup(_T("扫描成交回报")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HDDB_MG_SCAN_HQDZ),	_tcsdup(_T("行情定制扫描")));
	m_mapID.SetAt(MAKELONG(WT_CZLB, XT_HXDB_MG_HQ_QUERRY),	_tcsdup(_T("查询行情定制内容")));
	
	//其它数据初始化
	m_str3Mask = AfxGetApp()->GetProfileString("system", "WT_3Mask", "1846*;1847*;500*");
	AfxGetApp()->WriteProfileString("system", "WT_3Mask", m_str3Mask);
}

void CDataTrans::Free()
{
	if(!m_mapID.IsEmpty())
	{
		POSITION pos = m_mapID.GetStartPosition();
		DWORD wKey;
		TCHAR* pValue = NULL;
		while(pos)
		{
			pValue = NULL;
			m_mapID.GetNextAssoc(pos, wKey, pValue);
			if(pValue != NULL)
			{
				free(pValue);
			}
		}
		m_mapID.RemoveAll();	
	}
}

int CDataTrans::ChangeDBFToTableFile(void *pBuffer, int nCount, 
									 CTableFile *pTable, DWORD dwTableID,
									 BOOL bSaveHide/* = TRUE*/)
{
	if(pBuffer == NULL || nCount <= 0 || pTable == NULL)
	{
		return -1;
	}
	DbFileFlag* pHead = (DbFileFlag*)pBuffer;
	if(memcmp(pHead->m_szFlag, "hd1.0", sizeof(pHead->m_szFlag)))
	{
		return -1;
	}
	int nTotalSize = pHead->m_nHeadSize + pHead->m_lRecordSum * pHead->m_nRecordLen;
	if(nTotalSize > nCount || pHead->m_nField <= 0)
	{
		return -1;
	}
	
	DbFieldName* pFieName = (DbFieldName*)((char*)pHead + pHead->m_nHeadSize - 
				pHead->m_nField * sizeof(DbFieldName));
				
	ListColInfo* pcol = new ListColInfo[pHead->m_nField];
	memset(pcol, 0, sizeof(ListColInfo)*pHead->m_nField);
	if(pcol == NULL)
	{
		ASSERT(FALSE);
		return -1;
	}
	int   nKeyCount = 0;
	void* pValue = NULL;
	CString strName;
	DbFieldName* pFieldName = (DbFieldName*)((char*)pHead + pHead->m_nHeadSize - pHead->m_nField*sizeof(DbFieldName));
	for(int j = 0, i = 0; j < pHead->m_nField; j++)			
	{
//		if(j == 0 && (pHead->m_dfDescr[j].m_nType&~SF_TYPE_MASK) == WT_NOTE && (pHead->m_dfDescr[j].m_cFormat&DD_HIDE))//恒生接口辛勤加了这个index字段，会和正常的WT_NOTE冲突
//		{
//			continue;
//		}

		if((pHead->m_dfDescr[j].m_cFormat & DD_HIDE) && !bSaveHide)
			continue;
		
		strName.Empty();
		pcol[i].m_dwColID = pHead->m_dfDescr[j].m_nType & ~SF_TYPE_MASK;
		if(!DWordToString(WT_FIELD_NAME, (unsigned short)pcol[i].m_dwColID, strName))
		{
			if(pHead->m_dfDescr[j].m_cFormat & DD_FIELD_NAME)
			{
				pFieldName[j].m_szFieldName[DF_FIELD_NAME -1] = 0;
				strName.Format("%s", pFieldName[j].m_szFieldName);
			}
		}
		sprintf(pcol[i].m_szColName, "%s", strName.Left(sizeof(pcol[i].m_szColName)-1));
								
		pcol[i].m_fmt = LVCFMT_LEFT;
		if(pHead->m_dfDescr[j].m_cFormat & DD_RIGHT)
		{
			pcol[i].m_fmt = LVCFMT_RIGHT;
		}
		else if(pHead->m_dfDescr[j].m_cFormat & DD_CENTER)
		{
			pcol[i].m_fmt = LVCFMT_CENTER;
		}

		pcol[i].m_cWidth = (pHead->m_dfDescr[j].m_cLength >> 4) & 0x0F;
		pcol[i].m_cDecimal = pHead->m_dfDescr[j].m_cLength & 0x0F;

		short nType = pHead->m_dfDescr[j].m_nType & SF_TYPE_MASK;
		if((nType == DTE_CHAR) || (nType == DTE_STRING))
		{
			pcol[i].m_wDataType = FDT_STRING;				
			pcol[i].m_wDataLen = pHead->m_dfDescr[j].m_cLength+1;

			pcol[i].m_cWidth = pHead->m_dfDescr[j].m_cLength;
			pcol[i].m_cDecimal = 0;
		}
		else if(nType == DTE_MEMO)
		{
			pcol[i].m_wDataType = FDT_DWORD;								
		}
		else if(nType == DTE_DOUBLE)
		{				
			pcol[i].m_wDataType = FDT_DOUBLE;												
		}
		else if(nType == DTE_LONG  || nType == DTE_DATETIME)
			pcol[i].m_wDataType = FDT_DWORD;
		
		
		if(pHead->m_dfDescr[j].m_cFormat & DD_KEY)
		{
			pcol[i].m_wDataType |= FDT_KEY;
			nKeyCount++;
		}
		
		if(pHead->m_dfDescr[j].m_cFormat & DD_HIDE)
			pcol[i].m_bIsHide = TRUE;
		else
			pcol[i].m_bIsHide = FALSE;

		
//		if(strName.IsEmpty())
//		{
//			pcol[i].m_bIsHide = TRUE;
//		}		

		pcol[i].m_nIndex = i;
		i++;
	}

	if(i <= 0)
		return -1;

	/*
	if(nKeyCount <= 0)
	{
		for(int m = 0; m < i; m++)
			pcol[m].m_wDataType |= FDT_KEY;
	}
	*/
	DataListHead head = {FTABLE_FLAG, dwTableID, FDT1_VERSION, 
		sizeof(DataListHead)+i * sizeof(ListColInfo), 0, i, 0};

	if(!pTable->Create(&head, pcol))
	{
		delete []pcol;
		ASSERT(FALSE);
		return -1;
	}

	unsigned char* pcLength = new unsigned char[pHead->m_nField];
	if(pcLength == NULL)
	{
		ASSERT(FALSE);		
		return -1;
	}
	for(i = 0; i < pHead->m_nField; i++)
	{
		short nType = pHead->m_dfDescr[i].m_nType & SF_TYPE_MASK;
		if((nType == DTE_LONG) || (nType == DTE_DATETIME))
		{
			pcLength[i] = 4;
		}
		else if((nType == DTE_DOUBLE) || (nType == DTE_MEMO))
		{
			pcLength[i] = 8;
		}
		else
		{
			pcLength[i] = pHead->m_dfDescr[i].m_cLength;
		}
		nType = pHead->m_dfDescr[i].m_nType & ~SF_TYPE_MASK;		
	}


	char* pData = (char*)pBuffer + pHead->m_nHeadSize;
	for(i = 0; i < (long)pHead->m_lRecordSum; i++)
	{
		char* pField = pData;
		DWORD dwColID = 0;
		char szTemp[256];
		pTable->ClearRecord();
		for(int j = 0; j < pHead->m_nField; j++)
		{
			if((pHead->m_dfDescr[j].m_cFormat & DD_HIDE) && !bSaveHide)
			{
				pField += pcLength[j];		
				continue;
			}

			dwColID = pHead->m_dfDescr[j].m_nType & ~SF_TYPE_MASK;
			if(dwColID >= 0)
			{
				switch(pHead->m_dfDescr[j].m_nType & SF_TYPE_MASK)
				{
					case DTE_CHAR:
					case DTE_STRING:
					{
						memset(szTemp, 0, sizeof(szTemp));
						memcpy(szTemp, pField, min(pcLength[j], sizeof(szTemp) - 1));
						CString strTemp(szTemp, min(pcLength[j], sizeof(szTemp) - 1));
						int nLen = strTemp.GetLength();
						strTemp.TrimLeft();
						strTemp.TrimRight();

						pTable->SetDataItem(dwColID, strTemp);
						break;
					}
					case DTE_LONG:
					case DTE_DATETIME:
					{
//						if(j == 0 && (pHead->m_dfDescr[j].m_nType&~SF_TYPE_MASK) == WT_NOTE && (pHead->m_dfDescr[j].m_cFormat&DD_HIDE))//恒生接口辛勤加了这个index字段，会和正常的WT_NOTE冲突
//						{
//							break;
//						}
//						else
						{
							pTable->SetDataItem(dwColID, *(long*)pField);							
							break;
						}
					}
					case DTE_DOUBLE:
					{
						pTable->SetDataItem(dwColID, *(double*)pField);							
						break;
					}
					case DTE_MEMO:
					{
						pTable->SetDataItem(dwColID, 0l);							
						break;
					}
				}
			}
			pField += pcLength[j];		
		}
		pData += pHead->m_nRecordLen;

		if(!pTable->Append(TRUE))
		{
			TRACE(_T("Append failed! index = %d\n"), i);
		}
	}
	int nCol = pTable->GetHeadInfo()->m_dwColCount;
	int nRow = pTable->GetHeadInfo()->m_dwRowCount;
	TRACE(_T("Cols = %d; Rows = %d.\n"), nCol, nRow);

	delete []pcol;
	delete []pcLength;
	return pTable->GetHeadInfo()->m_dwRowCount;	
}

void CDataTrans::ViewTable(CTableFile* pTable)
{
/*	CLCTableViewDlg dlg;
	dlg.m_pTable = pTable;
	dlg.DoModal();
*/
}

int CDataTrans::CopyTable(CTableFile* pSource, CTableFile* pDest, 
						  Query* pForceAdd /* = NULL */, int nCount /* = 0 */)
{
	if(pSource == NULL || pDest == NULL)
		return 0;

	if(nCount > 0 && pForceAdd == NULL)
		nCount = 0;

	int nCopyCount = 0;
	int nSCol = pSource->GetHeadInfo()->m_dwColCount;
	if(nSCol <= 0)
		return nCopyCount;
	
	BOOL bOK = pSource->MoveFirst();
	while(bOK)
	{
		pDest->ClearRecord();
		ListColInfo* pInfo = NULL;
		for(int i = 0;i < nSCol; i++)
		{
			pInfo = pSource->GetColInfo(i);
			ListColInfo* pInfo2 = pDest->FindColInfo(pInfo->m_dwColID);
			if(pInfo2 == NULL)
			{
				continue;
			}
			if(pInfo2->m_dwColID == 0)
			{
				TRACE("column id is 0, CopyTable() ignore it\n");
				continue;
			}
			
			CString strData;
			long	lData = 0;
			double  fData = 0.0f;
			pSource->GetDataItem(pInfo->m_dwColID, strData);
			
			if((pInfo2->m_wDataType & FDT_MASK) == FDT_DWORD)
			{
				lData = _atol(strData);
				pDest->SetDataItem(pInfo2->m_dwColID, lData);
			}
			else if((pInfo2->m_wDataType & FDT_MASK) == FDT_DOUBLE)
			{
				fData = _atof(strData);
				pDest->SetDataItem(pInfo2->m_dwColID, fData);
			}
			else if((pInfo2->m_wDataType & FDT_MASK) == FDT_STRING)
			{
				if(pInfo2->m_dwColID == WT_SCMC || pInfo2->m_dwColID == WT_JYS)
				{
					CString strTemp = TransMarketName(strData, MK_NAME);
					if(!strTemp.IsEmpty())
						strData = strTemp;
				}
				pDest->SetDataItem(pInfo2->m_dwColID, strData);
			}
		}
		
		for(int j = 0; j < nCount; j++)
		{
			//这种处理存在问题：如果一些数据表头（分多次才能完成）未形成，那么每次新形成表头都要出问题
			
			ListColInfo * pInfo = pSource->FindColInfo(pForceAdd[j].m_dwColID);
			if(pInfo == NULL)
			{
				if((pForceAdd[j].m_dwMask & FDT_MASK) == FDT_DWORD)
				{			
					pDest->SetDataItem(pForceAdd[j].m_dwColID, (long)pForceAdd[j].m_dwLongData);
				}
				else if((pForceAdd[j].m_dwMask & FDT_MASK) == FDT_DOUBLE)
				{				
					pDest->SetDataItem(pForceAdd[j].m_dwColID, pForceAdd[j].m_fDoubleData);
				}
				else if((pForceAdd[j].m_dwMask & FDT_MASK) == FDT_STRING)
				{
					pDest->SetDataItem(pForceAdd[j].m_dwColID, pForceAdd[j].m_strStringData);
				}
			}
		}

		if(pDest->Append(TRUE))
			nCopyCount++;

		bOK = pSource->MoveNext();
	}
	return nCopyCount;
}

CTableFile* CDataTrans::CombineTable(CTableFile* pDest, CTableFile* pSource, 
									 DWORD dwTableID, /* = 0 */
									 CTableFile* pAddition /* = NULL */, 
									 Query* pForceAdd /* = NULL */, int nCount /* = 0 */)
{
	CTableFile* pNewTable = NULL;
	if(pDest == NULL || pSource == NULL)
		return pNewTable;

	if(pForceAdd == NULL || nCount <=0 || pAddition == NULL)
		nCount = 0;

	unsigned int nSumColCount = pDest->GetHeadInfo()->m_dwColCount 
						+ pSource->GetHeadInfo()->m_dwColCount
						+ nCount;

	ListColInfo* pNewCol = new ListColInfo[nSumColCount];
	if(pNewCol == NULL)
		return pNewTable;

	ZeroMemory(pNewCol, sizeof(ListColInfo) * nSumColCount);

	unsigned int nComColCount = 0;
	unsigned int i = 0;
	for(i = 0;i < nSumColCount; i++)
	{
		ListColInfo* pCol = NULL;
		if(i < pDest->GetHeadInfo()->m_dwColCount)
			pCol = pDest->GetColInfo(i);
		else if(i >= pDest->GetHeadInfo()->m_dwColCount && 
				i < pDest->GetHeadInfo()->m_dwColCount + pSource->GetHeadInfo()->m_dwColCount)		
			pCol = pSource->GetColInfo(i - pDest->GetHeadInfo()->m_dwColCount);
		else
		{
			int nIndex = i - pDest->GetHeadInfo()->m_dwColCount - pSource->GetHeadInfo()->m_dwColCount;
			if(pAddition != NULL)
			{
				pCol = pAddition->FindColInfo(pForceAdd[nIndex].m_dwColID);
				if(pCol != NULL)
					pCol->m_bIsHide = TRUE;
			}
		}

		if(pCol == NULL)
			continue;
		
		BOOL bFinded = FALSE;
		for(unsigned int j = 0; j < nComColCount; j++)
		{
 			if(pNewCol[j].m_dwColID == pCol->m_dwColID)
			{
				bFinded = TRUE;
				break;
			}
		}
		if(!bFinded)
		{
			memcpy(&pNewCol[nComColCount++], pCol, sizeof(ListColInfo));
		}
	}

	if(nComColCount > pDest->GetHeadInfo()->m_dwColCount || 
		(dwTableID != 0 && dwTableID != pDest->GetHeadInfo()->m_dwTableID))
	{
		DataListHead head = {FTABLE_FLAG, dwTableID, FDT1_VERSION, 
			sizeof(DataListHead)+nComColCount * sizeof(ListColInfo), 0, nComColCount, 0};

		pNewTable = new CTableFile();
		if(pNewTable == NULL)
			return pNewTable;
		if(!pNewTable->Create(&head, pNewCol))
		{
			delete pNewTable;
			delete pNewCol;
			return NULL;
		}
	}
	else
	{
		delete pNewCol;
		pNewTable = pDest;
	}

	ASSERT(pNewTable != NULL);

	//Begin Copy Data
	if(pNewTable != pDest)
	{
		CopyTable(pDest, pNewTable, pForceAdd, nCount);
	}
	CopyTable(pSource, pNewTable, pForceAdd, nCount);

	if(pNewTable == pDest)
		return NULL;

	return pNewTable;	
}

CString CDataTrans::TransMarketName(const TCHAR *pszData, int nFlag)
{
	CString strName;
	if(pszData == NULL || nFlag == 0)
		return strName;

	int nMarket = 0;	//1-上海 2－深圳
	int nType   = 0;	//1-A股 2－B股
	CString strData = pszData;
	if(nFlag == MK_CODE)
	{
		TCHAR cCode = strData.GetAt(0);		
		if((cCode & 0x0F) == SC_StockB)
			nType = 2;
		else
			nType = 1;

		if(cCode & SH_Bourse)
			nMarket = 1;
		else if(cCode & SZ_Bourse)
			nMarket = 2;
	}
	else if(nFlag == MK_NAME)
	{
		if(strData.Find(_T("上")) >= 0 || strData.Find(_T("沪")) >= 0)
			nMarket = 1;
		else if(strData.Find(_T("深")) >= 0)
			nMarket = 2;

		if(strData.Find(_T("A")) >= 0 || strData.Find(_T("Ａ")) >= 0)
			nType = 1;
		else if(strData.Find(_T("B")) >= 0 || strData.Find(_T("Ｂ")) >= 0)
			nType = 2;
	}

	if(nMarket == 0 || nType == 0)
		return strName;

	CString strType = _T("Ａ股");
	if(nType == 2)
		strType = _T("Ｂ股");

	CString strMarket = _T("上海");
	if(nMarket == 2)
		strMarket = _T("深圳");

	strName = strMarket + strType;
	return strName;
}

char CDataTrans::TransToSetcode(const TCHAR *pszMarketName)
{
	char cSetcode = '\0';
	CString strName = pszMarketName;
	if(strName.Find(_T("深圳")) >= 0 || strName.Find(_T("深")) >= 0)
	{
		if(strName.Find(_T("Ｂ")) >= 0 || strName.Find(_T("B")) >= 0)
		{
			cSetcode = '4';
		}
		else
		{
			cSetcode = '1';
		}
	}
	else if(strName.Find(_T("上")) >= 0 || strName.Find(_T("沪")) >= 0)
	{
		if(strName.Find(_T("Ｂ")) >= 0 || strName.Find(_T("B")) >= 0)
		{
			cSetcode = '5';
		}
		else
		{
			cSetcode = '2';
		}
	}
	else
	{
		cSetcode = '\0';
	}

	return cSetcode;
}

char CDataTrans::TransToMoneyType(const TCHAR *pszMoneyName)
{
	CString strMoneyName(pszMoneyName);
	if(strMoneyName.Find(_T("人民币")) >= 0)
	{
		return '0';
	}
	else if(strMoneyName.Find(_T("港币")) >= 0)
	{
		return '1';
	}
	else if(strMoneyName.Find(_T("美元")) >= 0)
	{
		return '2';
	}
	else
	{
		return '\0';
	}
}

char CDataTrans::TransToMoneyTypeA(const TCHAR *pszMarketName)
{
	char cSetcode = TransToSetcode(pszMarketName);

	char cMoneyType = '\0';
	switch(cSetcode)
	{
	case '1':
	case '2':
		cMoneyType = '0';
		break;
	case '4':
		cMoneyType = '1';
		break;
	case '5':
		cMoneyType = '2';
		break;
	default:
		cMoneyType = '0';
		break;
	}

	return cMoneyType;
}

CString CDataTrans::TransToMoneyName(char cMoneyType)
{
	CString strMoneyName;

	switch(cMoneyType)
	{
	case '0':
		strMoneyName = _T("人民币");
		break;
	case '1':
		strMoneyName = _T("港币");
		break;
	case '2':
		strMoneyName = _T("美元");
		break;
	default:
//		strMoneyName = _T("未知币种");
		strMoneyName = _T("人民币");
		break;	
	}

	return strMoneyName;
}

CString CDataTrans::TransPrice(double fPrice, char cSetcode, CString strCode)
{
	CString strFormat;
	CString strPrice;
	int nDecimal = TransToDecimal(cSetcode, strCode);
	strFormat.Format("%%.%dlf", nDecimal);
	double fLeft = 0.499;
	for(int i = 0; i < nDecimal; i++)
	{
		fLeft /= 10;
	}
	fPrice += fLeft;
	strPrice.Format(strFormat, fPrice);

	return strPrice;
}

int CDataTrans::TransToDecimal(char cSetcode, CString strCode)
{
	int nDecimal = 0;
	if(cSetcode == '5')
	{
		nDecimal = 3;
	}
	else
	{
		nDecimal = 2;
	}

	if(_mwcstrcmp(m_str3Mask, strCode) == 0)
	{
		nDecimal = 3;
	}

	return nDecimal;
}

BOOL CDataTrans::ChangeTableFileToDBF(CTableFile *pTable, void *&pFile, long &nFileLen)
{
	if(pTable == NULL)
		return FALSE;
	if(!pTable->IsValid())
		return FALSE;

	DbFileFlag head;
	head.m_lRecordSum = pTable->GetHeadInfo()->m_dwRowCount;
	head.m_nField = (unsigned short)pTable->GetHeadInfo()->m_dwColCount;
	head.m_nRecordLen = pTable->GetHeadInfo()->m_wRecordLen;
	head.m_nHeadSize = sizeof(head) + (head.m_nField - 1)*sizeof(DbFieldDescr) + head.m_nField*DF_FIELD_NAME;
	
	nFileLen = head.m_nHeadSize + head.m_lRecordSum*head.m_nRecordLen;
	pFile = new char[nFileLen];
	memset(pFile, 0, nFileLen);
	
	memcpy(pFile, &head, sizeof(head));
	
	DbFieldDescr field;
	int nCol = pTable->GetHeadInfo()->m_dwColCount;
	for(int i = 0; i < nCol; i++)
	{
		memset(&field, 0, sizeof(field));
		ListColInfo* pCol = pTable->GetColInfo(i);
		if(pCol != NULL)
		{
			switch(pCol->m_wDataType & FDT_MASK)
			{
			case FDT_STRING:
				field.m_nType = DTE_CHAR;
				field.m_cLength = (unsigned char)pCol->m_wDataLen;				
				break;
			case FDT_DWORD:
				field.m_nType = DTE_LONG;
				field.m_cLength = pCol->m_wDataLen<<4;
				
				break;
			case FDT_DOUBLE:
				field.m_nType = DTE_DOUBLE;
				field.m_cLength = field.m_cLength<<4;
				field.m_cLength |= pCol->m_cDecimal & 0x0F;
				break;
			default:
				ASSERT(FALSE);
				break;
			}
//			if(pCol->m_cWidth != 0)
// 			{
//				head.m_nRecordLen -= field.m_cLength;
//				field.m_cLength = pCol->m_cWidth;
//				head.m_nRecordLen += field.m_cLength;
// 			}
			field.m_nType  |= (pCol->m_dwColID & 0xFFF);
			switch(pCol->m_fmt)
			{
			case LVCFMT_LEFT:
				field.m_cFormat = DD_LEFT;
				break;
			case LVCFMT_RIGHT:
				field.m_cFormat = DD_RIGHT;
				break;
			case LVCFMT_CENTER:
				field.m_cFormat = DD_CENTER;
				break;
			default:
				ASSERT(FALSE);
				break;
			}
			if(pCol->m_szColName[0] != '\0')
				field.m_cFormat |= DD_FIELD_NAME;

			if(pCol->m_bIsHide)
			{
				field.m_cFormat |= DD_HIDE;
			}
		}
		void* pDest = (char*)pFile + head.m_nHeadSize - nCol*DF_FIELD_NAME - (nCol - i)*sizeof(field);
		memcpy(pDest, &field, sizeof(field));

		pDest = (char*)pFile + head.m_nHeadSize - (nCol - i)*DF_FIELD_NAME;
		ASSERT(sizeof(pCol->m_szColName) >= DF_FIELD_NAME);
		memcpy(pDest, pCol->m_szColName, DF_FIELD_NAME);
	}
	memcpy(pFile, &head, sizeof(head)-sizeof(field));
	ASSERT((long)(head.m_nRecordLen*head.m_lRecordSum + head.m_nHeadSize) <= nFileLen);
	
	int j = 0;
	BOOL bOK = pTable->MoveFirst();
	while(bOK)
	{
		int nOffset = 0;
		for(int k = 0; k < nCol; k++)
		{
			ListColInfo* pCol = pTable->GetColInfo(k);
			void* pDest = (char*)pFile + head.m_nHeadSize + j*head.m_nRecordLen + nOffset;
			switch(pCol->m_wDataType & FDT_MASK)
			{
			case FDT_STRING:
			{
				int nLen = pCol->m_wDataLen;
//				if(pCol->m_cWidth != 0) 
//					nLen = pCol->m_cWidth;
				CString strData = pTable->GetDataItemText(pCol->m_dwColID);
				ASSERT(strData.GetLength() <= nLen);
				strData = strData.Left(nLen);
				memcpy(pDest, strData.GetBuffer(0), strData.GetLength());
				nOffset += nLen;
				break;
			}
			case FDT_DWORD:
			{
				DWORD dwData = pTable->GetDataItemLong(pCol->m_dwColID);
				memcpy(pDest, &dwData, sizeof(DWORD));
				nOffset += sizeof(DWORD);
				break;
			}
			case FDT_DOUBLE:
			{
				double fData = pTable->GetDataItemDouble(pCol->m_dwColID);
				memcpy(pDest, &fData, sizeof(double));
				nOffset += sizeof(double);
				break;
			}
			default:
			{
				ASSERT(FALSE);
				break;
			}
			}
		}
		ASSERT(head.m_nRecordLen == nOffset);

		bOK = pTable->MoveNext();
		j++;
	}
	
	return TRUE;
}

DWORD CDataTrans::TransDBNameToWTID(const TCHAR *pszDBName)
{
	DWORD dwID = 0;

	CString strDBName = pszDBName;
	if(strDBName.Compare("serial_no") == 0) dwID = WT_SERIAL_NO;
	else if(strDBName.Compare("direction")  == 0) dwID = WT_MMLB;
	else if(strDBName.Compare("entrust_no") == 0) dwID = WT_HTBH;
	else if(strDBName.Compare("stockcode")  == 0) dwID = WT_ZQDM;
	else if(strDBName.Compare("stockname")  == 0) dwID = WT_ZQMC;
	else if(strDBName.Compare("stocker")    == 0) dwID = WT_GDZH;
	else if(strDBName.Compare("marketname") == 0) dwID = WT_JYS;
	else if(strDBName.Compare("account")    == 0) dwID = WT_ZJZH;
	
	if(dwID <= SM_WT_BEGIN)
	{
		dwID = 0;
	}

	return dwID;
}

BOOL CDataTrans::TransDBFToXML(void *pBuffer, int nCount, CXMLElement* pParent)
{
	if(pBuffer == NULL || nCount <= 0)
	{
		return -1;
	}
	DbFileFlag* pHead = (DbFileFlag*)pBuffer;
	if(memcmp(pHead->m_szFlag, "hd1.0", sizeof(pHead->m_szFlag)))
	{
		return -1;
	}
	int nTotalSize = pHead->m_nHeadSize + pHead->m_lRecordSum * pHead->m_nRecordLen;
	if(nTotalSize > nCount || pHead->m_nField <= 0)
	{
		return -1;
	}

	unsigned char* pcLength = new unsigned char[pHead->m_nField];
	if(pcLength == NULL)
	{
		ASSERT(FALSE);		
		return -1;
	}
	for(int i = 0; i < pHead->m_nField; i++)
	{
		short nType = pHead->m_dfDescr[i].m_nType & SF_TYPE_MASK;
		if((nType == DTE_LONG) || (nType == DTE_DATETIME))
		{
			pcLength[i] = 4;
		}
		else if((nType == DTE_DOUBLE) || (nType == DTE_MEMO))
		{
			pcLength[i] = 8;
		}
		else
		{
			pcLength[i] = pHead->m_dfDescr[i].m_cLength;
		}
		nType = pHead->m_dfDescr[i].m_nType & ~SF_TYPE_MASK;		
	}


	CXMLElement* pRoot = pParent->AppendChildElement("list");

	pRoot->SetAttribute(_T("Columns"), (int)pHead->m_nField);
	pRoot->SetAttribute(_T("Rows"), (int)pHead->m_lRecordSum);

	CString strTag;
	CString strFormat;
	CString strItem;
	char* pData = (char*)pBuffer + pHead->m_nHeadSize;
	for(i = 0; i < (long)pHead->m_lRecordSum; i++)
	{
		char* pField = pData;
		DWORD dwColID = 0;
		char szTemp[256];
		
		CXMLElement* pElement = pRoot->AppendChildElement(_T("item"));
		if(pElement == NULL)
		{
			continue;
		}

		CXMLElement* pChild = NULL;
		pElement->SetAttribute(_T("Index"), i);	

		for(int j = 0; j < pHead->m_nField; j++)
		{
			/*
			if((pHead->m_dfDescr[j].m_cFormat & DD_HIDE) && !bSaveHide)
			{
				pField += pcLength[j];		
				continue;
			}
			*/

			dwColID = pHead->m_dfDescr[j].m_nType & ~SF_TYPE_MASK;
			strTag.Format(_T("D_%d"), dwColID);

			if(dwColID >= 0)
			{
				switch(pHead->m_dfDescr[j].m_nType & SF_TYPE_MASK)
				{
					case DTE_CHAR:
					case DTE_STRING:
					{
						memset(szTemp, 0, sizeof(szTemp));
						memcpy(szTemp, pField, min(pcLength[j], sizeof(szTemp) - 1));
						CString strTemp = szTemp;
						strTemp.TrimLeft();
						strTemp.TrimRight();											

						pElement->AppendChildElement(strTag, strTemp);
						break;
					}
					case DTE_LONG:
					case DTE_DATETIME:
					{
						strItem.Format(_T("%d"), *(long *)pField);
						pElement->AppendChildElement(strTag, strItem);							
						break;
						
					}
					case DTE_DOUBLE:
					{
						strFormat.Format(_T("%%0.%df"), pHead->m_dfDescr[j].m_cLength & 0x0F);
						strItem.Format(strFormat, *(double *)pField);	
						pElement->AppendChildElement(strTag, strItem);
						break;
					}
					case DTE_MEMO:
					{
						pElement->AppendChildElement(strTag);							
						break;
					}
				}
			}
			pField += pcLength[j];		
		}
		pData += pHead->m_nRecordLen;

	}
	
	return pHead->m_lRecordSum;
}

BOOL CDataTrans::TransTableToXML(CTableFile *pTable, CXMLElement* pParent, int nDecimal/* = 3*/)
{
	if(pTable == NULL || pParent == NULL)
		return FALSE;

	if(!pTable->MoveFirst())
		return FALSE;

	CXMLElement* pRoot = pParent->AppendChildElement("list");

	pRoot->SetAttribute(_T("Columns"), (int)pTable->GetHeadInfo()->m_dwColCount);
	pRoot->SetAttribute(_T("Rows"), (int)pTable->GetHeadInfo()->m_dwRowCount);

	CString strTag;
	CString strFormat;
	strFormat.Format(_T("%%0.%df"), nDecimal);
	int nColCount = pTable->GetHeadInfo()->m_dwColCount;
	int nItem  = 0;
	do
	{
		CXMLElement* pElement = pRoot->AppendChildElement(_T("item"));
		if(pElement == NULL)
		{
			continue;
		}

		CXMLElement* pChild = NULL;
		pElement->SetAttribute(_T("Index"), nItem);		
		for(int i = 0; i < nColCount; i++)
		{			
			ListColInfo* pInfo = pTable->GetColInfo(i);
			if(pInfo != NULL)
			{
				CString strItem;
				double  fData = 0.0f;
				DWORD	dwData = 0;
				DWORD	dwChgID = 0;
				BOOL    bIsNumber = FALSE;
				if((pInfo->m_wDataType & FDT_MASK) == FDT_DOUBLE)
				{					
					pTable->GetDataItem(pInfo->m_dwColID, fData);

					//写0.0到文件时可能会有问题，2003.9.19 lxm
					if( (fData > 900000000000) || (fData < -900000000000) )
						fData = 0.0;
					
					strItem.Format(strFormat, fData);
					bIsNumber = TRUE;
				}
				else if((pInfo->m_wDataType & FDT_MASK) == FDT_DWORD)
				{
					pTable->GetDataItem(pInfo->m_dwColID, dwData);
					strItem.Format(_T("%d"), dwData);
					bIsNumber = TRUE;
				}
				else 
					pTable->GetDataItem(pInfo->m_dwColID, strItem);
				
				strTag.Format("D_%d", pInfo->m_dwColID);
				pChild = pElement->AppendChildElement(strTag);
				if(pChild != NULL)
				{
					//strItem.TrimLeft();
					//strItem.TrimRight();
					if(strItem.IsEmpty())
						strItem = _T("-");

					if((BYTE)strItem.GetAt(0) < 0x20)
					{
						CString strHex;
						strHex.Format(_T("%%%x"), strItem.GetAt(0));
						strItem = strHex + strItem.Mid(1);
					}
					pChild->SetText(strItem);		
					//pChild->SetAttribute(_T("isNaN"), !bIsNumber);
				}
			}
		}
		
		pChild = pElement->AppendChildElement(_T("Sign"));
		if(pChild != NULL)
		{
			CString strItem;
			strItem.Format(_T("%d"), pTable->GetItemSign());
			pChild->SetText(strItem);
		}
		nItem ++;
	}while(pTable->MoveNext());	

	return nItem;
}
