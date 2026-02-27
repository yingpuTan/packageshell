// JJMairuView.cpp : implementation file
//

#include "stdafx.h"
#include "xiadan.h"
#include "JJMairuView.h"
#include "MainFrm.h"
#include "..\comm\tools.h"
#include "..\comm\defines.h"
#include "..\comm\datafile.h"
#include "..\comm\datatrans.h"

#include "TableQueryList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CJJMairuView dialog
IMPLEMENT_DYNCREATE(CJJMairuView, CXiadanPageBaseView)

CJJMairuView::CJJMairuView(CWnd* pParent /*=NULL*/)
	: CXiadanPageBaseView(CJJMairuView::IDD)
{
	//{{AFX_DATA_INIT(CJJMairuView)
	m_dAmount = 0.0f;
	m_strCode = _T("");
	m_lDay = 0;	
	m_nPercent = 0;
	//}}AFX_DATA_INIT

	m_pJijinChart = NULL;
	m_pInfoList   = NULL;
	m_nFlag       = 0;

	m_strHtbh	  = _T("");
	m_bQueryAllInfo	  = FALSE;
}

CJJMairuView::~CJJMairuView()
{
	if(m_pJijinChart != NULL)
	{
		delete m_pJijinChart;
		m_pJijinChart = NULL;
	}
	if(m_pInfoList != NULL)
	{
//		delete m_pInfoList;
		m_pInfoList = NULL;
	}
}
void CJJMairuView::DoDataExchange(CDataExchange* pDX)
{
	CXiadanPageBaseView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CJJMairuView)	
	DDX_Control(pDX, IDC_TZFS, m_ctlTZFS);
	DDX_Control(pDX, IDC_SFFS, m_ctlSFFS);
	DDX_Control(pDX, IDC_DATE, m_ctlTime);
	DDX_Control(pDX, IDC_CAPTION, m_lbCaption);
	DDX_Text(pDX, IDC_AMOUNT, m_dAmount);
	DDX_Text(pDX, IDC_CODE, m_strCode);	
	DDV_MaxChars(pDX, m_strCode, 6);
	DDX_Text(pDX, IDC_DAYNUM, m_lDay);
	DDX_Text(pDX, IDC_PERCENT, m_nPercent);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CJJMairuView, CXiadanPageBaseView)
	//{{AFX_MSG_MAP(CJJMairuView)
	ON_WM_SIZE()
	ON_CBN_SELCHANGE(IDC_TZFS, OnSelchangeInvestType)
	ON_EN_CHANGE(IDC_CODE, OnChangeCode)
	ON_BN_CLICKED(IDC_YY_DAY, OnYyDay)
	ON_BN_CLICKED(IDC_YY_DATE, OnYyDate)
	ON_BN_CLICKED(IDC_RESET, OnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CJJMairuView message handlers

void CJJMairuView::OnUpdateData(void* pData)
{
	CXiaDanReply *pPacket = (CXiaDanReply *)pData;

	if((pPacket == NULL) || (m_pwndOwner == NULL))
	{
		return;
	}

	// 避免认购、申购界面基金信息记录叠加
	if(pPacket->m_nType == XT_NEW_QU_JJINFO && !IsWindowVisible())
	{
		return;
	}
	
	if((pPacket->m_nType == XT_JIJIN_RENGOU	||
		pPacket->m_nType == XT_JIJIN_SHENGOU ||
		pPacket->m_nType == XT_NEW_QU_JJINFO ||
		pPacket->m_nType == XT_JIJIN_INVEST) &&
		pPacket->m_nReturnCode != XD_SECCESS)
	{
		CString strText;
		strText.Format(IDS_COMMIT_FAIL, pPacket->m_szReturnText);
		if(pPacket->m_nType == XT_JIJIN_INVEST && !m_strHtbh.IsEmpty())
		{
			CString strType;
			strType.LoadString(m_wCommand);
			
			CString strTemp;
			strTemp.Format(IDS_COMMIT_SUCCESS1, strType, m_strHtbh);
			m_strHtbh.Empty();
			
			CString strErrorMsg;
			strErrorMsg.Format(IDS_JJMR_INVEST_FAIL, pPacket->m_szReturnText);
			
			strText = strTemp + strErrorMsg;
		}
		m_pwndOwner->ReportMessage(strText);

		return;
	}

	if(pPacket->m_nType == XT_NEW_QU_JJINFO)
	{
		CXDQueryInfo* pReply = (CXDQueryInfo *)pData;

		// Begin by zhuyanjun 20040420 过滤记录
		TCHAR* pszResult = NULL;
		long lSize = m_pwndOwner->PercolateRecords(pszResult, pReply->m_szBuffer, pReply->m_lSize, m_wCommand, JJ_JJZT);
		if(pszResult != NULL)
		{
			m_ctlList.SetData(pszResult, lSize);

			delete[] pszResult;
			pszResult = NULL;
		}
		// End

		// by zhuyanjun 20040429
		// 如果柜台返回投资方式，且当前只查询单个基金的信息，则改变m_ctlTZFS内容
		CString strCode;
		if(pReply->m_hd.m_xuData.m_szStockCode[0] != '\0')
		{
			strCode = pReply->m_hd.m_xuData.m_szStockCode;
		}
		GetDlgItemText(IDC_CODE, m_strCode);
		if(!strCode.IsEmpty() && strCode == m_strCode)
		{
			int nPos = m_ctlList.GetItemCount() - 1;
			if(nPos >= 0)
			{
				CString strTZFS = m_ctlList.GetItemText(nPos, (short)JJ_TZFS);
				if(!strTZFS.IsEmpty())
				{
					m_ctlTZFS.ResetContent();
					
					CString strDefault;
					strDefault.Format(_T("%ld"), _atol(strTZFS));
					m_ctlTZFS.SetDropList(strTZFS, strDefault);
				}
			}
		}

		if(m_nJZMode == JJ_MODE_GTFEE) //sz  基金收费方式
		{
			for(int i=0;i<m_ctlList.GetItemCount();i++) 
			{
                CString strJJCode = m_ctlList.GetItemText(i,(short)JJ_CODE);
				CString strSFFS = m_ctlList.GetItemText(i,(short)JJ_SFFS);
				m_pwndOwner->SetAtSFFSMap(strJJCode,strSFFS);
			}
		}
		
		if(!m_strCode.IsEmpty())
		{
			CXDSendLongData* pLongData = (CXDSendLongData *)pPacket;
			if(pLongData->m_lSize <= 0 && m_pJijinChart != NULL)
				m_pJijinChart->SetJijinInfo(NULL);

			if(m_pInfoList == NULL)
			{
				m_pInfoList = new CTableQueryList;
				m_pInfoList->Create(WS_CHILD, CRect(0, 0, 0, 0), this, -1);

				m_pInfoList->SetData(pLongData->m_szData, pLongData->m_lSize);
			}
			
			if(m_pInfoList->GetItemCount() > 0)
			{
				m_pJijinChart->SetJijinInfo(m_pInfoList, 0, 2, m_pInfoList->GetItemCount()-1);
	
				CString strText = m_pInfoList->GetItemText(0, (short)JJ_NAME);
				SetDlgItemText(IDC_JIJINNAME, strText);
	
				strText  = m_pInfoList->GetItemText(0, (short)JJ_JJJZ);
				SetDlgItemText(IDC_PRICE, strText);
				
				CString strMoney = m_pwndOwner->GetIndicatorText(ID_INDICATOR_MONEY);			
				SetDlgItemText(IDC_CANBUY, strMoney);

				if(m_nJZMode == JJ_MODE_GTFEE)  //sz  基金收费方式写入
				{
					CString strValue = _T("");
					strValue = m_pwndOwner->LookUpSFFSMap(m_strCode);
					if(!strValue.IsEmpty())
					{
						m_ctlSFFS.ResetContent();

						strValue.TrimLeft();
						strValue.TrimRight();
						m_ctlSFFS.SetDropList(strValue, "0");
					}
				}
			}
		}
		// 基金信息查询完后再查资金
		if(m_pwndOwner->m_nAccountStat & AS_NEED_REFRESH_ZIJINYE)
		{
			m_pwndOwner->QueryCurSetZijin();
		}
	}	
	else if(pPacket->m_nType == XT_JIJIN_RENGOU || pPacket->m_nType == XT_JIJIN_SHENGOU)
	{
		m_pwndOwner->m_nAccountStat |= AS_NEED_REFRESH_ZIJINYE;

		CXDWeiTuoInfo* pInfo = (CXDWeiTuoInfo *)pPacket;

		// 如果需要设置投资方式，先不提示成功信息
		if(m_pwndOwner && m_pwndOwner->GetConfig(XDCFG_JJ_MAIRU_INVEST) == 'T')
		{
			if(pPacket->m_nType == XT_JIJIN_RENGOU && m_wCommand == ID_JIJIN_RENGOU ||
				pPacket->m_nType == XT_JIJIN_SHENGOU && m_wCommand == ID_JIJIN_SHENGOU)
			{
				m_strHtbh = ChangeLongHtbh(pInfo->m_szHTBH);

				SetInvestType();
				return;
			}
		}
		else
		{
			CString strType;
			strType.LoadString(m_wCommand);
			
			CString strTip;
			strTip.Format(IDS_COMMIT_SUCCESS1, strType, ChangeLongHtbh(pInfo->m_szHTBH));
			OnShowDialog(0);
			m_pwndOwner->ReportMessage(strTip);
		}
	}
	else if(pPacket->m_nType == XT_JIJIN_INVEST && !m_strHtbh.IsEmpty())
	{
		if(m_nType == XT_JIJIN_RENGOU && m_wCommand == ID_JIJIN_RENGOU ||
			m_nType == XT_JIJIN_SHENGOU && m_wCommand == ID_JIJIN_SHENGOU)
		{
			// 设置投资方式成功后，提示申购、认购成功信息，设置投资方式成功信息
			CString strType;
			strType.LoadString(m_wCommand);
			
			CString strTemp;
			strTemp.Format(IDS_COMMIT_SUCCESS1, strType, m_strHtbh);
			m_strHtbh.Empty();
			
			CString strInvest;
			m_ctlTZFS.GetWindowText(strInvest);
			CString strValue = m_ctlTZFS.GetWindowValue();
			if(!strValue.IsEmpty())
			{
				char cTZFS = strValue.GetAt(0);
				if(cTZFS == JJ_INVEST_PERCENT)
				{
					CString strPercent;
					strPercent.Format("(%ld%%)", m_nPercent);
					strInvest += strPercent;
				}
			}

			CString strMsg;
			strMsg.Format(IDS_JJMR_INVEST_SUCCESS, strInvest);
			
			OnShowDialog(0);		
			m_pwndOwner->ReportMessage(strTemp + strMsg);
		}
	}
	else if(pPacket->m_nType == XT_QU_ZIJINYUE && IsWindowVisible())
	{
		m_pwndOwner->m_nAccountStat &= ~AS_NEED_REFRESH_ZIJINYE;
		
		CXDZiJinYuEInfo *pReply = (CXDZiJinYuEInfo *)pPacket;
		m_pwndOwner->SetMarketKYYE(&pReply->m_hd.m_xmData.m_cSetCode, pReply->m_fKYYE);
	}
}

void CJJMairuView::OnHideDialog()
{
}

void CJJMairuView::OnShowDialog(int nMode)
{
	if(nMode & SD_RELOADDEPTSET)
	{
		return;
	}

	if(!(nMode & SD_REFRESH))
	{
		ClearInput();
		m_wndCode.SetFocus();

		ResetSFFS();
		ResetTZFS();
	}
	
	// zhuyanjun 20040602
	// 刷新、或无基金信息时，发查询请求
	// 如果无基金信息，且cSetcode为空（尚未查询帐户），不发查询请求
	// 等查询帐户成功后，会发（SD_CHANGESET）标志，这时再查询
	char cSetcode = m_pwndOwner->GetSetCodeChar();
	if(m_bQueryAllInfo && ((cSetcode != 0x20 && m_ctlList.GetItemCount() <= 0) || nMode & SD_REFRESH))
	{
		m_ctlList.DeleteAllItems();
		
		m_pwndOwner->QueryJJInfo(m_wCommand);
	}
}

void CJJMairuView::OnRequestData()
{
	if(m_pwndOwner == NULL || !UpdateData() || !IsValidData())
		return;
	
	CString strAmountTip;
	strAmountTip.LoadString(IDS_JIJIN_SHENGOU_JINE);
	if(m_wCommand == ID_JIJIN_RENGOU)
		strAmountTip.LoadString(IDS_JIJIN_RENGOU_JINE);

	CString strType;
	strType.LoadString(m_wCommand);

	CString strTip;
	strTip.Format(IDS_CONFIRM_JJWT, m_strCode, strAmountTip, m_dAmount, strType);

	// 如果需要设置投资方式，提交前提示用户选择的投资方式类型
	if(m_pwndOwner && m_pwndOwner->GetConfig(XDCFG_JJ_MAIRU_INVEST) == 'T')
	{
		CString strInvest;
		m_ctlTZFS.GetWindowText(strInvest);

		TCHAR cTZFS;
		CString strValue = m_ctlTZFS.GetWindowValue();
		if(!strValue.IsEmpty())
		{
			cTZFS = strValue.GetAt(0);
		}

		if(cTZFS == JJ_INVEST_PERCENT)	// 按比例投资
		{
			CString strPercent;
			strPercent.LoadString(IDS_INVEST_PERCENT);

			CString strTemp;
			strTemp.Format(_T("\n%s：%ld%%"), strPercent, m_nPercent);
			strInvest += strTemp;
			
		}
		strTip.Format(IDS_CONFIRM_JJWT2, m_strCode, strAmountTip, m_dAmount, strInvest, strType);
	}

	if(!strTip.IsEmpty())
	{
		UINT uType = MB_YESNO;
		CString str;
		str.LoadString(IDS_DEFAULT_BTN);
		if (str != "DefaultButton=OK")
			uType |= MB_DEFBUTTON2;
		if(MessageBox(strTip, NULL, uType) != IDYES)
			return;
	}
	else
		return;

	
	m_pwndOwner->EmptyRequestPacket();
	
	if(ID_JIJIN_RENGOU == m_wCommand)
	{
		m_nType = XT_JIJIN_RENGOU;
		m_pwndOwner->m_RequestPacket.m_nType = XT_JIJIN_RENGOU;
	}
	else if(ID_JIJIN_SHENGOU == m_wCommand || ID_JIJIN_YYSG == m_wCommand)
	{
		m_nType = XT_JIJIN_SHENGOU;
		m_pwndOwner->m_RequestPacket.m_nType = XT_JIJIN_SHENGOU;
	}
	
	wstrcpyn(m_pwndOwner->m_RequestPacket.m_szStockCode, sizeof(m_pwndOwner->m_RequestPacket.m_szStockCode), m_strCode);

	wstrcpyn(m_pwndOwner->m_RequestPacket.m_szHeTongBianHao,
					sizeof(m_pwndOwner->m_RequestPacket.m_szHeTongBianHao),m_pwndOwner->GetCurAccount());

	//金正柜台占用股东姓名从1开始的字段
	m_pwndOwner->m_RequestPacket.m_szGDXM[0] = 0x19;
	if(m_nJZMode == JJ_MODE_JZFEE || m_nJZMode == JJ_MODE_GTFEE)
	{
		CString strText = m_ctlSFFS.GetWindowValue();
		if(strText.GetLength() > 0)
			m_pwndOwner->m_RequestPacket.m_szGDXM[1] = strText.GetAt(0);
		else
			m_pwndOwner->m_RequestPacket.m_szGDXM[1] = 0x20;
	}
	if(m_nFlag == 1)	//日期预约
	{
		CTime time;
		m_ctlTime.GetTime(time);
		TCHAR szTemp[32];
		_stprintf(szTemp, _T("%d%02d%02d"), time.GetYear(), time.GetMonth(), time.GetDay());
		wstrcpyn(m_pwndOwner->m_RequestPacket.m_szNewPwd,
					sizeof(m_pwndOwner->m_RequestPacket.m_szNewPwd), szTemp);
	}
	else if(m_nFlag == 2)
	{
		TCHAR szTemp[32];
		_stprintf(szTemp, _T("T%03d"), m_lDay);
		wstrcpyn(m_pwndOwner->m_RequestPacket.m_szNewPwd,
					sizeof(m_pwndOwner->m_RequestPacket.m_szNewPwd), szTemp);
	}	
	
	m_pwndOwner->m_RequestPacket.m_cSetCode = m_pwndOwner->GetSetCodeChar();
	m_pwndOwner->m_RequestPacket.m_fWeiTuoPrice = m_dAmount;
	m_pwndOwner->OnRequest(TRUE);
}

void CJJMairuView::OnInitialUpdate()
{
	CXiadanPageBaseView::OnInitialUpdate();

	// 设置界面标题（字体）
	CString strInfo;
	strInfo.LoadString(IDS_INFO_MAIRU);
	if (strInfo.IsEmpty())
	{
		m_lbCaption.SetFontName("楷体_GB2312").SetFontSize(20).SetFontBold(TRUE);
	}
	else
	{
		m_lbCaption.SetVar(strInfo);
	}
	strInfo.LoadString(m_wCommand);
	if(!strInfo.IsEmpty())
	{
		m_lbCaption.SetWindowText(strInfo);
	}

	m_wndCode.SubclassDlgItem(IDC_CODE, this);
	m_wndCode.SetLimitText(6);

	m_wndAmount.SubclassDlgItem(IDC_AMOUNT, this);
	m_wndDayNum.SubclassDlgItem(IDC_DAYNUM, this);
	
	m_ctlList.SubclassDlgItem(IDC_LIST_JJINFO, this);

	// 是否要查询所有基金信息
	// 查询所有基金信息的前提是57357[24] == '1'
	if(m_pwndOwner && m_pwndOwner->GetConfig(XDCFG_CHAXUNJJ) == '1')
	{
		m_bQueryAllInfo = TRUE;
		m_ctlList.ShowWindow(SW_SHOW);
	}
	
	ResetSFFS();
	ResetTZFS();

	strInfo.LoadString(IDS_JIJIN_SHENGOU_JINE);
	if(m_wCommand == ID_JIJIN_RENGOU)
	{
		strInfo.LoadString(IDS_JIJIN_RENGOU_JINE);
	}
	if(!strInfo.IsEmpty())
		SetDlgItemText(IDC_STATIC_AMOUNT, strInfo);


	if(m_wCommand == ID_JIJIN_YYSG)
	{
		UINT uIDs[] = {IDC_YY_DATE, IDC_DATE, IDC_YY_DAY, IDC_DAYNUM};
		CWnd* pWnd = NULL;
		for(int i=0; i<sizeof(uIDs); i++)
		{
			pWnd = GetDlgItem(uIDs[i]);
			if(pWnd != NULL)
			{
				pWnd->ShowWindow(SW_SHOW);
			}
			pWnd = NULL;
		}
		this->CheckRadioButton(IDC_YY_DATE, IDC_YY_DAY, IDC_YY_DATE);
		OnYyDate();
	}
	else
	{
		int nHeight = 24;
		CRect rect;
		CWnd* pWnd = NULL;
		pWnd = GetDlgItem(IDC_DATE);
		if(pWnd != NULL)
		{
			pWnd->GetWindowRect(&rect);
			nHeight = rect.Height() * 2;
		}
		
		UINT uIDs[] = {IDC_RESET, IDC_NEXT};
		for(int i=0; i<sizeof(uIDs); i++)
		{
			pWnd = GetDlgItem(uIDs[i]);
			if(pWnd != NULL)
			{
				pWnd->GetWindowRect(&rect);
				rect.bottom -= nHeight;
				rect.top    -= nHeight;
				ScreenToClient(&rect);
				pWnd->MoveWindow(&rect);

				pWnd = NULL;
			}
		}
	}
/*
	// 如果不需要设置投资方式，调整控件位置
	if(m_pwndOwner && m_pwndOwner->GetConfig(XDCFG_JJ_MAIRU_INVEST) != 'T')
	{
		UINT uIDs[] = {IDC_YY_DATE, IDC_DATE, IDC_YY_DAY, IDC_DAYNUM, IDC_RESET, IDC_NEXT};
		
		int nHeight = 24;
		CRect rect;
		CWnd* pWnd = NULL;
//		pWnd = GetDlgItem(IDC_TZFS);
//		if(pWnd != NULL)
//		{
//			pWnd->GetWindowRect(&rect);
//			nHeight = rect.Height() * 2;
//		}
		for(int i=0; i<sizeof(uIDs); i++)
		{
			pWnd = GetDlgItem(uIDs[i]);
			if(pWnd != NULL && pWnd->IsWindowVisible())
			{
				pWnd->GetWindowRect(&rect);
				rect.bottom -= nHeight;
				rect.top    -= nHeight;
				ScreenToClient(&rect);
				pWnd->MoveWindow(&rect);
				
				pWnd = NULL;
			}
		}
	}
*/	
	m_pJijinChart = new CJijinChart(this);
	if(m_pJijinChart != NULL)
		m_pJijinChart->ShowWindow(SW_SHOW);	
	
	ClearInput();
	m_wndCode.SetFocus();
}

void CJJMairuView::OnSize(UINT nType, int cx, int cy) 
{
	CXiadanPageBaseView::OnSize(nType, cx, cy);
	
	if(m_pJijinChart != NULL && m_pJijinChart->GetSafeHwnd())
	{
		CWnd* pWnd = GetDlgItem(IDC_DEFAULT);
		if(pWnd != NULL)
		{
			CRect rect, rectChart;
			pWnd->GetWindowRect(&rect);
			ScreenToClient(&rect);
			m_pJijinChart->SetWindowPos(NULL, rect.left, rect.top, 0, 0, 
				        SWP_NOSIZE | SWP_NOZORDER);
		}
	}

	if(cx > 0 && cy > 0 && ::IsWindow(m_ctlList.m_hWnd))
	{
		CRect rect;
		m_ctlList.GetWindowRect(&rect);
		ScreenToClient(&rect);
		m_ctlList.MoveWindow(rect.left, rect.top, cx - rect.left, cy - rect.top);
	}
	ShowScrollBar(SB_BOTH,FALSE);
}

void CJJMairuView::OnChangeCode() 
{
	GetDlgItemText(IDC_CODE, m_strCode);

	if(m_strCode.GetLength() < 6)
	{
		ClearInput(FALSE);
		return;
	}
	m_wndCode.SetSel(0, -1);

	BOOL bNeedQueryJJInfo = TRUE;
	int nIndex = m_ctlList.FindItemEx(m_strCode, (short)JJ_CODE);
	if(nIndex >= 0)
	{
		bNeedQueryJJInfo = FALSE;

		SetDlgItemText(IDC_JIJINNAME, m_ctlList.GetItemText(nIndex, (short)JJ_NAME));
		SetDlgItemText(IDC_PRICE, m_ctlList.GetItemText(nIndex, (short)JJ_JJJZ));
		CString strMoney = m_pwndOwner->GetIndicatorText(ID_INDICATOR_MONEY);			
		SetDlgItemText(IDC_CANBUY, strMoney);
		
		CString strText = m_ctlList.GetItemText(nIndex, (short)JJ_JJGS);
		if(!strText.IsEmpty())
		{
			m_pwndOwner->SetCurSet(strText);  // 市场切换
		}

		m_pInfoList = &m_ctlList;
		if(m_pJijinChart != NULL)
			m_pJijinChart->SetJijinInfo((void*)m_pInfoList, 0, 2, nIndex);

		if(m_nJZMode == JJ_MODE_GTFEE)  //sz 基金收费方式写入
		{
			CString strValue = _T("");
			strValue = m_pwndOwner->LookUpSFFSMap(m_strCode);
			if(!strValue.IsEmpty())
			{
				m_ctlSFFS.ResetContent();

				strValue.TrimLeft();
				strValue.TrimRight();
				m_ctlSFFS.SetDropList(strValue, "0");
			}
		}

		CString strTZFS = m_ctlList.GetItemText(nIndex, (short)JJ_TZFS);
		if(!strTZFS.IsEmpty())
		{
			m_ctlTZFS.ResetContent();
			CString strDefault;
			strDefault.Format(_T("%ld"), _atol(strTZFS));
			m_ctlTZFS.SetDropList(strTZFS, strDefault);		
		}
	}
	
	if(bNeedQueryJJInfo)
	{
		m_pwndOwner->QueryJJInfo(m_wCommand, m_strCode);
	}
}

void CJJMairuView::OnYyDay() 
{
	m_nFlag = 2;
	CWnd* pWnd = GetDlgItem(IDC_DAYNUM);
	if(pWnd != NULL)
	{
		pWnd->EnableWindow(TRUE);
	}
	m_ctlTime.EnableWindow(FALSE);
}

void CJJMairuView::OnYyDate() 
{
	m_nFlag = 1;
	CWnd* pWnd = GetDlgItem(IDC_DAYNUM);
	if(pWnd != NULL)
	{
		pWnd->EnableWindow(FALSE);
	}
	m_ctlTime.EnableWindow(TRUE);
}

BOOL CJJMairuView::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->hwnd == m_ctlList.GetSafeHwnd())
	{
		if( (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
			|| pMsg->message == WM_LBUTTONDBLCLK )
		{
			int nPos = m_ctlList.GetCurSel();
			if(nPos >= 0)
			{
				CString strCode = m_ctlList.GetItemText(nPos, (short)JJ_CODE);
				SetDlgItemText(IDC_CODE, strCode);
			}
		}
	}
	
	return CXiadanPageBaseView::PreTranslateMessage(pMsg);
}


void CJJMairuView::ClearInput(BOOL bClearCode/* = TRUE*/)
{
	if(bClearCode)
	{
		SetDlgItemText(IDC_CODE, _T(""));
	}
	SetDlgItemText(IDC_JIJINNAME, _T(""));
	SetDlgItemText(IDC_CANBUY, _T(""));
	SetDlgItemText(IDC_PRICE, _T(""));
	SetDlgItemText(IDC_AMOUNT, _T(""));	
	SetDlgItemText(IDC_DAYNUM, _T("0"));

	if(m_pJijinChart != NULL)
	{
		m_pJijinChart->SetJijinInfo(NULL);
	}
}

void CJJMairuView::OnReset() 
{
	ClearInput();
	m_wndCode.SetFocus();
}

BOOL CJJMairuView::IsValidData()
{
	if(m_strCode.IsEmpty() || m_strCode.GetLength() != 6)
	{
		AfxMessageBox(IDS_JIJIN_ERROR_CODE);
		m_wndCode.SetFocus();
		m_wndCode.SetSel(0, -1);
		return FALSE;
	}

	if(!IsValidAmount())
	{
		return FALSE;
	}

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PERCENT);
	if(pEdit != NULL)
	{
		if(pEdit->IsWindowVisible() && pEdit->IsWindowEnabled())
		{
			if(!(m_nPercent > 0 && m_nPercent < 100))
			{
				AfxMessageBox(IDS_JIJIN_ERROR_PERCENT);
				pEdit->SetFocus();
				pEdit->SetSel(0, -1);
				return FALSE;
			}
		}
	}
	
	if(IsDlgButtonChecked(IDC_YY_DAY))
	{
		if(m_lDay <= 0)
		{
			AfxMessageBox(IDS_JIJIN_ERROR_YY_DAY);
			m_wndDayNum.SetFocus();
			m_wndDayNum.SetSel(0, -1);
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CJJMairuView::IsValidAmount()
{
	BOOL bValid = TRUE;

	CString strCaption(_T("提示"));
	CString strMessage(_T(""));
	UINT	nType = MB_OK;

	CString strAmountTip;
	strAmountTip.LoadString(IDS_JIJIN_SHENGOU_JINE);
	if(m_wCommand == ID_JIJIN_RENGOU)
		strAmountTip.LoadString(IDS_JIJIN_RENGOU_JINE);

	CString strDecimal;
	strDecimal.LoadString(IDS_JIJIN_AMOUNT_DECIMAL);
	UINT nDecimal = atol(strDecimal);
	if(FormatPrice(m_dAmount, nDecimal) != m_dAmount)
	{
		bValid = FALSE;

		strMessage.Format(IDS_JIJIN_AMOUNT_DECIMAL_PROMPT, strAmountTip, nDecimal);
	}

	if(bValid && m_dAmount > -0.001 && m_dAmount < 0.001)
	{
		bValid = FALSE;
		
		strMessage.Format(_T("请输入%s"), strAmountTip);
	}

	if(bValid && m_pJijinChart != NULL)
	{
		CString strAmountMin;
		m_pJijinChart->GetDlgItemText(IDC_MIN_SGJE, strAmountMin);
		if(m_wCommand == ID_JIJIN_RENGOU)
			m_pJijinChart->GetDlgItemText(IDC_MIN_RGJE, strAmountMin);

		double fAmountMin = atof(strAmountMin);
		if(fAmountMin > 0 && m_dAmount < fAmountMin)
		{
			bValid = FALSE;
			strMessage.Format(IDS_JIJIN_AMOUNT_LIMIT, strAmountTip, strAmountTip);

			nType = MB_YESNO;
		}
	}

	if(!bValid)
	{
		if(MessageBox(strMessage, strCaption, nType) == IDYES)
		{
			return TRUE;
		}
		m_wndAmount.SetFocus();
		m_wndAmount.SetSel(0, -1);
	}

	return bValid;
}


void CJJMairuView::OnSelchangeInvestType() 
{
	TCHAR cTZFS;
	CString strText = m_ctlTZFS.GetWindowValue();
	if(!strText.IsEmpty())
	{
		cTZFS = strText.GetAt(0);
	}
	
	CWnd* pWnd = GetDlgItem(IDC_PERCENT);
	if(pWnd != NULL)
	{
		if(cTZFS == JJ_INVEST_PERCENT)		// 按比例投资
		{
			pWnd->EnableWindow(TRUE);
		}
		else
		{
			SetDlgItemText(IDC_PERCENT, _T("0"));
			pWnd->EnableWindow(FALSE);
		}
	}
}

void CJJMairuView::ResetSFFS()
{
	CString strInfo;
	strInfo.LoadString(IDS_JZ_MODE);
	if(!strInfo.IsEmpty())
	{
		// 是否需要收费方式
		if(strInfo.GetAt(0) != '0')
		{
			m_nJZMode = JJ_MODE_JZFEE;
			if(strInfo.GetAt(0) == '2')
			{
				m_nJZMode = JJ_MODE_GTFEE;
			}
			
			UINT uIDs[] = {IDC_STATIC_SFFS, IDC_SFFS};
			CWnd *pWnd = NULL;
			for(int i=0; i<sizeof(uIDs); i++)
			{
				pWnd = GetDlgItem(uIDs[i]);
				if(pWnd != NULL)
				{
					pWnd->ShowWindow(SW_SHOW);
					pWnd = NULL;
				}
			}
			
			m_ctlSFFS.ResetContent();
			
			CString strSFFS;
			strSFFS.LoadString(IDS_SFFS);
			if(!strSFFS.IsEmpty())
			{
				CString strDefault;
				strDefault.Format(_T("%ld"), _atol(strSFFS));
				m_ctlSFFS.SetDropList(strSFFS, strDefault);
			}
		}
	}
}


void CJJMairuView::ResetTZFS()
{
	// 申购、认购成功后，是否需要设置投资方式
	if(m_pwndOwner && m_pwndOwner->GetConfig(XDCFG_JJ_MAIRU_INVEST) == 'T')
	{
		UINT uIDs[] = {IDC_TZFS, IDC_STATIC_TZFS, IDC_PERCENT, IDC_STATIC_PERCENT};
		CWnd* pWnd = NULL;
		for(int i = 0; i< sizeof(uIDs); i++)
		{
			pWnd = GetDlgItem(uIDs[i]);
			if(pWnd != NULL)
			{
				pWnd->ShowWindow(SW_SHOW);
				pWnd = NULL;
			}
		}

		m_ctlTZFS.ResetContent();
		
		CString strTZFS;
		strTZFS.LoadString(IDS_INVEST_TYPE);
		if(!strTZFS.IsEmpty())
		{
			CString strDefault;
			strDefault.Format(_T("%ld"), _atol(strTZFS));
			m_ctlTZFS.SetDropList(strTZFS, strDefault);
		}
	}
}

void CJJMairuView::SetInvestType()
{
	m_pwndOwner->EmptyRequestPacket();
	m_pwndOwner->m_RequestPacket.m_nType = XT_JIJIN_INVEST;
	
	TCHAR cTZFS;
	CString strText = m_ctlTZFS.GetWindowValue();
	if(!strText.IsEmpty())
	{
		cTZFS = strText.GetAt(0);
		if(cTZFS == JJ_INVEST_PERCENT)	// 按比例投资
		{
			m_pwndOwner->m_RequestPacket.m_nWeiTuoAmount = m_nPercent;
		}
		m_pwndOwner->m_RequestPacket.m_fWeiTuoPrice = (float)(cTZFS - '0');
	}
	else	// 如果没有选择投资方式，提示信息，返回
	{
		CString strType;
		strType.LoadString(m_wCommand);

		CString strPrompt;
		strPrompt.Format(IDS_COMMIT_SUCCESS1, strType, m_strHtbh);

		CString strErrorMsg;
		strErrorMsg.LoadString(IDS_JJMR_INVEST_NO_TYPE);

		strPrompt += strErrorMsg;

		OnShowDialog(0);
		m_pwndOwner->ReportMessage(strPrompt);
		return;
	}

	m_pwndOwner->m_RequestPacket.m_szGDXM[0] = 0x20;
	if(m_nJZMode == JJ_MODE_JZFEE || m_nJZMode == JJ_MODE_GTFEE)
	{
		CString strText = m_ctlSFFS.GetWindowValue();
		if(strText.GetLength() > 0)
			m_pwndOwner->m_RequestPacket.m_szGDXM[1] = strText.GetAt(0);
		else
			m_pwndOwner->m_RequestPacket.m_szGDXM[1] = 0x20;
	}
	
	GetDlgItemText(IDC_CODE, m_strCode);
	wstrcpyn(m_pwndOwner->m_RequestPacket.m_szStockCode, sizeof(m_pwndOwner->m_RequestPacket.m_szStockCode), m_strCode);
	
	m_pwndOwner->m_RequestPacket.m_cSetCode = m_pwndOwner->GetSetCodeChar();
	
	wstrcpyn(m_pwndOwner->m_RequestPacket.m_szHeTongBianHao, sizeof(m_pwndOwner->m_RequestPacket.m_szHeTongBianHao), m_pwndOwner->GetCurAccount());

	m_pwndOwner->OnRequest();
}
