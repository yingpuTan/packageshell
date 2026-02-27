#include "stdafx.h"
#include "smart.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
static char g_CommonUseVar[][9] =
{
	"ZQDM", "HYDM", "DQDM", "O", "H", "L", "C", "V", "ZGS", "GERG", 
	"LDZC", "DTZC", "ZC", "LDFZ", "CQFZ", "GB", "SHLR", "DATE"
};

/////////////////////////////////////////////////////////////////////////////
CString CSmartVariable::AddVariable(CSmartVariable* pNewVariable)
{
	CString strError;
	if(pNewVariable == NULL || !pNewVariable->IsKindOf(RUNTIME_CLASS(CSmartVariable)))
	{
		strError = "输入错误";
		return strError;
	}
	
	CSmartVariable* pVar = GetVariable(pNewVariable->m_szShortName);
	if(pVar != NULL)
	{
		strError.Format("变量名<%s>已存在。", pNewVariable->m_szShortName);
		return strError;
	}
	m_mapVarTable.SetAt(pNewVariable->m_szShortName, pNewVariable);
	return strError;
}

CString CSmartVariable::DeleteVariable(const char* pszVarName)
{
	CString strError;
	CSmartVariable* pVar = GetVariable(pszVarName);
	if(pVar == NULL)
	{
		strError.Format("变量名<%s>不存在。", pszVarName);
		return strError;
	}
	if(pVar->m_nCode < SM_USERS_BEGIN)
	{
		strError.Format("不能删除内部变量<%s>。", pszVarName);
		return strError;
	}
	m_mapVarTable.RemoveKey(pszVarName);
	delete pVar;
	return strError;
}

CSmartVariable* CSmartVariable::GetVariable(const char* pszVarName)
{
	if(pszVarName == NULL || pszVarName[0] == '\0')
	{
		return NULL;
	}
	CObject* pObj = NULL;
	m_mapVarTable.Lookup(pszVarName, pObj);
	return (CSmartVariable*)pObj;
}

POSITION CSmartVariable::GetStartPosition()
{
	return m_mapVarTable.GetStartPosition();
}

CSmartVariable* CSmartVariable::GetNextAssoc(POSITION& rNextPosition, BOOL& bCommon)
{
	CObject* pObj = NULL;
	CString rKey;
	m_mapVarTable.GetNextAssoc(rNextPosition, rKey, pObj);
	bCommon = FALSE;
	if(pObj != NULL)
	{
		int nCommon = sizeof(g_CommonUseVar) / sizeof(g_CommonUseVar[0]);
		for(int i = 0; i < nCommon; i++)
		{
			if(rKey == g_CommonUseVar[i])
			{
				bCommon = TRUE;
				break;
			}
		}
	}
	return (CSmartVariable*)pObj;
}

int CSmartVariable::GetVariableCount()
{
	return m_mapVarTable.GetCount();
}

void CSmartVariable::InitHashTable(int nHash)
{
	m_mapVarTable.InitHashTable(nHash);
}

/////////////////////////////////////////////////////////////////////////////
void InitVaribleTable()
{
	CSmartVariable* pVar;
	//实时行情
	pVar = new CSmartVariable(SM_HQ_OPENPRICE, "O", "开盘价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_HIGHPRICE, "H", "最高价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_LOWPRICE, "L", "最低价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_CLOSEPRICE, "C", "收盘价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_VOLUME, "V", "成交量");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_OUTVOL, "OV", "外盘成交量");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_VOLAMOUNT, "VA", "成交次数");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_OPENVOL, "PV", "开盘成交量");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_ZEROVOL, "ZV", "对倒成交量");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_DATE, "DATE", "日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(SM_HQ_TIME, "T", "当前时间");
	CSmartVariable::AddVariable(pVar);

	//公司简介
	pVar = new CSmartVariable(CJ_ZQDM, "ZQDM", "证券代码");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FDMC, "FDMC", "法定名称");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZCDZ, "ZCDZ", "注册地址");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_BGDZ, "BGDZ", "办公地址");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FRDB, "FRDB", "法人代表");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PHONE, "PHONE", "电话");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FAX, "FAX", "传真");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_EMAIL, "EMAIL", "公司电子邮件");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_WWW, "WWW", "公司网址");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CLRQ, "CLRQ", "成立日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXRQQ, "FXRQQ", "发行起日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXRQZ, "FXRQZ", "发行至日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JGDM, "JGDM", "机构代码");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXFS, "FXFS", "发行方式");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_HYDM, "HYDM", "行业代码");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DQDM, "DQDM", "地区代码");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DDSZ, "DDSZ", "董事长");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZZJL, "ZZJL", "总经理");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZGRS, "ZGRS", "职工人数");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZCZB, "ZCZB", "注册资本");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SDSL, "SDSL", "所得税率");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GSYG, "GSYG", "公司预告");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYFW, "JYFW", "经营范围");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYQK, "JYQK", "交易情况");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZJTX, "ZJTX", "资金体系");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZIGS, "ZIGS", "子公司");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JJNX, "JJNX", "基金年限");
	CSmartVariable::AddVariable(pVar);

	//股本结构
	pVar = new CSmartVariable(CJ_ZG, "ZGS", "总股数");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GJG, "GJG", "国家股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FFRG, "FFRG", "发行法人股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SFRG, "SFRG", "社会法人股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GERG, "GERG", "流通股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_BG, "BG", "B股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_HG, "HG", "H股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXJA, "FXJA", "A股发行价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXJB, "FXJB", "B股发行价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FXJH, "FXJH", "H股发行价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZGG, "ZGG", "职工股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GBSM, "GBSM", "股本结构说明");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZPG, "ZPG", "转配股");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QXNF, "QXNF", "权息年份");
	CSmartVariable::AddVariable(pVar);
 
	pVar = new CSmartVariable(CJ_QXSQ, "QXSQ", "权息时期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SGBL, "SGBL", "送股比率");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PGBL, "PGBL", "配股比率");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PGJ, "PGJ", "配股价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_XJHL, "XJHL", "现金红利");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PSSR, "PSSR", "配股上市日");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DJR, "DJR", "登记日");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZPBL, "ZPBL", "转配比率");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZPJ, "ZPJ", "转配价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZZBL, "ZZBL", "转赠比率");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PGHLRQQ, "PGHLRQQ", "缴(领)款起始日");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_PGHLRQZ, "PGHLRQZ", "缴(领)款终止日");
	CSmartVariable::AddVariable(pVar);

	//资产负债
	pVar = new CSmartVariable(CJ_HBZJ, "HBZJ", "货币资金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DQTZ, "DQTZ", "短期投资");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YSPJ, "YSPJ", "应收票据");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YSZK, "YSZK", "应收帐款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_BDHZ, "BDHZ", "备抵坏帐");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFHK, "YFHK", "预付货款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTYSK, "QTYSK", "其他应收款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_NBYSK, "NBYSK", "内部应收款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DTFY, "DTFY", "待摊费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CH, "CH", "存货");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CHBXSSZB, "CHBXSSZB", "存货变现损失准备");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTLDZC, "QTLDZC", "其他流动资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LDZC, "LDZC", "流动资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CQTZ, "CQTZ", "长期投资");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GDZCYJ, "GDZCYJ", "固定资产原价");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LJZJ, "LJZJ", "累计折旧");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZJGC, "ZJGC", "在建工程");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GDZCQL, "GDZCQL", "固定资产清理");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GDZC, "GDZC", "固定资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_WXZC, "WXZC", "无形资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DYZC, "DYZC", "递延资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DCLLCSS, "DCLLCSS", "待处理流动资产损失");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZC, "ZC", "资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DQJK, "DQJK", "短期借款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFPJ, "YFPJ", "应付票据");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFZK, "YFZK", "应付帐款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YSHK, "YSHK", "预收货款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFFLF, "YFFLF", "应付福利费");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_WFGL, "WFGL", "未付股利");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_WJSK, "WJSK", "未交税款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTWJK, "QTWJK", "其他未交款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTYFK, "QTYFK", "其他应付款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_NBYFK, "NBYFK", "内部应付款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YTFY, "YTFY", "预提费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DKSJ, "DKSJ", "待扣税金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YNCQFZ, "YNCQFZ", "一年内到期长期负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LDFZ, "LDFZ", "流动负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CQJK, "CQJK", "长期借款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFZQK, "YFZQK", "应付债券款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CQYFK, "CQYFK", "长期应付款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTCQFZ, "QTCQFZ", "其他长期负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZFZZJ, "ZFZZJ", "住房周转金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CQFZ, "CQFZ", "长期负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GB, "GB", "股本");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZBGJJ, "ZBGJJ", "资本公积金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYGJJ, "YYGJJ", "盈余公积金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GYJ, "GYJ", "公益金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZWFPLR, "ZWFPLR", "未分配利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GDQY, "GDQY", "股东权益");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZSSGQ, "ZSSGQ", "少数股权");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_FZJGQ, "FZJGQ", "负债及股权");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_DCLGCSS, "DCLGCSS", "待处理流动资产损失");
	CSmartVariable::AddVariable(pVar);

	//利润分配
	pVar = new CSmartVariable(CJ_LQSRQ, "LQSRQ", "报表起始日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZYYWSR, "ZYYWSR", "主营业务收入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYCB, "YYCB", "营业成本");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SSFY, "SSFY", "销售费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_GLFY, "GLFY", "管理费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_CWFY, "CWFY", "财务费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JHFY, "JHFY", "进货费用");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYSJJFJ, "YYSJJFJ", "营业税金及附加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_ZYYWLR, "ZYYWLR", "主营业务利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QTLR, "QTLR", "其他业务利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZSY, "TZSY", "投资收益");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYWSR, "YYWSR", "营业外收入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYWZC, "YYWZC", "营业外支出");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LRZE, "LRZE", "利润总额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LSSGQ, "LSSGQ", "少数股权");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_QCWFPLR, "QCWFPLR", "期初末分配利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SQLRTZ, "SQLRTZ", "上期利润调转");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YYGJJZR, "YYGJJZR", "盈余公积金转入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_KFPLR, "KFPLR", "可分配利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YJSDS, "YJSDS", "应交所得税");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_SHLR, "SHLR", "税后利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TQFDYGJJ, "TQFDYGJJ", "提取法定盈余公积金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TQGYJ, "TQGYJ", "提取公益金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TQZBGJJ, "TQZBGJJ", "提取资本公积金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_KGGDFPLR, "KGGDFPLR", "可供股东分配的利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFPYXGL, "YFPYXGL", "已分配优先股股利");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TQRYGJJ, "TQRYGJJ", "提取任意公积金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_YFPPTGL, "YFPPTGL", "已分配普通股股利");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LWFPLR, "LWFPLR", "未分配利润");
	CSmartVariable::AddVariable(pVar);

	//财务状况变动
	pVar = new CSmartVariable(CJ_CQSRQ, "CQSRQ", "报表起始日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_L_SSGQ, "L_L_SSGQ", "流动资金来源_利润-少数股权增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_L_GCZJ, "L_L_GCZJ", "流动资金来源_利润-固定资产折旧");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_L_WDZC, "L_L_WDZC", "流动资金来源_利润-无形资产递延资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_L_GCPK, "L_L_GCPK", "流动资金来源_利润-固定资产盘亏");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_L_QLGC, "L_L_QLGC", "流动资金来源_利润-清理固定资产损失");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_LR, "L_LR", "流动资金来源_利润");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_GCSR, "L_Q_GCSR", "流动资金来源_其他-固定资产清理收入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_CQFZ, "L_Q_CQFZ", "流动资金来源_其他-增加长期负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_CQTZ, "L_Q_CQTZ", "流动资金来源_其他-收回长期投资");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_DWGC, "L_Q_DWGC", "流动资金来源_其他-对外投资固定资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_DWWC, "L_Q_DWWC", "流动资金来源_其他-对外投资无形资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_Q_ZBZJ, "L_Q_ZBZJ", "流动资金来源_其他-资本增加净额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_L_QT, "L_QT", "流动资金来源_其他");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_LRFP, "Y_LRFP", "流动资金应用_利润分配");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_Q_GCZJ, "Y_Q_GCZJ", "流动资金应用_其他-固定资产净增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_Q_ZJWC, "Y_Q_ZJWC", "流动资金应用_其他-增加无形资产");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_Q_CQFZ, "Y_Q_CQFZ", "流动资金应用_其他-偿还长期负债");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_Q_CQTZ, "Y_Q_CQTZ", "流动资金应用_其他-增加长期投资");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_Y_QT, "Y_QT", "流动资金应用_其他");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_HBZJ, "LC_HBZJ", "流动资产_货币资金增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_DQTZ, "LC_DQTZ", "流动资产_短期投资增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_YSPJ, "LC_YSPJ", "流动资产_应收票据增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_YSZKJ, "LC_YSZKJ", "流动资产_应收帐款净额增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_YFHK, "LC_YFHK", "流动资产_预付货款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_QTYSK, "LC_QTYSK", "流动资产_其他应收款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_NBYSK, "LC_NBYSK", "流动资产_内部应收款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_DTFY, "LC_DTFY", "流动资产_待摊费用增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_CHJE, "LC_CHJE", "流动资产_存货净额增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LC_DCLLZ, "LC_DCLLZ", "流动资产_待处理流动资金损失增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LCZJJE, "LCZJJE", "流动资产增加净额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_DQJK, "LF_DQJK", "流动负债_短期借款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_YFPJ, "LF_YFPJ", "流动负债_应付票据增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_YFZK, "LF_YFZK", "流动负债_应付帐款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_YSHK, "LF_YSHK", "流动负债_预收货款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_YFLI, "LF_YFLI", "流动负债_应付福利金增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_WFGL, "LF_WFGL", "流动负债_未付股利增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_WJSJ, "LF_WJSJ", "流动负债_未交税金增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_QTYJK, "LF_QTYJK", "流动负债_其他应交款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_QTYFK, "LF_QTYFK", "流动负债_其他应付款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_NBYFK, "LF_NBYFK", "流动负债_内部应付款增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_YTFY, "LF_YTFY", "流动负债_预提费用增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LF_DKSJ, "LF_DKSJ", "流动负债_待扣税金增加");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_LFZJJE, "LFZJJE", "流动负债增加净额");
	CSmartVariable::AddVariable(pVar);

	//财务状况变动
	pVar = new CSmartVariable(CJ_XQSRQ, "XQSRQ", "报表起始日期");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYR_XS, "JYR_XS", "销售商品、提供劳务收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYR_ZJ, "JYR_ZJ", "收到的租金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYR_ZZS, "JYR_ZZS", "收到的增值税销项税额和退回的增值税款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYR_QTS, "JYR_QTS", "收到的除增值税以外的其他税费返还");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYR_QT, "JYR_QT", "收到的其他与经营活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYRXJ, "JYRXJ", "经营活动产生的现金流入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_GM, "JYC_GM", "购买商品、接受劳务支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_ZL, "JYC_ZL", "经营租赁所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_GZ, "JYC_GZ", "支付给职工以及为职工支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_ZZS, "JYC_ZZS", "支付的增值税款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_SDS, "JYC_SDS", "支付的所得税款");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_QTS, "JYC_QTS", "支付的除增值税、所得税以外的其他税费");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYC_QT, "JYC_QT", "支付的其他与经营活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_JYCXJ, "JYCXJ", "经营活动产生的现金流出");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZR_HB, "TZR_HB", "收回投资所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZR_GLLR, "TZR_GLLR", "分得股利或利润所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZR_ZQLX, "TZR_ZQLX", "取得债券利息收入所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZR_CQZC, "TZR_CQZC", "处置固定资产、无形资产和其他长期资产而收到的现金净额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZR_QT, "TZR_QT", "收到的其他与投资活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZRXJ, "TZRXJ", "投资活动产生的现金流入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZC_CQZC, "TZC_CQZC", "购建固定资产,无形资产和其他长期资产所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZC_QYTZ, "TZC_QYTZ", "权益性投资所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZC_ZQTZ, "TZC_ZQTZ", "债权性投资所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZC_QT, "TZC_QT", "支付的其他与投资活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_TZCXJ, "TZCXJ", "投资活动产生的现金流出");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZR_QYTZ, "MZR_QYTZ", "吸收权益性投资所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZR_FXZQ, "MZR_FXZQ", "发行债券所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZR_JZ, "MZR_JZ", "借债所收到的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZR_QT, "MZR_QT", "收到的其他与筹资活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZRXJ, "MZRXJ", "筹资活动产生的现金流入");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_CHZW, "MZC_CHZW", "偿还债务所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_MZFY, "MZC_MZFY", "发生筹资费用所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_FPGL, "MZC_FPGL", "分配股利或利润所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_CFLX, "MZC_CFLX", "偿付利息所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_RZZL, "MZC_RZZL", "融资租赁所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_JZCZ, "MZC_JZCZ", "减少注册资本所支付的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZC_QT, "MZC_QT", "支付的其他与筹资活动有关的现金");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_MZCXJ, "MZCXJ", "筹资活动产生的现金流出");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_HLBD, "HLBD", "汇率变动对现金的影响额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_XJJZJ, "XJJZJ", "现金及现金等价物净增加额");
	CSmartVariable::AddVariable(pVar);

	pVar = new CSmartVariable(CJ_XJQCYE, "XJQCYE", "现金及现金等价物的期初余额");
	CSmartVariable::AddVariable(pVar);
}

void EmptyVaribleTable()
{
	POSITION pos = CSmartVariable::GetStartPosition();
	CSmartVariable* pVar = NULL;
	BOOL bCommon;
	while(pos)
	{
		pVar = CSmartVariable::GetNextAssoc(pos, bCommon);
		if(pVar != NULL)
		{
			delete pVar;
		}
	}
	CSmartVariable::m_mapVarTable.RemoveAll();
}
