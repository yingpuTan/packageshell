
#include "stdafx.h"
#include "istruct.h"
#include "TDefines.h"
#include "XDComm.h"

//将TXIADAN请求转换成IXIADAN请求，以后可以将此代码用在TXIADAN中
//返回值  0 成功  －1失败
int ChangeTRequestToIRequest(void *pTRequest, int cbSize, void* pIRequest, 
								void*& pLongData, short& nLDLen, short& nExchangeType)
{
	if(pIRequest == NULL || pIRequest == NULL)
		return -1;

	TReqHead* pReqHead = (TReqHead*) pTRequest;

	if (pReqHead->m_dwVersion != T_VERSION)
	{
		ASSERT(0 && "Bad Version At SendReq. Please Update Comm Libary");
		return -1;
	}


	nLDLen		= 0;	//长数据的长度
	pLongData	= NULL; //长数据指针
	nExchangeType = 0;

	IXiaDanRequest* pIXiaDan = (IXiaDanRequest*)pIRequest;

	_tcsncpy(pIXiaDan->m_strAccount, pReqHead->m_szID, 16);    //请求帐户、查询用股东帐户
	pIXiaDan->m_cSetCode = pReqHead->m_cIDType;
	
	if (pReqHead->m_wType != XT_QU_STOCK_QUICK)
	{
		_tcsncpy(pIXiaDan->m_strPwd, pReqHead->m_szTraPwd, 16);    //柜台密码
		_tcsncpy(pIXiaDan->m_strPwd2, pReqHead->m_szComPwd, 16);   //通讯密码
	}
	
	//pIXiaDan->m_nId = dwConnectID;	需要在外部添加
	pIXiaDan->m_nType = pReqHead->m_wType;

	switch(pReqHead->m_wType)
	{
	case XT_CHECK_ACCOUNT:       // 校验帐号
		ASSERT(sizeof(TReqHead) == cbSize);
		break;

	case XT_NEW_QU_ACCOUNT:      // 查询多帐号
		ASSERT(sizeof(TReqHead) == cbSize);
		break;

	case XT_NEW_QU_GPLS:
	case XT_NEW_QU_CHENGJIAO:		// 查股票成交
	case XT_NEW_QU_WEITUO:			// 查股票委托
	case XT_NEW_QU_ZJMX:			// 查资金明细
	case XT_NEW_QU_DZD:				// 查对帐单
	case XT_NEW_QU_JGD:				// 查交割单
	case XT_NEW_QU_YHLS:			// 查银行流水
	case XT_NEW_QU_GUPIAO:			// 查询股票余额
	case XT_QU_STOCK_QUICK:			// 股票实时
	case XT_QU_ZIJINYUE:			// 查询资金余额
	case XT_NEW_QU_BANK:			// 查询银行
	case XT_NEW_QU_ZZBF:			// 查询主站并发
	case XT_QU_YHZJ:				// 银行资金
	case XT_QU_STOCKINFO:			// 查股票实时行情
	case XT_NEW_QU_ZQLS:			// 查证券流水
	case XT_NEW_QU_GRXX:			// 查个人信箱
	case XT_NEW_QU_XGPH:			// 查新股配号
		{
		ASSERT(sizeof(TReqQuery) == cbSize);
		TReqQuery *pQry = (TReqQuery*) pTRequest;

		_tcsncpy(pIXiaDan->m_szStockCode, pQry->m_szStockCode, 
			sizeof(pIXiaDan->m_szStockCode));

		pIXiaDan->m_cSetCode = pQry->m_cSetCode;
		pIXiaDan->m_lBeginDate = _ttol(pQry->m_szBeginDate);
		pIXiaDan->m_lEndDate = _ttol(pQry->m_szEndDate);
		pIXiaDan->m_nWeiTuoAmount = 500;
		
		break;
		}

	case XT_WEITUO_MAIRU:			// 委托买入
	case XT_WEITUO_MAICHU:			// 委托卖出
		{
			ASSERT(sizeof(TReqTrade) == cbSize);
			TReqTrade* pTrade = (TReqTrade *)pTRequest;

			pIXiaDan->m_cSetCode = pTrade->m_cSetCode;
			pIXiaDan->m_fWeiTuoPrice = pTrade->m_fPrice;
			pIXiaDan->m_nWeiTuoAmount = pTrade->m_lAmount;
			_tcsncpy(pIXiaDan->m_szStockCode, pTrade->m_szCode,
					sizeof(pIXiaDan->m_szStockCode));

			_tcsncpy(pIXiaDan->m_szHeTongBianHao, pTrade->m_szAccount,
					sizeof(pIXiaDan->m_szHeTongBianHao));
			
			break;
		}
	case XT_CHEXIAO:				// 撤单
		{
			ASSERT(sizeof(TReqOther) == cbSize);
			TReqOther* pOther = (TReqOther *)pTRequest;

			pIXiaDan->m_cSetCode = pOther->m_cSetCode;
			_tcsncpy(pIXiaDan->m_szHeTongBianHao, pOther->m_szHTBH,
					sizeof(pIXiaDan->m_szHeTongBianHao));
			_tcsncpy(pIXiaDan->m_NewPwd, pOther->m_szAccount,
					sizeof(pIXiaDan->m_NewPwd));
			break;
		}
	case XT_CHG_PWD:				// 修改密码
		{
			ASSERT(sizeof(TReqOther) == cbSize);
			TReqOther* pOther = (TReqOther *)pTRequest;

			if(pOther->m_cPwdType == PT_GTMM)			//柜台密码
			{
				pIXiaDan->m_nType = XT_CHECK_ACCOUNT | XT_CHG_PWD;
			}
			else if(pOther->m_cPwdType == PT_TXMM)		//通讯密码
			{
				pIXiaDan->m_nType = XT_CHG_TONGXUN;
			}
			else if(pOther->m_cPwdType == PT_ZZMM)		//转帐密码
			{
				pIXiaDan->m_nWeiTuoAmount = 0;
				pIXiaDan->m_nType = XT_CHG_YHMM;
				_tcsncpy(pIXiaDan->m_szStockCode, pOther->m_szOther, sizeof(pIXiaDan->m_szStockCode));
			}
			else if(pOther->m_cPwdType == PT_ZJMM)		//资金密码
			{
				pIXiaDan->m_nWeiTuoAmount = 1;
				pIXiaDan->m_nType = XT_CHG_YHMM;
				_tcsncpy(pIXiaDan->m_szStockCode, pOther->m_szOther, sizeof(pIXiaDan->m_szStockCode));
			}

			pIXiaDan->m_cSetCode = pOther->m_cSetCode;
			_tcsncpy(pIXiaDan->m_strPwd, pOther->m_szPwdOld, sizeof(pIXiaDan->m_strPwd));
			_tcsncpy(pIXiaDan->m_NewPwd, pOther->m_szPwdNew, sizeof(pIXiaDan->m_NewPwd));

			break;
		}
	case XT_LONG_DATA:
		{
			ASSERT(sizeof(TReqLongData) <= cbSize);
			TReqLongData* pLong = (TReqLongData *)pTRequest;
			nLDLen		= pLong->m_nSize;
			pLongData   = pLong->m_pszData;
			nExchangeType = XT_LONG_DATA;
			break;
		}
	default:
//		ASSERT(0 && "The Request is Not Supported \n");
		return -1;
	}

	return 0;
}


//将IXIADAN请求转换成SXIADAN请求
//返回值  0 成功  －1失败
int ChangeIRequestToSRequest(void* pIRequest, int cbSize, void* pSRequest)
{
	if(pIRequest == NULL)
	{
		return FALSE;
	}

	IXiaDanRequest IRequest;
	memcpy(&IRequest, pIRequest, min(cbSize, sizeof(IXiaDanRequest)));

	CXiaDanRequest2* pSXiadan = (CXiaDanRequest2 *)pSRequest;
	
	pSXiadan->m_nType = IRequest.m_nType;
	pSXiadan->m_cSetCode = IRequest.m_cSetCode;
	memcpy(pSXiadan->m_szAccount, IRequest.m_strAccount, sizeof(pSXiadan->m_szAccount));
	memcpy(pSXiadan->m_szPwd, IRequest.m_strPwd, sizeof(pSXiadan->m_szPwd));
	memcpy(pSXiadan->m_szNewPwd, IRequest.m_NewPwd, sizeof(pSXiadan->m_szNewPwd));
	memcpy(pSXiadan->m_szHeTongBianHao, IRequest.m_szHeTongBianHao, sizeof(pSXiadan->m_szHeTongBianHao));
	memcpy(pSXiadan->m_szGDXM, IRequest.m_szGDXM, sizeof(pSXiadan->m_szGDXM));

	//王建 2002/07/27 银证通增加上海，深圳，基金帐号字段，与SXIADAN相对应
	if(IRequest.m_nType & XT_CHECK_ACCOUNT)
	{
		memcpy(pSXiadan->m_szSHZH, IRequest.m_szSHZH, sizeof(pSXiadan->m_szSHZH));
		memcpy(pSXiadan->m_szSZZH, IRequest.m_szSZZH, sizeof(pSXiadan->m_szSZZH));
		memcpy(pSXiadan->m_szZJZH, IRequest.m_szZJZH, sizeof(pSXiadan->m_szZJZH));
	}

	memcpy(pSXiadan->m_szStockCode, IRequest.m_szStockCode, sizeof(pSXiadan->m_szStockCode));
	pSXiadan->m_fWeiTuoPrice = (float)IRequest.m_fWeiTuoPrice;
	pSXiadan->m_nWeiTuoAmount = IRequest.m_nWeiTuoAmount;
	pSXiadan->m_cExtend = IRequest.m_cExtend;

	short nType = pSXiadan->m_nType & 0x1FFF;
	
	if(IRequest.m_szSFZHM[0] != '\0')
	{
		int nLen = strlen(IRequest.m_szSFZHM);
		for(int i = 0; i < nLen; i++)
		{
			if(!isdigit(IRequest.m_szSFZHM[i]))
			{
				break;
			}
		}
		if(i >= nLen || i == 17)
		{
			if(i == 17)
			{
				IRequest.m_szSFZHM[17] = '0';
				IRequest.m_szSFZHM[18] = '0';
				IRequest.m_szSFZHM[19] = '\0';
			}
			pSXiadan->m_nIDCard = _atoi64(IRequest.m_szSFZHM);
		}
		else
		{
			pSXiadan->m_nIDCard = -1;
			strcpy(pSXiadan->m_szZJZH, IRequest.m_szSFZHM);
		}
	}
	

	if((nType & 0x0F00) == XT_NEW_QUERY)
	{
		long* plDate = (long*)pSXiadan->m_szNewPwd;
		pSXiadan->m_nWeiTuoAmount = IRequest.m_lBeginPage;
		plDate[0] = IRequest.m_lBeginDate;
		plDate[1] = IRequest.m_lEndDate;
	}
	else if(nType == XT_ZHUANZHANG_TOQUANSHANG || nType == XT_ZHUANZHANG_TOBANK || nType == XT_QU_YHZJ)
	{
		if(IRequest.m_szSFZHM[0] != '\0' || IRequest.m_lYHZJLS != 0)
		{
			struct SFZHM
			{
				char	m_szFlag[4];
				__int64	m_iSFNumber;
				long	m_lZj;
			};
			memset(pSXiadan->m_szHeTongBianHao, 0, sizeof(pSXiadan->m_szHeTongBianHao));
			if(sizeof(pSXiadan->m_szHeTongBianHao) == sizeof(SFZHM))
			{
				SFZHM* pSF = (SFZHM*)pSXiadan->m_szHeTongBianHao;
				memcpy(pSF->m_szFlag, "YYY:", sizeof(pSF->m_szFlag));
				pSF->m_iSFNumber = pSXiadan->m_nIDCard;
				pSF->m_lZj       = IRequest.m_lYHZJLS;
			}
		}
		if(IRequest.m_szYHZH[0] != '\0')
		{
			memset(pSXiadan->m_szNewPwd, 0, sizeof(pSXiadan->m_szNewPwd));
			for(int i = 0, j = -1; i < (int)strlen(IRequest.m_szYHZH); i++)
			{
				if(!(i % 2))
				{
					j++;
				}
				if(IRequest.m_szYHZH[i] >= '0' && IRequest.m_szYHZH[i] <= '9')
				{
					char c = IRequest.m_szYHZH[i] - 0x2F;
					if(!(i % 2))
					{
						c = c << 4;
					}
					pSXiadan->m_szNewPwd[j] += c;
				}
			}
		}
		*(double*)&pSXiadan->m_fWeiTuoPrice = (double)IRequest.m_fWeiTuoPrice;
	}
		
	return 0;
}


int ChangeReplyToTData(void *pReceive, int cbSize, void*& pOutDate, int& nOutSize)
{	
	if(pReceive == NULL || cbSize <= 0)
		return -1;

	CXiaDanReply* pPacket = (CXiaDanReply*) pReceive;
/////////////////////////////////////////////////////////////////
	IXiaDanReply iReply;
	memset(&iReply, 0, sizeof(iReply));
	iReply.m_nId         = pPacket->m_nId;
	iReply.m_nType	     = pPacket->m_nType & ~XT_REPLY;	//请求类型
		
	iReply.m_nReturnCode = pPacket->m_nReturnCode;			//返回代码
	memcpy(iReply.m_szAccount, pPacket->m_szAccount, sizeof(iReply.m_szAccount));		//请求帐户
	memcpy(iReply.m_szZJZH, pPacket->m_szZJZH, sizeof(iReply.m_szZJZH));			//资金帐户
	memcpy(iReply.m_szSHZH, pPacket->m_szSHZH, sizeof(iReply.m_szSHZH));			//上海帐户
	memcpy(iReply.m_szSZZH, pPacket->m_szSZZH, sizeof(iReply.m_szSZZH));			//深圳帐户
	memcpy(iReply.m_szJJZH, pPacket->m_szJJZH, sizeof(iReply.m_szJJZH));			//基金帐户
	memcpy(iReply.m_szGDXM, pPacket->m_szGDXM, sizeof(iReply.m_szGDXM));			//股东姓名
	memcpy(iReply.m_szReturnText, pPacket->m_szReturnText, sizeof(iReply.m_szReturnText));		//返回信息

	long lRet = 0;
	short nType = pPacket->m_nType & ~XT_REPLY;
	nType &= ~XT_CHECK_ACCOUNT;	
	
	if(nType != XT_STAT_CURRENCY)
	{
		lRet = sizeof(iReply) + cbSize - sizeof(CXiaDanReply);
		if(lRet > 0)
		{
			memcpy(pReceive, &iReply, sizeof(iReply));
			memcpy((char *)pReceive + sizeof(iReply), (char *)pReceive + sizeof(CXiaDanReply), cbSize - sizeof(CXiaDanReply));
		}
	}
	else
	{
		lRet = 1;
		memcpy(pReceive, &iReply, sizeof(iReply));
	}

//////////////////////////////////////////////////////////////////

	IXiaDanReply* pIXiaDanReply = (IXiaDanReply*)pReceive;
	char*& pReplyData = (char *&)pOutDate;
	long& lPacketSize = (long&)nOutSize;

	TReplyHead* pHead;	

	if (pIXiaDanReply->m_nReturnCode != 0)
	{
		lPacketSize = sizeof(TReplyHead);
		pReplyData = new char [lPacketSize];
		if (pIXiaDanReply == NULL)
			return -1;
		memset(pReplyData, 0, lPacketSize);

	}
	else switch(pIXiaDanReply->m_nType)
	{
		case XT_CHECK_ACCOUNT:       // 校验帐号
		{
			lPacketSize = sizeof(TReplyQuery);
			pReplyData = new char [lPacketSize];
			if (pReplyData == NULL)
				return -1;
			memset(pReplyData, 0, lPacketSize);
			break;
		}
		case XT_QU_ZIJINYUE:		 //查资金余额
		case XT_NEW_QU_ZZBF:		//查主站并发
		case XT_QU_YHZJ:			//银行资金
		{
			IXDQueryInfo* pIXiaDanQuery = (IXDQueryInfo* )pIXiaDanReply;
			IXDZiJinYuEInfo* pInfo = (IXDZiJinYuEInfo*)pIXiaDanReply;
			TZiJinYuEInfo info;
			CString strKyye;
			if(pIXiaDanReply->m_nType == XT_NEW_QU_ZZBF)
			{
				strKyye.Format("%8.2lf", pIXiaDanQuery->m_hd.m_xmData.m_fZJYE);
				CString strLogin;
				strLogin.Format("%8.2lf", pIXiaDanQuery->m_hd.m_xmData.m_fDJYE);
				strKyye += ",";
				strKyye += strLogin;				//返回多个结果，用","分隔
				CString strTotal;
				strTotal.Format("%8.2lf", pIXiaDanQuery->m_hd.m_xmData.m_fCXYE);
				strKyye += ",";
				strKyye += strTotal;				//返回多个结果，用","分隔
			}
			else
				strKyye.Format("%8.2lf", pInfo->m_fKYYE);

			int nSize = strKyye.GetLength();

			if(pIXiaDanReply->m_nType == XT_QU_ZIJINYUE)
			{
				sprintf(info.m_szKyye, "%8.2lf",  pInfo->m_fKYYE);
				info.m_szKyye[sizeof(info.m_szKyye) - 1] = '\0';
				info.m_fCXYE = pInfo->m_fCXYE;
				info.m_fDJYE = pInfo->m_fDJYE;
				info.m_fHZYE = pInfo->m_fHZYE;
				info.m_fKYYE = pInfo->m_fKYYE;
				info.m_fZJYE = pInfo->m_fZJYE;
				switch(pInfo->m_hd.m_xuData.m_cSetCode)
				{
				case '0':
				case '1':
				case '2':
				case '3':
					info.m_cCurrency = '0';
					break;
				case '4':
					info.m_cCurrency = '1';
					break;
				case '5':
					info.m_cCurrency = '2';
					break;
				default:
					info.m_cCurrency = '\0';
					break;
				}

				nSize = sizeof(info);
			}
			
			lPacketSize = nSize + sizeof(TReplyQuery);
			pReplyData = new char [lPacketSize];
			if (pReplyData == NULL)
				return -1;
			memset(pReplyData, 0, lPacketSize);

			TReplyQuery* pReplyQry = (TReplyQuery*) pReplyData;


			_tcsncpy(pReplyQry->m_hd.m_szID, pIXiaDanQuery->m_hd.m_szAccount,
					sizeof(pReplyQry->m_hd.m_szID));
			pReplyQry->m_hd.m_wType =  pIXiaDanQuery->m_hd.m_nType;

			memcpy((void *)&pReplyQry->m_cData, strKyye, strKyye.GetLength());
			if(pIXiaDanReply->m_nType == XT_QU_ZIJINYUE)
			{
				memcpy((void *)&pReplyQry->m_cData, (void *)&info, nSize);
			}

			break;
		}

		case XT_NEW_QU_ACCOUNT:			// 查多帐户
		case XT_NEW_QU_GPLS:			// 查股票历史
		case XT_NEW_QU_CHENGJIAO:		// 查股票成交
		case XT_NEW_QU_WEITUO:			// 查股票委托
		case XT_NEW_QU_ZJMX:			// 查资金明细
		case XT_NEW_QU_DZD:				// 查对帐单
		case XT_NEW_QU_JGD:				// 查交割单
		case XT_NEW_QU_YHLS:			// 查银行流水
		case XT_NEW_QU_GUPIAO:			// 查询股票余额
		case XT_NEW_QU_BANK:			// 查询银行
		case XT_NEW_QU_ZQLS:			// 查证券流水
		case XT_NEW_QU_GRXX:			// 查个人信箱
		case XT_NEW_QU_XGPH:			// 查新股配号
		{
			IXDQueryInfo* pIXiaDanQuery = (IXDQueryInfo* )pIXiaDanReply;
			if (pIXiaDanQuery->m_lSize == 0)
				return -1;

			lPacketSize = pIXiaDanQuery->m_lSize + sizeof(TReplyQuery);
			pReplyData = new char [lPacketSize];
			if (pReplyData == NULL)
				return -1;
			memset(pReplyData, 0, lPacketSize);

			TReplyQuery* pReplyQry = (TReplyQuery*) pReplyData;


			_tcsncpy(pReplyQry->m_hd.m_szID, pIXiaDanQuery->m_hd.m_szAccount,
					sizeof(pReplyQry->m_hd.m_szID));
			pReplyQry->m_hd.m_wType =  pIXiaDanQuery->m_hd.m_nType;

			memcpy((void *)&pReplyQry->m_cData, pIXiaDanQuery->m_szBuffer, 
				   pIXiaDanQuery->m_lSize);

			break;
		}
		case XT_QU_STOCK_QUICK:     
		{
			lPacketSize = sizeof(TReplyQryStock);
			pReplyData = new char [lPacketSize];
			TReplyQryStock* pReplyQry = (TReplyQryStock*) pReplyData;

			pReplyQry->m_si.m_lCanbuy = pIXiaDanReply->m_xsData.m_lCanbuy;
			pReplyQry->m_si.m_fLimit = pIXiaDanReply->m_xsData.m_fLimit;	//涨跌停板限制
			memcpy(pReplyQry->m_si.m_szStockPYJC, pIXiaDanReply->m_xsData.m_szStockPYJC, 5);	//拼音简称
			pReplyQry->m_si.m_cCodeType = pIXiaDanReply->m_xsData.m_cCodeType;		//证券类型
	        memcpy(pReplyQry->m_si.m_szStockCode, pIXiaDanReply->m_xsData.m_szStockCode, 7);	//证券代码
			pReplyQry->m_si.m_fPrevClose = pIXiaDanReply->m_xsData.m_fPrevClose;		//前收盘
			pReplyQry->m_si.m_fOpen = pIXiaDanReply->m_xsData.m_fOpen;			//今开盘
			pReplyQry->m_si.m_fMaxPrice = pIXiaDanReply->m_xsData.m_fMaxPrice;		//最高价
			pReplyQry->m_si.m_fMinPrice = pIXiaDanReply->m_xsData.m_fMinPrice;		//最低价
			pReplyQry->m_si.m_lTotal = pIXiaDanReply->m_xsData.m_lTotal;			//成交量(单位:股)
			pReplyQry->m_si.m_fMoney = pIXiaDanReply->m_xsData.m_fMoney;			//成交金额(单位:元)
			pReplyQry->m_si.m_lOptions = pIXiaDanReply->m_xsData.m_lOptions;			//某些选项
			pReplyQry->m_si.m_fKYYE = pIXiaDanReply->m_xsData.m_fKYYE;			//可用资金余额			

			IXDStockInfo* pStockNow = (IXDStockInfo*) pIXiaDanReply;
			pReplyQry->m_sn.m_fNewPrice = pStockNow->m_fNewPrice;
			memcpy(pReplyQry->m_sn.m_szStockName, pStockNow->m_szStockName, 9);

			break;
		}
		case XT_QU_STOCKINFO:
		{			
			lPacketSize = sizeof(TReplyQryStock);
			pReplyData = new char [lPacketSize];
			
			TReplyQryStock* pReplyQry = (TReplyQryStock*) pReplyData;			
			IXDStockInfo* pStockNow = (IXDStockInfo*) pIXiaDanReply;
			
			memcpy(pReplyQry->m_sn.m_szStockName, pStockNow->m_szStockName, 
					sizeof(IXDStockInfo) - sizeof(IXiaDanReply));

			memcpy(&pReplyQry->m_si, &pStockNow->m_hd.m_xsData, sizeof(TStockInfo));		
			break;
		}
		case XT_WEITUO_MAIRU:
		case XT_WEITUO_MAICHU:
		{
			lPacketSize = sizeof(TReplyTrade);
			pReplyData  = new char[lPacketSize];
			TReplyTrade* pReplyTrade = (TReplyTrade *)pReplyData;
			
			IXDWeiTuoInfo* pWeituoInfo = (IXDWeiTuoInfo *)pIXiaDanReply;
			strncpy(pReplyTrade->m_szHTBH, pWeituoInfo->m_szHTBH,
						sizeof(pReplyTrade->m_szHTBH));

			break;
		}
		case XT_CHEXIAO:				// 撤单
		{
			lPacketSize = sizeof(TReplyTrade);
			pReplyData  = new char[lPacketSize];
			TReplyOther* pReplyOther = (TReplyOther *)pReplyData;
			
			IXDWeiTuoInfo* pWeituoInfo = (IXDWeiTuoInfo *)pIXiaDanReply;
			strncpy(pReplyOther->m_szHTBH, pWeituoInfo->m_szHTBH,
						sizeof(pReplyOther->m_szHTBH));
			break;
		}
		case XT_CHG_PWD:				// 修改密码
		case XT_CHG_TONGXUN:			// 修改通讯密码
		case XT_CHG_YHMM:				// 修改银证转帐密码
		{
			lPacketSize = sizeof(TReplyTrade);
			pReplyData  = new char[lPacketSize];
			TReplyOther* pReplyOther = (TReplyOther *)pReplyData;
			
			break;
		}

		case XT_LONG_DATA:
		{
			IXDQueryInfo* pIXiaDanQuery = (IXDQueryInfo* )pIXiaDanReply;
			if (pIXiaDanQuery->m_lSize == 0)
				return -1;
			
			lPacketSize = pIXiaDanQuery->m_lSize + sizeof(TReplyLongData);
			pReplyData = new char[lPacketSize];
			if(pReplyData == NULL)
				return -1;

			TReplyLongData* pLong = (TReplyLongData *)pReplyData;
			pLong->m_nSize = pIXiaDanQuery->m_lSize;
			memcpy(pLong->m_szData, pIXiaDanQuery->m_szBuffer, pIXiaDanQuery->m_lSize);
			
			//拷贝COMMID
			memcpy(pLong->m_hd.m_szSession, pIXiaDanQuery->m_hd.m_szAccount, sizeof(DWORD));
			break;
		}
		default:
			return -1;		
	}

	pHead = (TReplyHead*) pReplyData;                          // 返回报文头
	pHead->m_wType = pIXiaDanReply->m_nType;                   // 请求类型
	pHead->m_dwPacketSize = (DWORD) lPacketSize;               // 数据包大小
	pHead->m_dwVersion = T_VERSION;                            // 版本号 
	pHead->m_nReturnCode = pIXiaDanReply->m_nReturnCode;       // 返回码
	_tcsncpy(pHead->m_szErrMsg, pIXiaDanReply->m_szReturnText, // 返回错误信息
			sizeof(pHead->m_szErrMsg));
	_tcsncpy(pHead->m_szID, pIXiaDanReply->m_szAccount,        // 帐号
			sizeof(pHead->m_szID));
	
	return 0;
}