#include "stdafx.h"

#include <afxmt.h>
#include "rsakey.h"

#include "rsaapi.h"
#include "packdes.h"

//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:35]
#include "rsaapiex.h"

extern BOOL m_bCryptedByGM ;          // 是否国密算法加密
//__Add_by_lirenbo_SEC_VER_<[53402]>END

//static CMutex m_DesMutex;
//static CMutex m_RsaMutex;

BOOL GenerateRsaKeyPair(char *pszPubKey, char *pszPrivKey)
{
	try
	{		
		/*if(!Rx_GenerateRSAKey(pszPubKey, pszPrivKey, 512))
		{
			return FALSE;
		}*/
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:36]
		if (m_bCryptedByGM)
		{
			if(!Rx_GenerateRSAKeyEx(pszPubKey, pszPrivKey, 512))
			{
				return FALSE;
			}
		} 
		else
		{
			if(!Rx_GenerateRSAKey(pszPubKey, pszPrivKey, 512))
			{
				return FALSE;
			}
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		return TRUE;
	}
	catch(...)
	{
		return FALSE;
	}
}

BOOL GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey)
{
try
{
	/*if(!Rx_GenerateRSAKey(pszPubKey, pszPrivKey + 16, 512))
	{
		return FALSE;
	}*/
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:37]
	if (m_bCryptedByGM)
	{
		if(!Rx_GenerateRSAKeyEx(pszPubKey, pszPrivKey + 16, 512))
		{
			return FALSE;
		}
	} 
	else
	{
		if(!Rx_GenerateRSAKey(pszPubKey, pszPrivKey + 16, 512))
		{
			return FALSE;
		}
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

	unsigned char szDigest[16];
	//Rx_DigestPacket((unsigned char *)(pszPrivKey + 16), 1440 - 16, szDigest);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:38]
	if (m_bCryptedByGM)
	{
		Rx_DigestPacketEx((unsigned char *)(pszPrivKey + 16), 1440 - 16, szDigest);
	} 
	else
	{
		Rx_DigestPacket((unsigned char *)(pszPrivKey + 16), 1440 - 16, szDigest);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

	memcpy(pszPrivKey, szDigest, 16);
	
	char szKey1[8];
	char szKey2[8];

	if(bRaw)
	{
		//Rx_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:38]
		if (m_bCryptedByGM)
		{
			Rx_DigestPacketEx((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		} 
		else
		{
			Rx_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		memcpy(szKey1, szDigest, 8);
		memcpy(szKey2, &szDigest[8], 8);
	}
	else
	{
		memcpy(szKey1, pszPassword, 8);
		memcpy(szKey2, &pszPassword[8], 8);
	}
	
	long lNoUse = 1440;
	//SPacket3Des(pszPrivKey, pszPrivKey, lNoUse, (const char *)szKey1, (const char *)szKey2, 0);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:39]
	if (m_bCryptedByGM)
	{
		SPacket3DesEx(pszPrivKey, pszPrivKey, lNoUse, (const char *)szKey1, (const char *)szKey2, 0);
	} 
	else
	{
		SPacket3Des(pszPrivKey, pszPrivKey, lNoUse, (const char *)szKey1, (const char *)szKey2, 0);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

	return TRUE;
}
catch(...)
{
	return FALSE;
}
}

BOOL VerifyRsaPrivKey(const char *pszPassword, BOOL bRaw, char *pszPrivKey)
{
try
{
	unsigned char szDigest[16];
	unsigned char szDesKey1[8];
	unsigned char szDesKey2[8];
	
	if(bRaw)
	{
		//Rx_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:39]
		if (m_bCryptedByGM)
		{
			Rx_DigestPacketEx((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		} 
		else
		{
			Rx_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		memcpy(szDesKey1, szDigest, 8);
		memcpy(szDesKey2, &szDigest[8], 8);
	}
	else
	{
		memcpy(szDesKey1, pszPassword, 8);
		memcpy(szDesKey2, &pszPassword[8], 8);
	}

	char psz[1440];
	memcpy(psz, pszPrivKey, 1440);
	long lNoUse = 1440;
	//SPacket3Des(psz, psz, lNoUse, (const char *)szDesKey1, (const char *)szDesKey2, 1);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:40]
	if (m_bCryptedByGM)
	{
		SPacket3DesEx(psz, psz, lNoUse, (const char *)szDesKey1, (const char *)szDesKey2, 1);
	} 
	else
	{
		SPacket3Des(psz, psz, lNoUse, (const char *)szDesKey1, (const char *)szDesKey2, 1);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	
	memcpy(szDigest, psz, 16);
	unsigned char szDigest2[16];
	
	//Rx_DigestPacket((unsigned char *)(psz + 16), 1440 - 16, szDigest2);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:40]
	if (m_bCryptedByGM)
	{
		Rx_DigestPacketEx((unsigned char *)(psz + 16), 1440 - 16, szDigest2);
	} 
	else
	{
		Rx_DigestPacket((unsigned char *)(psz + 16), 1440 - 16, szDigest2);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	
	return !memcmp(szDigest, szDigest2, 16);
}
catch(...)
{
	return FALSE;
}
}

BOOL VerifyPacketSignature(unsigned char *pszPacket, unsigned long nPacketLen, 
						 unsigned char *pszSignature, void *pvRSAKey)
{
	try
	{
		BOOL bValid = FALSE;
		if(pvRSAKey != NULL)
		{
			//bValid = Rx_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature, pvRSAKey);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:41]
			if (m_bCryptedByGM)
			{
				bValid = Rx_VerifyPacketSignatureEx(pszPacket, nPacketLen, pszSignature, pvRSAKey);
			} 
			else
			{
				bValid = Rx_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature, pvRSAKey);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}
		return bValid;
	}
	catch(...)
	{
		return FALSE;
	}
}

BOOL SignPacket(unsigned char *pszPacket, unsigned long nPacketLen, 
				  unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey)
{
	try
	{
		BOOL bValid = FALSE;
		if(pvRSAKey != NULL)
		{
			//bValid = Rx_SignPacket(pszPacket, nPacketLen, pszSignature, pnSignLen, pvRSAKey);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:41]
			if (m_bCryptedByGM)
			{
				bValid = Rx_SignPacketEx(pszPacket, nPacketLen, pszSignature, pnSignLen, pvRSAKey);
			} 
			else
			{
				bValid = Rx_SignPacket(pszPacket, nPacketLen, pszSignature, pnSignLen, pvRSAKey);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}
		return bValid;
	}
	catch(...)
	{
		return FALSE;
	}
}

BOOL DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	try
	{
		BOOL bValid = FALSE;
		if(pvRSAKey != NULL)
		{
			//bValid = Rx_DecryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:42]
			if (m_bCryptedByGM)
			{
				bValid = Rx_DecryptPacketEx(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			} 
			else
			{
				bValid = Rx_DecryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}
		return bValid;
	}
	catch(...)
	{
		return FALSE;
	}
}

BOOL EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	try
	{
		BOOL bValid = FALSE;
		if(pvRSAKey != NULL)
		{
			//bValid = Rx_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:42]
			if (m_bCryptedByGM)
			{
				bValid = Rx_EncryptPacketEx(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			} 
			else
			{
				bValid = Rx_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}
		return bValid;
	}
	catch(...)
	{
		return FALSE;
	}
}

void SPacket3Des(const char* pszSrc, char* pszDest, long & nLen, 
				        const char *pszKey1, const char *pszKey2, int nMode)
{
	try
	{
		//Packet3Des(pszSrc, pszDest, nLen, pszKey1, pszKey2, nMode);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:43]
		if (m_bCryptedByGM)
		{
			Packet3DesEx(pszSrc, pszDest, nLen, pszKey1, pszKey2, nMode);
		} 
		else
		{
			Packet3Des(pszSrc, pszDest, nLen, pszKey1, pszKey2, nMode);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
	}
	catch(...)
	{		
	}
}

BOOL DigestPacket(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest)
{
	try
	{
		BOOL bValid = FALSE;
		//bValid = Rx_DigestPacket(pszPacket, nPacketLen, pszDigest);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:43]
		if (m_bCryptedByGM)
		{
			bValid = Rx_DigestPacketEx(pszPacket, nPacketLen, pszDigest);
		} 
		else
		{
			bValid = Rx_DigestPacket(pszPacket, nPacketLen, pszDigest);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		return bValid;
	}
	catch(...)
	{
		return FALSE;
	}
}
