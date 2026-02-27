
#include "stdafx.h"
#include "xdcomm.h"
#include "xiadan.h"
#include "rsakey.h"
#include "dataserver.h"

#include "packdes.h"

extern void (WINAPI *g_pfnDoXiaDan)(void *, unsigned short, char **, int *);
extern double fWeituoVersion;

extern void DoXiaDanEx(void *pAsk, unsigned short nNumber, char **pReplyData, int *pcbReplyData, CXiaDanUser* pUserInfo);

CMutex CXiaDanManager::m_DesMutex;
CMutex CXiaDanManager::m_RsaMutex;

DWORD CXiaDanManager::m_dwInstanceCounter = 0;

CXiaDanManager::CXiaDanManager(long lArg)
{
	m_dwInstanceCounter++;
	m_dwInstanceID = m_dwInstanceCounter;

	m_lArg = lArg;
	m_nPendingRequest = 0;
	m_tmLast = CTime::GetCurrentTime();
	m_nWeiTuoMode = 0;
	m_nMaxLinkTime = 0;
}

CXiaDanManager::~CXiaDanManager()
{
	POSITION pos = m_map.GetStartPosition();
	while (pos != NULL)
	{
		void *pKey;
		void *pValue;
		m_map.GetNextAssoc(pos, pKey, pValue);
		CXiaDanUser *pUser = (CXiaDanUser *)pValue;
		OnUserLogout(pUser);
		delete pUser;
	}
}

BOOL CXiaDanManager::OnRequest(void *pAsk, long nLen, void *pPrivateData)
{
	if (!g_pfnDoXiaDan)
	{
		return DoMore(pAsk, nLen, pPrivateData);
	}
	if (nLen < sizeof(unsigned short))
	{
		return FALSE;
	}
	char *pData = new char[nLen];
	if (!pData)
	{
		return FALSE;
	}
	memcpy(pData, pAsk, nLen);
	CXiaDanRequest *pPacket = (CXiaDanRequest *)pData;
	CXiaDanUser *pUser = NULL;
	BOOL bPlanText = FALSE;
	if(pPrivateData != NULL && (*(int*)pPrivateData & XT_PLAINTEXT))
	{
		bPlanText = TRUE;
	}
	switch ((unsigned short)pPacket->m_nFlag)
	{
		case XDCOMM_FLAG2:
		case XDCOMM_FLAG1:
			if ((unsigned short)pPacket->m_nFlag == XDCOMM_FLAG2)
			{
				if (nLen < sizeof(CXiaDanRequest2))
				{
					delete [] pData;
					return FALSE;
				}
				CString strError = IsValidPacket2(pData, nLen, pUser, bPlanText);
				WriteRequestTrace(pUser, pData, nLen, strError);
				if(!strError.IsEmpty())
				{
					if (pUser)
					{
						pUser->m_nError++;
					}
					delete [] pData;
					TRACE(strError);
					TRACE("\n");
					return FALSE;
				}
			}
			else
			{
				if (nLen < sizeof(CXiaDanRequest))
				{
					delete [] pData;
					return FALSE;
				}
				if (!IsValidPacket(pData, nLen, pUser))
				{
					delete [] pData;
					return FALSE;
				}
			}

			if(pPrivateData != NULL)
			{
				if(pUser->m_pPrivateData != NULL)
				{
					delete[] pUser->m_pPrivateData;
				}
				pUser->m_pPrivateData = new int;
				*(int*)(pUser->m_pPrivateData) = *(int*)pPrivateData;	
				pPrivateData = pUser->m_pPrivateData;
			}
	
			if (pPacket->m_nType == XT_SYS_LOGOUT)
			{
				pUser->m_bDead = TRUE;
				delete [] pData;
			}
			else if (pPacket->m_nType == XT_SYS_ECHO)
			{
				if(m_nMaxLinkTime <= 0)
				{
					pUser->m_nStatus = 0;
				}
				pUser->m_tmLast = CTime::GetCurrentTime();
				delete [] pData;
			}
			else if (pPacket->m_nType == XT_SYS_ECHODES || pPacket->m_nType == XT_RAW_DATA)
			{
				delete [] pData;
			}
			else
			{
				m_nPendingRequest++;
				pUser->m_nPendingRequest++;
				SubmitRequest(pUser, pData, nLen, pPrivateData);
			}
			break;
		case XDCOMM_FLAG0:
			if (nLen < sizeof(COldXiaDanRequest) || !IsValidOldPacket(pData, nLen, pUser))
			{
				delete [] pData;
				return FALSE;
			}
			if (((COldXiaDanRequest *)pData)->m_nType == XT_SYS_ECHO)
			{
				if(m_nMaxLinkTime <= 0)
				{
					pUser->m_nStatus = 0;
				}
				pUser->m_tmLast = CTime::GetCurrentTime();
				delete [] pData;
				break;
			}

			m_nPendingRequest++;
			SubmitRequest(pUser, pData, nLen, pPrivateData);
			break;
		default:
			delete [] pData;
			return FALSE;
	}
	return TRUE;
}

void CXiaDanManager::SubmitRequest(CXiaDanUser *pUserInfo, void *pAsk, long nLen, 
	void *pPrivateData)
{
	XiaDanProc(pUserInfo, pAsk, nLen, pPrivateData);
}

void CXiaDanManager::XiaDanProc(CXiaDanUser *pUserInfo, void *pAsk, long nLen, 
	void *pPrivateData)
{
	if (g_pfnDoXiaDan)
	{
		char *pszBuffer = NULL;
		char *pszSendData = NULL;
		long cbBuffer = 0;
		unsigned short nNumber = GetRequestId(pUserInfo);
		int nTmp = 0;
		CXiaDanRequest *pRequest = (CXiaDanRequest *)pAsk;
		BOOL bNextPage = FALSE;
		int nReturnCode = XD_ERROR_INVALID;
		switch (pRequest->m_nFlag)
		{
			case XDCOMM_FLAG2:
			{
				BOOL bPlanText = FALSE;
				if(pPrivateData != NULL && (*(int*)pPrivateData & XT_PLAINTEXT))
				{
					bPlanText = TRUE;
				}
				CXiaDanRequest2 *pAsk2 = (CXiaDanRequest2 *)pAsk;
				CXiaDanRequest ask;
				ask.m_nFlag = XDCOMM_FLAG2;
				ask.m_nType = pAsk2->m_nType;
				ask.m_nId = pAsk2->m_nId;
				if(!pUserInfo->m_strPeerName.IsEmpty())
				{
					ask.m_lSequence = (long)inet_addr(pUserInfo->m_strPeerName);
				}
				memcpy(ask.m_szAccount, pAsk2->m_szAccount, sizeof(CXiaDanRequest2) - (int)((char *)pAsk2->m_szAccount - (char *)pAsk2));
				int nPacketType = ask.m_nType;
				if (ask.m_nType == XT_SYS_LOGIN2)
				{
					ask.m_nType = XT_SYS_LOGIN;
				}
				if (ask.m_nType == XT_SYS_LOGIN)
				{
					ask.m_nType = XT_SYS_LOGIN_RSA;
					ask.m_szAccount[sizeof(ask.m_szAccount) - 1] = '\0';
				}
				else if(ask.m_nType & XT_CHECK_ACCOUNT)
				{
					UnLockAccount(ask.m_szAccount, LI_TONGXUN);
				}
				//New: 修改通讯密码 
				char szNewPrivKey[1440 + 514];
				if (ask.m_nType == XT_CHG_TONGXUN)
				{
					BOOL bRaw = FALSE;
					if(!strcmp(ask.m_szHeTongBianHao, "RawPassword"))
					{
						bRaw = TRUE;
					}
					if(!GenerateRsaKeyPairAndDES(ask.m_szNewPwd, bRaw, 
												szNewPrivKey, &szNewPrivKey[514]))
					{
						nTmp = 0;
					}
					else
					{
						nTmp = 1440 + 514;
						pszBuffer = szNewPrivKey;
						ask.m_szPwd[0] = '\0';
					}
				}
				if(DoMore(&ask, sizeof(ask), pUserInfo))
				{
					break;
				}
				// End
				long lOldPage = ask.m_nWeiTuoAmount;
				//(*g_pfnDoXiaDan)(&ask, nNumber, &pszBuffer, &nTmp);
				DoXiaDanEx(&ask, nNumber, &pszBuffer, &nTmp, pUserInfo);
				if((lOldPage + 1) == ask.m_nWeiTuoAmount)
				{
					bNextPage = TRUE;
					pAsk2->m_nWeiTuoAmount = ask.m_nWeiTuoAmount;
				}
				cbBuffer = nTmp;
				if (cbBuffer <= 0)
				{
					pszSendData = NULL;
					break;
				}
				char *pszBuffer2 = new char[cbBuffer + 120];
				if (!pszBuffer2)
				{
					delete [] pszBuffer;
					break;
				}
				CXiaDanReply *pReply = (CXiaDanReply *)pszBuffer;
				CXiaDanReply2 *pReply2 = (CXiaDanReply2 *)pszBuffer2;
				pReply2->m_nFlag = XDCOMM_FLAG2;
				pReply2->m_nType = pReply->m_nType;
				pReply2->m_nId = pReply->m_nId;
				memcpy(&pReply2->m_nReturnCode, &pReply->m_nReturnCode, cbBuffer - 24);
				delete [] pszBuffer;
				cbBuffer += 120;

				nReturnCode = pReply2->m_nReturnCode;
				pszSendData = new char[cbBuffer + 8];
				if (!pszSendData)
				{
					break;
				}
				// New
				if (nPacketType == XT_CHG_TONGXUN
					&& pReply2->m_nReturnCode == XD_SECCESS)
				{
					if(fWeituoVersion > 3.02)
					{
						//memcpy(pUserInfo->m_szRSAKey,  szNewPrivKey, 514);
						//memcpy(pUserInfo->m_szPrivKey, &szNewPrivKey[514], 1440);
					}
					else
					{
						memcpy(pUserInfo->m_szPrivKey, szNewPrivKey, 1440);
					}
				} 
				// End
				if (nPacketType == XT_SYS_LOGIN || nPacketType == XT_SYS_LOGIN2)
				{
					pReply2->m_nType &= ~XT_SYS_LOGIN_RSA;
					pReply2->m_nType |= XT_SYS_LOGIN;
					CString strError;
					if(IsAccountLocked(ask.m_szAccount, strError, LI_TONGXUN))
					{
						pReply2->m_nReturnCode = XD_ERROR_INVALID;
						nReturnCode = pReply2->m_nReturnCode;
						strcpy(pReply2->m_szReturnText, strError);
						//cbBuffer = sizeof(CXiaDanReply2);
					}
					if (pReply2->m_nReturnCode == XD_SECCESS)
					{
						pUserInfo->m_strAccount = ask.m_szAccount;
						//
						if (nPacketType == XT_SYS_LOGIN)
						{
							CreateKey1(pUserInfo->m_szKey1, (unsigned char *)pAsk2->m_szAccount);
						}		
						unsigned char szKey2[8];
						CreateKey2(szKey2);
						memcpy(pUserInfo->m_szKey2, szKey2, 8);
						CXDKeyInfo2 *pKeyInfo = (CXDKeyInfo2 *)pReply2;
						strcpy(pReply2->m_szReturnText, m_strServerDes); //"WTServer-DES");
						memcpy(pUserInfo->m_szRSAKey, pKeyInfo->m_szPubKey, sizeof(pKeyInfo->m_szPubKey));
						// New
						memcpy(pUserInfo->m_szPrivKey, pKeyInfo->m_szPrivKey, sizeof(pKeyInfo->m_szPrivKey));						
						//End
						memcpy(pKeyInfo->m_szPubKey, GetMyPubKey(), sizeof(pKeyInfo->m_szPubKey));
						if(!bPlanText)
						{
							unsigned int nTmp;
							unsigned char szDesKey[128];
							
							EncryptPacket(szKey2, 8, szDesKey, &nTmp, pUserInfo->m_szRSAKey);					
							
							//CSingleLock lock(&m_RsaMutex);
							//lock.Lock();
							//Rx_EncryptPacket(szKey2, 8, szDesKey, &nTmp, pUserInfo->m_szRSAKey);					
							//lock.Unlock();
							
							pKeyInfo->m_nKeySize = (unsigned short)nTmp;
							memset(pKeyInfo->m_szDesKey, 0, sizeof(pKeyInfo->m_szDesKey));
							memcpy(pKeyInfo->m_szDesKey, szKey2, 8);

							EncodePacket2(pUserInfo, pszBuffer2, pszSendData, cbBuffer);

							pReply2 = (CXiaDanReply2 *)pszSendData;
							memset(pReply2->m_szMac, 0, 128);
							unsigned char szMac[16];
							
							DigestPacket((unsigned char *)pReply2, cbBuffer, szMac); 
							
							//lock.Lock();
							//Rx_DigestPacket((unsigned char *)pReply2, cbBuffer, szMac); 
							//lock.Unlock();
							
							memcpy(pReply2->m_szMac, szMac, 16);

							pKeyInfo = (CXDKeyInfo2 *)pszSendData;
							memcpy(pKeyInfo->m_szDesKey, szDesKey, nTmp);
						}
						else
						{
							/*
							unsigned char szDigest[16];
							unsigned char szDesKey1[8];
							unsigned char szDesKey2[8];
							Rx_DigestPacket((unsigned char *)pAsk2->m_szPwd, strlen(pAsk2->m_szPwd), szDigest);

							memcpy(szDesKey1, szDigest, 8);
							memcpy(szDesKey2, &szDigest[8], 8);
							char *psz = new char[1440];
							memcpy(psz, pKeyInfo->m_szPrivKey, 1440);
							long lNoUse = 1440;
							CSingleLock lock(&m_DesMutex);
							lock.Lock();
							Packet3Des(psz, psz, lNoUse, (const char *)szDesKey1, (const char *)szDesKey2, 1);
							lock.Unlock();
							memcpy(szDigest, psz, 16);
							memcpy(psz, psz + 16, 1440 - 16);
							unsigned char szDigest2[16];
							CSingleLock lock2(&m_RsaMutex);
							lock2.Lock();
							Rx_DigestPacket((unsigned char *)psz, 1440 - 16, szDigest2);
							lock2.Unlock();
							delete [] psz;
							cbBuffer = sizeof(CXiaDanReply2);
							if(memcmp(szDigest, szDigest2, 16))
							{
								pReply2->m_nReturnCode = XD_ERROR_INVALID;
								nReturnCode = pReply2->m_nReturnCode;
								strcpy(pReply2->m_szReturnText, "帐号或通讯密码错！");
							}
							else
							{
								memcpy(pReply2->m_szReturnText, szKey2, 8);
							}
								
							EncodePacket2(pUserInfo, pszBuffer2, pszSendData, cbBuffer);
							*/

							if(!VerifyRsaPrivKey(pAsk2->m_szPwd, TRUE, (char*)pKeyInfo->m_szPrivKey))
							{
								pReply2->m_nReturnCode = XD_ERROR_INVALID;
								nReturnCode = pReply2->m_nReturnCode;
								strcpy(pReply2->m_szReturnText, "帐号或通讯密码错！");
							}
							else
							{
								memcpy(pReply2->m_szReturnText, pUserInfo->m_szKey2, 8);
							}
							
							EncodePacket2(pUserInfo, pszBuffer2, pszSendData, cbBuffer);
						}
						LockAccount(ask.m_szAccount, LI_TONGXUN);
					}
					else
					{
						pUserInfo->m_bDead = TRUE;
						EncodePacket2(pUserInfo, pszBuffer2, pszSendData, cbBuffer);
						
						pReply2 = (CXiaDanReply2 *)pszSendData;
						memset(pReply2->m_szMac, 0, 128);
						unsigned char szMac[16];
						
						DigestPacket((unsigned char *)pReply2, cbBuffer, szMac); 
						
						//CSingleLock lock(&m_RsaMutex);
						//lock.Lock();
						//Rx_DigestPacket((unsigned char *)pReply2, cbBuffer, szMac); 
						//lock.Unlock();
						
						memcpy(pReply2->m_szMac, szMac, 16);
						
						DigestPacket((unsigned char *)pReply2, nLen, szMac); 
					}
				}					 
				else
				{
					if(ask.m_nType & XT_CHECK_ACCOUNT)
					{
						CString strError;
						if(IsAccountLocked(ask.m_szAccount, strError, LI_JIAOYI))
						{
							pReply2->m_nReturnCode = XD_ERROR_INVALID;
							nReturnCode = pReply2->m_nReturnCode;
							strcpy(pReply2->m_szReturnText, strError);
						}
						else if(pReply2->m_nReturnCode == XD_SECCESS)
						{
							//unsigned char szAccount[62];
							unsigned char szAccount[48];
							memset(szAccount, 0, sizeof(szAccount));
							memcpy(szAccount, pReply2->m_szZJZH, sizeof(szAccount));
							DigestPacket(szAccount, sizeof(szAccount), pUserInfo->m_szAccountDigest);
							//Rx_DigestPacket(szAccount, sizeof(szAccount), pUserInfo->m_szAccountDigest);
							pUserInfo->m_strAccount = ask.m_szAccount;
							
							UnLockAccount(ask.m_szAccount, LI_JIAOYI);
						}
						else if((pReply2->m_nReturnCode == XD_ERROR_INVALID) &&
							     (ask.m_nType == XT_CHECK_ACCOUNT))
						{
							LockAccount(ask.m_szAccount, LI_JIAOYI);
						}
					}
					EncodePacket2(pUserInfo, pszBuffer2, pszSendData, cbBuffer);
				}
				delete [] pszBuffer2;
				break;
			}
			case XDCOMM_FLAG1:
			{
				int nPacketType = pRequest->m_nType;
				if (pRequest->m_nType == XT_SYS_LOGIN2)
				{
					pRequest->m_nType = XT_SYS_LOGIN;
				}
				//(*g_pfnDoXiaDan)(pAsk, nNumber, &pszBuffer, &nTmp);
				DoXiaDanEx(pAsk, nNumber, &pszBuffer, &nTmp, pUserInfo);
				cbBuffer = nTmp;
				if (cbBuffer <= 0)
				{
					pszSendData = NULL;
					break;
				}
				pszSendData = new char[cbBuffer + 8];
				if (!pszSendData)
				{
					delete [] pszBuffer;
					break;
				}
				CXiaDanRequest *pPacket = (CXiaDanRequest *)pAsk;
				CXiaDanReply *pReply = (CXiaDanReply *)pszBuffer;
				nReturnCode = pReply->m_nReturnCode;
				if (nPacketType == XT_SYS_LOGIN)
				{
					pUserInfo->m_strAccount = pRequest->m_szAccount;
					CreateKey1(pUserInfo->m_szKey1, (unsigned char *)pPacket->m_szAccount);		
					memcpy(pUserInfo->m_szKey2, pReply->m_szReturnText, 8);	
					//
					unsigned char szKey2[8];
					CreateKey2(szKey2);
					memcpy(pReply->m_szReturnText, szKey2, 8);
					EncodePacket(pUserInfo, pszBuffer, pszSendData, cbBuffer);
					memcpy(pUserInfo->m_szKey2, szKey2, 8);
				}					 
				else if (nPacketType == XT_SYS_LOGIN2)
				{
					pUserInfo->m_strAccount = pRequest->m_szAccount;
					memcpy(pUserInfo->m_szKey2, pReply->m_szReturnText, 8);	
					unsigned char szKey2[8];
					CreateKey2(szKey2);
					memcpy(pReply->m_szReturnText, szKey2, 8);
					EncodePacket(pUserInfo, pszBuffer, pszSendData, cbBuffer);
					memcpy(pUserInfo->m_szKey2, szKey2, 8);
				}
				else
				{
					EncodePacket(pUserInfo, pszBuffer, pszSendData, cbBuffer);
				}
				delete [] pszBuffer;
				break;
			}
		}
		if (pszSendData)
		{
			SendData(pszSendData, cbBuffer, pPrivateData);
			CXiaDanReply *p = (CXiaDanReply *)pszSendData;
			if((nReturnCode == XD_SECCESS) && 
				   ((p->m_nType & XT_SYS_LOGIN) || (p->m_nType & XT_CHECK_ACCOUNT)))
			{
				if (pUserInfo)
				{
					pUserInfo->m_bVerified = TRUE;
				}
			}
			delete [] pszSendData;
		}
		if(bNextPage)
		{
			XiaDanProc(pUserInfo, pAsk, nLen, pPrivateData);
			return;
		}
	}
	m_nPendingRequest--;
	if (pUserInfo)
	{
		pUserInfo->m_nPendingRequest--;
	}
	delete [] (char *)pAsk;
}

void CXiaDanManager::SendData(void *pData, long nLen, void *pPrivateData)
{
}

unsigned short CXiaDanManager::GetRequestId(CXiaDanUser *pUser)
{
	return pUser->m_nRequestId;
}

BOOL CXiaDanManager::IsValidOldPacket(void *pszData, long nLen, CXiaDanUser * &pUser)
{
	COldXiaDanRequest *pHead = (COldXiaDanRequest *)pszData;	
	if (pHead->m_nFlag != XDCOMM_FLAG0)
	{
		return FALSE;
	}
	if (pHead->m_nType == XT_CHECK_ACCOUNT)
	{
		void *pKey = (void *)pHead->m_nId;
		void *pValue;
		if (m_map.Lookup(pKey, pValue))
		{
			return FALSE;
		}
		pUser = new CXiaDanUser(this);
		if (pUser == NULL)
		{
			return FALSE;
		}
		if (pKey == NULL)
		{
			pKey = (void *)pUser;
			pHead->m_nId = (long)pKey;
		}
		pUser->m_nVer = 0;
		pUser->m_lId = (long)pKey;
		pUser->m_bVerified = TRUE;
		m_map.SetAt(pKey, (void *)pUser);
		OnUserLogin(pUser, pszData, nLen);
	}
	else
	{
		void *pKey = (void *)pHead->m_nId;
		void *pValue;
		if (!m_map.Lookup(pKey, pValue))
		{
			return FALSE;
		}
		pUser = (CXiaDanUser *)pValue;
	}
	pUser->m_tmLast = CTime::GetCurrentTime();
	if(pHead->m_nType != XT_SYS_ECHO)
	{
		pUser->m_nStatus = 0;
	}
	return TRUE;
}

BOOL CXiaDanManager::IsValidPacket(void *pszData, long nLen, CXiaDanUser * &pUser)
{
	CXiaDanRequest *pHead = (CXiaDanRequest *)pszData;	
	if (pHead->m_nFlag != XDCOMM_FLAG1)
	{
		return FALSE;
	}
	if (pHead->m_nType == XT_SYS_LOGIN)
	{
		void *pKey = (void *)pHead->m_nId;
		void *pValue;
		if (m_map.Lookup(pKey, pValue))
		{
			return FALSE;
		}
		pUser = new CXiaDanUser(this);
		if (pUser == NULL)
		{
			return FALSE;
		}
		if (pKey == NULL)
		{
			pKey = (void *)pUser;
			pHead->m_nId = (long)pKey;
		}
		pUser->m_lId = (long)pKey;
		m_map.SetAt(pKey, (void *)pUser);
		OnUserLogin(pUser, pszData, nLen);
	}
	else
	{
		void *pKey = (void *)pHead->m_nId;
		void *pValue;
		if (!m_map.Lookup(pKey, pValue))
		{
			return FALSE;
		}
		pUser = (CXiaDanUser *)pValue;

		int nOffset = (char *)pHead->m_szMac - (char *)pHead;
		nLen -= nOffset;
		char *pszBuffer = (char *)pszData + nOffset;
		
		//SPacket3Des(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey2, 1);
		//SPacket3Des(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey1, 1);
		
		SPacket3Des(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey2, (const char *)pUser->m_szKey1, 1);
		//CSingleLock lock(&m_DesMutex);
		//lock.Lock();
		//PacketDes(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey2, 1);
		//PacketDes(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey1, 1);
		//lock.Unlock();
		
		nLen += nOffset;
	
		unsigned char szMac[8];
		MakeMac((unsigned char _huge *)pszData, nLen, szMac);
		BOOL bValid = TRUE;
		for (int i = 0; i < 8; i++)
		{
			if (szMac[i] != '\0')
			{
				bValid = FALSE;
				break;
			}
		}
		if (!bValid)
		{
			return FALSE;
		}
	}
	
	if (pHead->m_lTime < pUser->m_lPeerTime)
	{
		return FALSE;
	}
	pUser->m_lPeerTime = pHead->m_lTime;
	if (pHead->m_lSequence <= pUser->m_lPeerSequence)
	{
		return FALSE;
	}
	pUser->m_lPeerSequence = pHead->m_lSequence;
	pUser->m_tmLast = CTime::GetCurrentTime();
	if(pHead->m_nType != XT_SYS_ECHO)
	{
		pUser->m_nStatus = 0;
	}
	return TRUE;
}

void streleft(char* psz, int nLen)
{
	int nStrlen = strlen(psz);
	for(int i = nStrlen; i < nLen; i++)
	{
		psz[i] = '\0';
	}
}

CString CXiaDanManager::IsValidPacket2(void *pszData, long nLen, CXiaDanUser * &pUser, BOOL bPlanText)
{
	CXiaDanRequest2 *pHead = (CXiaDanRequest2 *)pszData;	
	if (pHead->m_nFlag != XDCOMM_FLAG2)
	{
		return "请求包标志错";
	}
	void *pKey = (void *)pHead->m_nId;
	void *pValue = NULL;
	m_map.Lookup(pKey, pValue);
	pUser = (CXiaDanUser *)pValue;
	if (pValue == NULL && (pHead->m_nType == XT_SYS_LOGIN || 
	                   ((pHead->m_nType & XT_CHECK_ACCOUNT) && bPlanText)))
	{
		pUser = new CXiaDanUser(this);
		if (pUser == NULL)
		{
			return "内部错误：内存不足";
		}
		pUser->m_nVer = 2;
		if(bPlanText)
		{
			pUser->m_nVer = 3;
		}
		if (pKey == NULL)
		{
			pKey = (void *)pUser;
			pHead->m_nId = (long)pKey;
		}
		pUser->m_lId = (long)pKey;
		pUser->m_strAccount = pHead->m_szAccount;
		m_map.SetAt(pKey, (void *)pUser);
		OnUserLogin(pUser, pszData, nLen);
	}
	else if(pHead->m_nType == XT_SYS_ECHODES)
	{
		if (pUser == NULL)
		{
			return "内部错误：ID不存在";
		}
		if (pUser->m_bDead)
		{
			return "内部错误：bDead";
		}
		
		CXDDesKeyRequest* pRequst = (CXDDesKeyRequest*)pHead;
		if(bPlanText)
		{
			memcpy(pUser->m_szKey1, pRequst->m_szDesKey, 8);
			memcpy(pUser->m_szKey2, &pRequst->m_szDesKey[8], 8);
		}
		else
		{
			unsigned char szMac[128];
			memcpy(szMac, pHead->m_szMac, 128);
			memset(pHead->m_szMac, 0, 128);

			BOOL bValid = VerifyPacketSignature((unsigned char*)pszData, nLen, szMac, (void*)pUser->m_szRSAKey);
			
			//CSingleLock lock(&m_RsaMutex);
			//lock.Lock();
			//BOOL bValid = Rx_VerifyPacketSignature((unsigned char *)pszData, nLen, szMac, pUser->m_szRSAKey);
			//lock.Unlock();

			if (!bValid)
			{
				return "验证签名错";
			}
			unsigned char szDesKey[128];
			unsigned int nTmp;
						
			DecryptPacket(pRequst->m_szDesKey, pRequst->m_nKeySize, szDesKey, &nTmp, GetMyPrivKey());
			
			//lock.Lock();
			//Rx_DecryptPacket(pRequst->m_szDesKey, pRequst->m_nKeySize, szDesKey, &nTmp, GetMyPrivKey());
			//lock.Unlock();
			
			memcpy(pUser->m_szKey1, szDesKey, 8);
			memcpy(pUser->m_szKey2, &szDesKey[8], 8);
		}
	}
	else if(pHead->m_nType == XT_RAW_DATA)
	{
		return "";
	}
	else
	{
		if (pUser == NULL)
		{
			return "内部错误：ID不存在";
		}
		if (pUser->m_bDead)
		{
			return "内部错误：bDead";
		}

		if(!bPlanText)
		{
			int nOffset = (char *)pHead->m_szMac - (char *)pHead;
			nLen -= nOffset;
			char *pszBuffer = (char *)pszData + nOffset;
			
			SPacket3Des(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey2, (const char *)pUser->m_szKey1, 1);
			
			//CSingleLock lock2(&m_DesMutex);
			//lock2.Lock();
			//Packet3Des(pszBuffer, pszBuffer, nLen, (const char *)pUser->m_szKey2, (const char *)pUser->m_szKey1, 1);
			//lock2.Unlock();
			
			nLen += nOffset;
		
			unsigned char szMac[128];
			memcpy(szMac, pHead->m_szMac, 128);
			memset(pHead->m_szMac, 0, 128);
			
			BOOL bValid = VerifyPacketSignature((unsigned char *)pszData, nLen, szMac, pUser->m_szRSAKey);
			
			//CSingleLock lock(&m_RsaMutex);
			//lock.Lock();
			//BOOL bValid = Rx_VerifyPacketSignature((unsigned char *)pszData, nLen, szMac, pUser->m_szRSAKey);
			//lock.Unlock();
			
			if (!bValid)
			{
				return "验证签名错";
			}
		}
	}
	
	//if (pHead->m_nType != XT_SYS_LOGIN2 && pHead->m_nType != XT_SYS_LOGIN && pHead->m_nType != XT_CHECK_ACCOUNT)
	if ((pHead->m_nType < XT_SYS_LOGIN || pHead->m_nType > XT_SYS_LOGIN2) && 
		      !(pHead->m_nType & XT_CHECK_ACCOUNT) && (pHead->m_nType != XT_CHG_TONGXUN))
	{
		unsigned char szDigest[16];
		//unsigned char szAccount[62];
		unsigned char szAccount[48];
		memset(szAccount, 0, sizeof(szAccount));
		
		streleft(pHead->m_szZJZH, sizeof(pHead->m_szZJZH));
		streleft(pHead->m_szSHZH, sizeof(pHead->m_szSHZH));
		streleft(pHead->m_szSZZH, sizeof(pHead->m_szSZZH));
		//streleft(pHead->m_szJJZH, sizeof(pHead->m_szJJZH));
		
		memcpy(szAccount, pHead->m_szZJZH, sizeof(szAccount));
		//Rx_DigestPacket(szAccount, sizeof(szAccount), szDigest);
		DigestPacket(szAccount, sizeof(szAccount), szDigest);
		
		if(memcmp(pUser->m_szAccountDigest, szDigest, sizeof(szDigest)) || pUser->m_strAccount != pHead->m_szAccount)
		{
			return "帐户被篡改";
		}
	} 

	if (pHead->m_lTime < pUser->m_lPeerTime)
	{
		return "时标错误";
	}
	pUser->m_lPeerTime = pHead->m_lTime;
	if (pHead->m_lSequence <= pUser->m_lPeerSequence)
	{
		return "包序列错误";
	}
	pUser->m_lPeerSequence = pHead->m_lSequence;
	pUser->m_tmLast = CTime::GetCurrentTime();
	if(pHead->m_nType != XT_SYS_ECHO)
	{
		pUser->m_nStatus = 0;
	}
	return "";
}

void CXiaDanManager::EncodePacket(CXiaDanUser *pUserInfo, char *pszSrc, char * pszDest, long & nLen)
{
	CXiaDanReply *pReply = (CXiaDanReply *)pszSrc;
	CTime tm = CTime::GetCurrentTime();
	pReply->m_lTime = tm.GetSecond() + tm.GetMinute() * 100 + (long)tm.GetHour() * 10000
		+ (long)tm.GetDay() * 1000000;	
	pReply->m_lSequence = ++pUserInfo->m_lSequence;	

	memset(pReply->m_szMac, 0, 8);
	unsigned char szMac[8];
	MakeMac((unsigned char *)pReply, nLen, szMac);
	memcpy(pReply->m_szMac, szMac, 8);

	memcpy(pszDest, pszSrc, nLen);
	//
	int nOffset = (char *)pReply->m_szMac - (char *)pReply;
	nLen -= nOffset;
	char *psz = pszDest + nOffset;
	
	//SPacket3Des(psz, psz, nLen, (const char *)pUserInfo->m_szKey1, 0);
	//SPacket3Des(psz, psz, nLen, (const char *)pUserInfo->m_szKey2, 0);
	
	SPacket3Des(psz, psz, nLen, (const char *)pUserInfo->m_szKey2, (const char *)pUserInfo->m_szKey1, 0);
	
	//CSingleLock lock(&m_DesMutex);
	//lock.Lock();
	//PacketDes(psz, psz, nLen, (const char *)pUserInfo->m_szKey1, 0);
	//PacketDes(psz, psz, nLen, (const char *)pUserInfo->m_szKey2, 0);
	//lock.Unlock();
	
	nLen += nOffset;
}

void CXiaDanManager::EncodePacket2(CXiaDanUser *pUserInfo, char *pszSrc, char * pszDest, long & nLen)
{
	CXiaDanReply2 *pReply = (CXiaDanReply2 *)pszSrc;
	CTime tm = CTime::GetCurrentTime();
	pReply->m_lTime = tm.GetSecond() + tm.GetMinute() * 100 + (long)tm.GetHour() * 10000
		+ (long)tm.GetDay() * 1000000;	
	pReply->m_lSequence = ++pUserInfo->m_lSequence;	

	if ((pReply->m_nType & XT_SYS_LOGIN) || pUserInfo->m_nVer == 3)
	{
		memcpy(pszDest, pszSrc, nLen);
	}
	else
	{
		memcpy(pszDest, pszSrc, nLen);
		pReply = (CXiaDanReply2 *)pszDest;
		memset(pReply->m_szMac, 0, 128);
		unsigned char szMac[128];
		unsigned int nTmp;
		if (nLen % 8 != 0)
		{
			nLen = nLen / 8 * 8 + 8;
		}
		
		SignPacket((unsigned char *)pszDest, nLen, szMac, &nTmp, GetMyPrivKey());
		
		//CSingleLock lock(&m_RsaMutex);
		//lock.Lock();
		//Rx_SignPacket((unsigned char *)pszDest, nLen, szMac, &nTmp, GetMyPrivKey());
		//lock.Unlock();
		
		memcpy(pReply->m_szMac, szMac, 128);
		int nOffset = (char *)pReply->m_szMac - (char *)pReply;
		nLen -= nOffset;
		char *psz = pszDest + nOffset;
		
		SPacket3Des(psz, psz, nLen, (const char *)pUserInfo->m_szKey2, (const char *)pUserInfo->m_szKey1, 0);
		
		//CSingleLock lock2(&m_DesMutex);
		//lock2.Lock();
		//Packet3Des(psz, psz, nLen, (const char *)pUserInfo->m_szKey2, (const char *)pUserInfo->m_szKey1, 0);
		//lock2.Unlock();
		
		nLen += nOffset;
	}
}

void CXiaDanManager::CreateKey2(unsigned char *pszKey)
{
	srand((unsigned)time(NULL));
	for (int i = 0; i < 8; i++)
	{
		pszKey[i] = rand() % 256;
	}
}

void CXiaDanManager::OnTimer()
{

	CTime tmNow = CTime::GetCurrentTime();
	CTimeSpan tmSpan = tmNow - m_tmLast;
	if (tmSpan.GetTotalSeconds() > 3)
	{
		POSITION pos = m_map.GetStartPosition();
		if (pos == NULL)
		{
			if( tmSpan.GetTotalSeconds() > 300)
			{
				OnUserLogout(NULL);
				m_tmLast = tmNow;
			}
			return;
		}
		else
		{
			m_tmLast = tmNow;
		}
		while (pos != NULL)
		{
			void *pKey;
			void *pValue;
			m_map.GetNextAssoc(pos, pKey, pValue);
			CXiaDanUser *pUser = (CXiaDanUser *)pValue;
			if (pUser->m_nError >= 5)
			{
				pUser->m_bDead = TRUE;
			}
			else
			{
				tmSpan = tmNow - pUser->m_tmLast;
				if (tmSpan.GetTotalSeconds() >= 30)
				{
					if (pUser->m_nStatus <= m_nMaxLinkTime * 2)
					{
						if(m_nMaxLinkTime > 0)
						{
							pUser->m_nStatus++;
						}
						else
						{
							pUser->m_nStatus = 1;
						}
						pUser->m_tmLast = CTime::GetCurrentTime();
						if (pUser->m_nVer > 1)
						{
							if (pUser->m_bVerified)
							{
								char *pszBuffer = new char[sizeof(CXiaDanReply2) + 8];
								long cbBuffer = sizeof(CXiaDanReply2);
								CXiaDanReply2 pack;
								pack.m_nType = XT_SYS_ECHO;
								pack.m_nId = pUser->m_lId;
								EncodePacket2(pUser, (char *)&pack, pszBuffer, cbBuffer);
								SendData(pszBuffer, cbBuffer, pUser->m_pPrivateData);
								delete [] pszBuffer;
							}
						}
						else if (pUser->m_nVer == 1)
						{
							if (pUser->m_bVerified)
							{
								char *pszBuffer = new char[sizeof(CXiaDanReply) + 8];
								long cbBuffer = sizeof(CXiaDanReply);
								CXiaDanReply pack;
								pack.m_nType = XT_SYS_ECHO;
								pack.m_nId = pUser->m_lId;
								EncodePacket(pUser, (char *)&pack, pszBuffer, cbBuffer);
								SendData(pszBuffer, cbBuffer, pUser->m_pPrivateData);
								delete [] pszBuffer;
							}
						}
						else
						{		
							if (pUser->m_bVerified)
							{
								char *pszBuffer = new char[sizeof(COldXiaDanReply)];
								long cbBuffer = sizeof(COldXiaDanReply);
								COldXiaDanReply *pPack = (COldXiaDanReply *)pszBuffer;
								pPack->m_nType = XT_SYS_ECHO;
								pPack->m_nId = pUser->m_lId;
								pPack->m_nFlag = XDCOMM_FLAG0;
								SendData(pszBuffer, cbBuffer, pUser->m_pPrivateData);
								delete [] pszBuffer;
							}
						}
					}
					else
					{
						pUser->m_bDead = TRUE;
					}
				}
			}
			if (pUser->m_bDead && pUser->m_nPendingRequest <= 0)
			{
				OnUserLogout(pUser);
				m_map.RemoveKey(pKey);
				delete pUser;
			}
		}
	}
}

BOOL CXiaDanManager::DoMore(void *pAsk, long nLen, void *pPrivateData)
{
	return FALSE;
}

long CXiaDanManager::GetPacketId(void *pData, int nLen)
{
	if (nLen < sizeof(unsigned short))
	{
		return 0;
	}
	CXiaDanRequest *pPacket = (CXiaDanRequest *)pData;
	switch (pPacket->m_nFlag)
	{
		case XDCOMM_FLAG2:
		case XDCOMM_FLAG1:
			if (nLen < sizeof(unsigned short) + sizeof(long))
			{
				return 0;
			}
			return pPacket->m_nId;
		case XDCOMM_FLAG0:
		{
			COldXiaDanRequest *pPacket2 = (COldXiaDanRequest *)pData;
			if (nLen < 2 * sizeof(unsigned short) + sizeof(long))
			{
				return 0;
			}
			return pPacket2->m_nId;
		}
	}
	return 0;
}

BOOL CXiaDanManager::SetPacketId(void *pData, int nLen)
{
	long nId = m_dwInstanceID;
	if (nLen < sizeof(unsigned short))
	{
		return FALSE;
	}
	CXiaDanRequest *pPacket = (CXiaDanRequest *)pData;
	switch (pPacket->m_nFlag)
	{
		case XDCOMM_FLAG2:
		case XDCOMM_FLAG1:
			if (nLen < sizeof(unsigned short) + sizeof(long))
			{
				return FALSE;
			}
			pPacket->m_nId = nId;
			return TRUE;
		case XDCOMM_FLAG0:
		{
			COldXiaDanRequest *pPacket2 = (COldXiaDanRequest *)pData;
			if (nLen < 2 * sizeof(unsigned short) + sizeof(long))
			{
				return FALSE;
			}
			pPacket2->m_nId = nId;
			return TRUE;
		}
	}
	return FALSE;
}

void CXiaDanManager::SetHashSize(int nSize)
{
	m_map.InitHashTable(nSize, TRUE);
}

BOOL CXiaDanManager::GenerateKeyPair(const char *pszPassword, char *pszPubKey, char *pszPrivKey)
{
/*
	CSingleLock lockRsa(&m_RsaMutex);
	lockRsa.Lock();
	if(!Rx_GenerateRSAKey(pszPubKey, pszPrivKey + 16, 512))
	{
		lockRsa.Unlock();
		return FALSE;
	}
	unsigned char szDigest[16];
	Rx_DigestPacket((unsigned char *)(pszPrivKey + 16), 1440 - 16, szDigest);
	lockRsa.Unlock();
	memcpy(pszPrivKey, szDigest, 16);
	
	char szKey1[8];
	char szKey2[8];
	memcpy(szKey1, pszPassword, 8);
	memcpy(szKey2, &pszPassword[8], 8);
	long lNoUse = 1440;
	CSingleLock lockDes(&m_DesMutex);
	lockDes.Lock();
	Packet3Des(pszPrivKey, pszPrivKey, lNoUse, (const char *)szKey1, (const char *)szKey2, 0);
	lockDes.Unlock();
	return TRUE;
*/
	return FALSE;
}

