// Security.cpp: implementation of the CSecurity class.
//
//////////////////////////////////////////////////////////////////////

#include <baratol.h>
#include "security.h"

//设置私钥数据(自定义格式)
void PKCS_PrivateKey(void *pvRSAKey,char *pBuf,int *pLen);
//设置公钥数据(自定义格式)
void PKCS_PublicKey(void *pvRSAKey,char *pBuf,int *pLen);

void R_PKCS_PublicKey(void* pvRSAKey, char* pBuf, int* pLen, int nBits);
void R_PKCS_PrivateKey(void* pvRSAKey, char* pBuf, int* pLen, int nBits);

///内部函数///////////////////////////////////////////////////////////////////////////////////
/* RSA key lengths.
 */
#define MIN_RSA_MODULUS_BITS 508
#define MAX_RSA_MODULUS_BITS 2048
#define MAX_RSA_MODULUS_LEN ((MAX_RSA_MODULUS_BITS + 7) / 8)
#define MAX_RSA_PRIME_BITS ((MAX_RSA_MODULUS_BITS + 1) / 2)
#define MAX_RSA_PRIME_LEN ((MAX_RSA_PRIME_BITS + 7) / 8)

#pragma pack(1)
typedef struct {
//  unsigned int bits;                           /* length in bits of modulus */
  unsigned short bits;                           /* length in bits of modulus */
  unsigned char modulus[MAX_RSA_MODULUS_LEN];                    /* modulus */
  unsigned char exponent[MAX_RSA_MODULUS_LEN];           /* public exponent */
} RSA_PUBLIC_KEY;

typedef struct {
//  unsigned int bits;                           /* length in bits of modulus */
  unsigned short bits;                           /* length in bits of modulus */
  unsigned char modulus[MAX_RSA_MODULUS_LEN];                    /* modulus */
  unsigned char publicExponent[MAX_RSA_MODULUS_LEN];     /* public exponent */
  unsigned char exponent[MAX_RSA_MODULUS_LEN];          /* private exponent */
  unsigned char prime[2][MAX_RSA_PRIME_LEN];               /* prime factors */
  unsigned char primeExponent[2][MAX_RSA_PRIME_LEN];   /* exponents for CRT */
  unsigned char coefficient[MAX_RSA_PRIME_LEN];          /* CRT coefficient */
} RSA_PRIVATE_KEY;

#pragma pack()
/*********************摘要*****************************/

BOOL HashDigestPacket(int hashalg, const void *data, int datal, unsigned char *md, int *mdl);
BOOL DigestPacket_MD5(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);
//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要
BOOL DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);
BOOL Rx_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);
/******************* DES ***************************** */

//输入
//convalg：加密算法 见 hcrypt.h 定义
//pszSrc: 源数据
//pszDest：目的数据
//nLen：	数据长度
//pszKey1：DES密钥，8字节
//pszKey2：DES密钥，8字节
//nMode：
//1 解密  0 加密
//输出：无

void SDes_CBC(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode);

void PacketDes(const char *pszSrc, char  *pszDest, int32 * nLen, const char *pszKey, int nMode);
void SPacket3Des(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode);

/**************RSA**************************************/

//加密RSA数据包
//输入 
//pszInput: 需要加密的数据。
//nInput：  需要加密的数据长度
//pszOutput：输出数据缓冲区。最小长度128
//pnOutput： 输出数据长度
//pvRSAKey： 加密用的公钥。
//
//输出：是否正确
//
BOOL Rx_EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);

//解密RSA数据包
//输入 
//pszInput:		需要解密的数据。
//nInput：		需要解密的数据长度
//pszOutput：	输出数据缓冲区。最小长度128
//pnOutput：	输出数据长度
//pvRSAKey：	解密用的私钥。

BOOL Rx_DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);


/************************数字签名********************************/

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvRSAKey：签名用的私钥。
//
//输出：是否正确
//
BOOL Rx_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);



//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//

BOOL Rx_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvRSAKey);



//产生公私钥对
//nBits 私钥位数
BOOL GenerateRsaKeyPair(char* pszPubKey, char* pszPrivKey, int nBits = 1024);

//产生RSA密钥对并加密
//输入 
//pszPassword: 加密私钥用的DES密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出
//成功与否
BOOL GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL HashDigestPacket(int hashalg, const void *data, int datal, unsigned char *md, int *mdl)
{
	return hashAlgData(hashalg, data, datal,md,mdl) == 0;
}

BOOL DigestPacket_MD5(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	return hashAlgData(HALG_MD5, pszPacket, nPacketLen,pszDigest,NULL) == 0;
}

BOOL DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	return hashAlgData(HALG_MD5, pszPacket, nPacketLen,pszDigest,NULL) == 0;
}

BOOL Rx_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	return hashAlgData(HALG_MD5, pszPacket, nPacketLen,pszDigest,NULL) == 0;
}
 

void SDes_CBC(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode)
{
	
	nMode = !nMode;

	CONVContext *ctx = NULL;
	int rtn;

	do
	{
		if (rtn = convCreate(HALG_DES_CBC, &ctx))
			break;
		
		
		if (rtn = convCtrl(ctx, CONV_SET_PADDING, 0, NULL, NULL, NULL))
			break;

		if (rtn = convCtrl(ctx, CONV_SET_KEY_LEN, 16, NULL, NULL, NULL))
			break;
			

		if (rtn = convData(ctx, (unsigned char*)pszKey1, (unsigned char*)pszKey2, nMode, (unsigned char *)pszSrc,(int)*nLen, (unsigned char*)pszDest, (int*)nLen))
			break;
	}
	while (0);
	
	if (ctx)
		convDestroy(ctx);
}

//ECB
void PacketDes(const char *pszSrc, char  *pszDest, int32 * nLen, const char *pszKey, int nMode)
{
	nMode = !nMode;
	
	CONVContext *ctx = NULL;
	int rtn;
	

	do
	{
		if (rtn = convCreate(HALG_DES_ECB, &ctx))
			break;
		
		
		if (rtn = convCtrl(ctx, CONV_SET_PADDING, 0, NULL, NULL, NULL))
			break;
		
		if (rtn = convData(ctx, (unsigned char*)pszKey, NULL, nMode, (unsigned char *)pszSrc,(int)*nLen, (unsigned char*)pszDest, (int*)nLen))
			break;
	}
	while (0);
	
	if (ctx)
		convDestroy(ctx);
	
}

void SPacket3Des(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode)
{
	
	nMode = !nMode;

	CONVContext *ctx = NULL;
	int rtn;


	char * pszkey = new char [16];
	memcpy(pszkey, pszKey1, 8);
	memcpy(pszkey + 8, pszKey2, 8);

	do
	{
		if (rtn = convCreate(HALG_DES_EDE_ECB, &ctx))
			break;
		
		
		if (rtn = convCtrl(ctx, CONV_SET_PADDING, 0, NULL, NULL, NULL))
			break;

		if (rtn = convCtrl(ctx, CONV_SET_KEY_LEN, 16, NULL, NULL, NULL))
			break;		

		if (rtn = convData(ctx, (unsigned char*)pszkey, NULL, nMode, (unsigned char *)pszSrc,(int)*nLen, (unsigned char*)pszDest, (int*)nLen))
			break;
	}
	while (0);

	if (ctx)
		convDestroy(ctx);

	delete []pszkey;
}



void PKCS_PrivateKey(void *pvRSAKey,char *pBuf,int *pLen)
{
	short nModulus =  MAX_RSA_MODULUS_LEN ;
	short nPrime   =   MAX_RSA_PRIME_LEN ;
	
	
	RSA_PRIVATE_KEY *pRSAKey = (RSA_PRIVATE_KEY *)pvRSAKey;
	
	char *pTop = pBuf;
	
	
	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);
	
	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);
	
	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);
	
	
	*pBuf ++= HIBYTE(nPrime);
	*pBuf ++= LOBYTE(nPrime);
	
	*pBuf ++= HIBYTE(nPrime);
	*pBuf ++= LOBYTE(nPrime);
	
	*pBuf ++= HIBYTE(nPrime);
	*pBuf ++= LOBYTE(nPrime);
	
	*pBuf ++= HIBYTE(nPrime);
	*pBuf ++= LOBYTE(nPrime);
	
	*pBuf ++= HIBYTE(nPrime);
	*pBuf ++= LOBYTE(nPrime);

	
	memcpy(pBuf,pRSAKey->modulus,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pRSAKey->publicExponent,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pRSAKey->exponent,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pRSAKey->prime[0],nPrime);
	pBuf += nPrime;
	memcpy(pBuf,pRSAKey->prime[1],nPrime);
	pBuf += nPrime;
	memcpy(pBuf,pRSAKey->primeExponent[0],nPrime);
	pBuf += nPrime;
	memcpy(pBuf,pRSAKey->primeExponent[1],nPrime);
	pBuf += nPrime;
	memcpy(pBuf,pRSAKey->coefficient,nPrime);
	pBuf += nPrime;
	
	*pLen = pBuf - pTop;
}


void R_PKCS_PrivateKey(void* pvRSAKey, char* pBuf, int* pLen, int nBits)
{
	RSA_PRIVATE_KEY* pRSAKey = (RSA_PRIVATE_KEY *)pBuf;
	pRSAKey->bits = nBits;

	unsigned char* pTop = (unsigned char *)pvRSAKey;
	int nLen1 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen2 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen3 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen4 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen5 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen6 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen7 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen8 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;

	memcpy(pRSAKey->modulus+ (MAX_RSA_MODULUS_LEN - nLen1),  pTop,  nLen1);
	pTop += nLen1;

	memcpy(pRSAKey->publicExponent+ (MAX_RSA_MODULUS_LEN - nLen2),  pTop,  nLen2);
	pTop += nLen2;

	memcpy(pRSAKey->exponent+ (MAX_RSA_MODULUS_LEN - nLen3),  pTop,  nLen3);
	pTop += nLen3;

	memcpy(pRSAKey->prime[0]+ (MAX_RSA_PRIME_LEN - nLen4),  pTop,  nLen4);
	pTop += nLen4;

	memcpy(pRSAKey->prime[1]+ (MAX_RSA_PRIME_LEN - nLen5),  pTop,  nLen5);
	pTop += nLen5;

	memcpy(pRSAKey->primeExponent[0]+ (MAX_RSA_PRIME_LEN - nLen6),  pTop,  nLen6);
	pTop += nLen6;

	memcpy(pRSAKey->primeExponent[1]+ (MAX_RSA_PRIME_LEN - nLen7),  pTop,  nLen7);
	pTop += nLen7;
	
	memcpy(pRSAKey->coefficient+ (MAX_RSA_PRIME_LEN - nLen8),  pTop,  nLen8);
	pTop += nLen8;

	*pLen = sizeof(RSA_PRIVATE_KEY);
}

void PKCS_PublicKey(void *pvRSAKey,char *pBuf,int *pLen)
{
	short nModulus =  MAX_RSA_MODULUS_LEN ;	
	
	RSA_PUBLIC_KEY *pRSAKey = (RSA_PUBLIC_KEY *)pvRSAKey;
	
	char *pTop = pBuf;
	
	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);
	
	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);
	
	memcpy(pBuf,pRSAKey->modulus,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pRSAKey->exponent,nModulus);
	pBuf += nModulus;
	
	*pLen = pBuf - pTop;
}


/*
自定义的公钥格式为	2字节表示modulus长,
					2字节表示publicExponent长,
					其后为modulus数据和publicExponent数据,
					2字节表示长度格式,ab=(a << 8) | b
*/
void R_PKCS_PublicKey(void* pvRSAKey, char* pBuf, int* pLen, int nBits)
{
	short nModulus =  MAX_RSA_MODULUS_LEN ;	
	
	RSA_PUBLIC_KEY *pRSAKey = (RSA_PUBLIC_KEY *)pBuf;
	unsigned char* pTop = (unsigned char *)pvRSAKey;
	
	pRSAKey->bits = nBits;
	int nMLen = ((*pTop) << 8) | *(pTop + 1);
	pTop += 2;
	int nELen = ((*pTop) << 8) | *(pTop + 1);
	pTop += 2;

	memcpy(pRSAKey->modulus+ (nModulus - nMLen), pTop ,  nMLen);
	pTop += nMLen;
	memcpy(pRSAKey->exponent+ (nModulus - nELen), pTop , nELen);
	pTop += nELen;

	*pLen = sizeof(RSA_PUBLIC_KEY);
}
//加解
BOOL Rx_EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{

	PKCContext *ctx = NULL ;

	int rtn = 0;

	char buf[2048];
	int nLen = 0;
	PKCS_PublicKey(pvRSAKey, buf, &nLen);
	 

	do
	{
		if(rtn = pkcCreate(HALG_RSA, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PUBLICKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcEncrypt(ctx, pszInput, nInput, pszOutput, (int*)pnOutput, 0))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);


	return	rtn == 0 ? TRUE : FALSE;

}

BOOL Rx_DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	
	PKCContext *ctx = NULL ;

	int rtn = 0;	

	char buf[2048];
	int nLen = 0;
	PKCS_PrivateKey(pvRSAKey, buf, &nLen);

	do
	{
		if(rtn = pkcCreate(HALG_RSA, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PRIVATEKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcDecrypt(ctx, pszInput, nInput, pszOutput, (int*)pnOutput, 0))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);


	return	rtn == 0 ? TRUE : FALSE;
}


 
BOOL Rx_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey)
{
	unsigned char szDigest[16];
	HashDigestPacket(HALG_MD5, pszPacket, nPacketLen,szDigest,NULL);

	PKCContext *ctx = NULL ;
	int rtn = 0;
	
	char buf[2048];
	int nLen = 0;
	PKCS_PrivateKey(pvRSAKey, buf, &nLen);

	do
	{
		if(rtn = pkcCreate(HALG_RSA, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PRIVATEKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcEncrypt(ctx, szDigest, 16, pszSignature, (int*)pnSignLen, 0))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);

	return	rtn == 0 ? TRUE : FALSE;
}


//验证
BOOL Rx_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvRSAKey)
{ 
	unsigned char szDigest[16];
	unsigned char *pszDigest2 = NULL;
	
	HashDigestPacket(HALG_MD5, pszPacket, nPacketLen,szDigest,NULL);

	RSA_PUBLIC_KEY *pRSAKey = (RSA_PUBLIC_KEY *)pvRSAKey;

	unsigned int nSignLen = pRSAKey->bits / 8;
	pszDigest2 = (unsigned char *)malloc(nSignLen);
	int nOutput = nSignLen;

	PKCContext *ctx = NULL ;

	int rtn = 0;	

	char buf[2048];
	int nLen = 0;
	PKCS_PublicKey(pvRSAKey, buf, &nLen);


	BOOL bSuc = FALSE;

	do
	{
		if(rtn = pkcCreate(HALG_RSA, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PUBLICKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcDecrypt(ctx, pszSignature, nSignLen, pszDigest2, &nOutput, 0))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);

	bSuc = (memcmp(szDigest, pszDigest2, 16) == 0)&& (rtn == 0);

	free(pszDigest2);
	
	return  bSuc;
}



//产生公私钥对
BOOL GenerateRsaKeyPair(char* pszPubKey, char* pszPrivKey, int nBits)
{
	int a = sizeof(RSA_PRIVATE_KEY);
	PKCContext *ctx = NULL;	

	BOOL bSuc = FALSE;
	int  rtn = 0;
	int  nLen = 0;
	do
	{
		if(rtn = pkcCreate(HALG_RSA, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_GEN_KEYPAIR, nBits, NULL, NULL, NULL))
			break;		

		nLen = 1440 - 16;
		if(rtn = pkcCtrl(ctx, PKC_GET_PRIVATEKEY_DATA, 0, pszPrivKey, &nLen, NULL))
			break;

		nLen = 514;
		if(rtn = pkcCtrl(ctx, PKC_GET_PUBLICKEY_DATA, 0, pszPubKey, &nLen, NULL))
			break;
		bSuc = TRUE;

	}while(0);

	if (ctx)
		pkcDestroy(ctx);

	if(bSuc)
	{
		char szTemp[2048];
		memset(szTemp, 0, sizeof(szTemp));
		R_PKCS_PublicKey(pszPubKey, szTemp, &nLen, nBits);
		memcpy(pszPubKey, szTemp, nLen);
		
		memset(szTemp, 0, sizeof(szTemp));
		R_PKCS_PrivateKey(pszPrivKey, szTemp, &nLen, nBits);
		memcpy(pszPrivKey, szTemp, nLen);
	}
	return bSuc;
}

//产生RSA密钥对并加密
BOOL GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits)
{
	unsigned char szDigest[16];
	char szKey1[8];
	char szKey2[8];
	int32 lNoUse = 1440;

	if(!GenerateRsaKeyPair(pszPubKey, pszPrivKey + 16, nBits))
		return FALSE;

	Rx_DigestPacket((unsigned char *)(pszPrivKey + 16), 1440 - 16, szDigest);
	memcpy(pszPrivKey, szDigest, 16);

	if(bRaw)
	{
		Rx_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		memcpy(szKey1, szDigest, 8);
		memcpy(szKey2, &szDigest[8], 8);
	}
	else
	{
		memcpy(szKey1, pszPassword, 8);
		memcpy(szKey2, &pszPassword[8], 8);
	}
	
	SPacket3Des(pszPrivKey, pszPrivKey, &lNoUse, (const char *)szKey1, (const char *)szKey2, 0);
	return TRUE;
}

///////////////////////////////////////////////////////////////////////////////////////

int TL_CryptInit()
{
	return hcryptInit();
}

void TL_CryptEnd()
{
	hcryptEnd();
}
BOOL TL_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	return DigestPacket(pszPacket, nPacketLen, pszDigest);
}

///////////////////////计算磁盘文件的MD5值/////////////////////
struct _ReadFile
{
	_ReadFile(LPCTSTR lpszFileName)
	{
		m_bSuc = (TL_FILE_OK == m_file.Open(lpszFileName, PF_READ_ONLY | PF_DISK_FILE));
	}
	~_ReadFile()
	{
		m_file.Close();
	}
	int operator()(char* szBuf, int cbMaxBuf)
	{		
		if(!m_bSuc)
			return -1;

		return m_file.Read(szBuf, cbMaxBuf);
	}
	baratol::CTLFileObj m_file;	//文件句柄
	BOOL			    m_bSuc;	//是否打开成功
};

BOOL TL_DigestFile(LPCTSTR lpszFilename, unsigned char* pszDigest)
{
	_ReadFile rf(lpszFilename);
	return TL_DigestPacket<_ReadFile&>(rf, pszDigest);
}
////////////////////////////////////////////////////////////////////

BOOL TL_HashDigestPacket(int hashalg, const void *data, int datal, unsigned char *md, int *mdl)
{
	return HashDigestPacket(hashalg, data, datal, md, mdl);
}

void TL_SDesCBC(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey, int nMode)
{
	SDes_CBC(pszSrc, pszDest, nLen, pszKey, &pszKey[8], nMode);
}

void TL_SPacket3Des(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey, int nMode)
{
	SPacket3Des(pszSrc, pszDest, nLen, pszKey, &pszKey[8], nMode);
}

void TL_PacketDes(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey, int nMode)
{
	PacketDes(pszSrc, pszDest, nLen, pszKey, nMode);
}

BOOL TL_GenerateRsaKeyPair(char* pszPubKey, char* pszPrivKey, int nBits/*=1024*/)
{
	return GenerateRsaKeyPair(pszPubKey, pszPrivKey, nBits);
}

BOOL TL_GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits/* = 1024*/)
{
	return GenerateRsaKeyPairAndDES(pszPassword,bRaw, pszPubKey, pszPrivKey, nBits);
}

BOOL TL_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAPubKey)
{
	return Rx_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAPubKey);
}

BOOL TL_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAPrivKey)
{
	return Rx_DecryptPacket(pszInput,nInput, pszOutput, pnOutput, pvRSAPrivKey);
}

BOOL TL_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey)
{
	return Rx_SignPacket(pszPacket, nPacketLen, pszSignature, pnSignLen, pvRSAKey);
}

BOOL TL_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvRSAKey)
{
	return Rx_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature, pvRSAKey);
}


/************************************************************************/
/*	
*** author: yujianchu@myhexin.com
*** create: 2015-03-25
*** note: sm2 + sm3 + sm4 encrypt
*/
/************************************************************************/

//设置私钥数据(自定义格式)
void PKCS_SM2_PrivateKey(void *pvSM2Key,char *pBuf,int *pLen);
//设置公钥数据(自定义格式)
void PKCS_SM2_PublicKey(void *pvSM2Key,char *pBuf,int *pLen);

void R_PKCS_SM2_PublicKey(void* pvSM2Key, char* pBuf, int* pLen, int nBits);
void R_PKCS_SM2_PrivateKey(void* pvSM2Key, char* pBuf, int* pLen, int nBits);

///内部函数///////////////////////////////////////////////////////////////////////////////////
/* RSA key lengths.
*/
#define MIN_SM2_MODULUS_BITS 508
#define MAX_SM2_MODULUS_BITS 2048
#define MAX_SM2_MODULUS_LEN ((MAX_SM2_MODULUS_BITS + 7) / 8)

#pragma pack(1)
/*
*				- 公钥:
*				- 2字节表示公钥X点长度
*				- 2字节表示公钥Y点长度
*				- 其后为X, Y.
*				- 私钥:
*				- 2字节表示公钥X点长度
*				- 2字节表示公钥Y点长度
*				- 2字节表示私钥d长度
*				- 其后为X, Y, d
*/

typedef struct {
	unsigned short bits;                           /* length in bits of modulus */
	unsigned char x[MAX_SM2_MODULUS_LEN];            /* x */
	unsigned char y[MAX_SM2_MODULUS_LEN];           /*  y */
} SM2_PUBLIC_KEY;

typedef struct {
	unsigned short bits;                           /* length in bits of modulus */
	unsigned char x[MAX_SM2_MODULUS_LEN];            /* x */
	unsigned char y[MAX_SM2_MODULUS_LEN];			/* y */
	unsigned char d[MAX_SM2_MODULUS_LEN];          /* d */
	unsigned char o[638];						  /*私钥长度 1440, 传给客户端加密摘要32位 该接口定义为 1408位*/
} SM2_PRIVATE_KEY;

#pragma pack()

/********************sm3摘要*****************************/

//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要 最小24个字节

BOOL Rx_SM3_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);

/******************* SM4_CBC ***************************** */

//输入
//convalg：加密算法 见 hcrypt.h 定义
//pszSrc: 源数据
//pszDest：目的数据
//nLen：	数据长度
//pszKey1：SM4密钥，默认 8字节
//pszKey2：SM4密钥，默认 8字节
//nMode：
//1 解密  0 加密
//nKeylen: 密钥长度  默认 16字节
//输出：无

void Sm4_CBC(const char* pszSrc, char* pszDest, int32* nLen, 
			 const char *pszKey1, const char *pszKey2, int nMode, int32 nKeyLen = 16);

/**************SM2**************************************/

//加密SM2数据包
//输入 
//pszInput: 需要加密的数据。
//nInput：  需要加密的数据长度
//pszOutput：输出数据缓冲区。最小长度128
//pnOutput： 输出数据长度
//pvSM2Key： 加密用的公钥。
//
//输出：是否正确
//
BOOL Rx_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
						  unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2Key);

//解密SM2数据包
//输入 
//pszInput:		需要解密的数据。
//nInput：		需要解密的数据长度
//pszOutput：	输出数据缓冲区。最小长度128
//pnOutput：	输出数据长度
//pvSM2Key：	解密用的私钥。

BOOL Rx_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
						  unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2Key);


/************************数字签名********************************/

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvSM2Key：签名用的私钥。
//
//输出：是否正确
//
BOOL Rx_SM2_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvSM2Key);



//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//

BOOL Rx_SM2_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvSM2Key);



//产生公私钥对
//nBits 私钥位数
BOOL GenerateSm2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits = 512);

//产生SM2密钥对并加密
//输入 
//pszPassword: 加密私钥用的SM4_CBC密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出
//成功与否
BOOL GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL Rx_SM3_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	int nDigest = 0;
	return hashAlgData(HALG_SM3, pszPacket, nPacketLen, pszDigest,&nDigest) == 0;
}


void Sm4_CBC(const char* pszSrc, char* pszDest, int32* nLen, 
			 const char *pszKey1, const char *pszKey2, int nMode, int32 nKeyLen)
{

	nMode = !nMode;

	CONVContext *ctx = NULL;
	int rtn;

	do
	{
		if (rtn = convCreate(HALG_SM4_CBC, &ctx))
			break;


		if (rtn = convCtrl(ctx, CONV_SET_PADDING, 0, NULL, NULL, NULL))
			break;

		if (rtn = convCtrl(ctx, CONV_SET_KEY_LEN, nKeyLen, NULL, NULL, NULL))
			break;


		if (rtn = convData(ctx, (unsigned char*)pszKey1, (unsigned char*)pszKey2, nMode, (unsigned char *)pszSrc,(int)*nLen, (unsigned char*)pszDest, (int*)nLen))
			break;
	}
	while (0);

	if (ctx)
		convDestroy(ctx);
}


void PKCS_SM2_PrivateKey(void *pvSM2Key,char *pBuf,int *pLen)
{
	short nModulus =  MAX_RSA_MODULUS_LEN ;

	SM2_PRIVATE_KEY *pSM2Key = (SM2_PRIVATE_KEY *)pvSM2Key;

	char *pTop = pBuf;


	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);

	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);

	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);


	memcpy(pBuf,pSM2Key->x,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pSM2Key->y,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pSM2Key->d,nModulus);
	pBuf += nModulus;

	*pLen = pBuf - pTop;
}

/*
自定义的私钥格式为	2字节表示x长,
2字节表示y长,
2字节表示d长度,
其后为x数据,y数据,d数据
2字节表示长度格式,ab=(a << 8) | b
*/
void R_PKCS_SM2_PrivateKey(void* pvSM2Key, char* pBuf, int* pLen, int nBits)
{
	SM2_PRIVATE_KEY* pSM2Key = (SM2_PRIVATE_KEY *)pBuf;
	pSM2Key->bits = nBits;

	unsigned char* pTop = (unsigned char *)pvSM2Key;
	int nLen1 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen2 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;
	int nLen3 = ((*pTop) << 8) | *(pTop + 1);  pTop += 2;

	memcpy(pSM2Key->x+ (MAX_SM2_MODULUS_LEN - nLen1),  pTop,  nLen1);
	pTop += nLen1;

	memcpy(pSM2Key->y+ (MAX_SM2_MODULUS_LEN - nLen2),  pTop,  nLen2);
	pTop += nLen2;

	memcpy(pSM2Key->d+ (MAX_SM2_MODULUS_LEN - nLen3),  pTop,  nLen3);
	pTop += nLen3;


	*pLen = sizeof(SM2_PRIVATE_KEY);
}

void PKCS_SM2_PublicKey(void *pvSM2Key,char *pBuf,int *pLen)
{
	short nModulus =  MAX_RSA_MODULUS_LEN ;	

	SM2_PUBLIC_KEY *pSM2Key = (SM2_PUBLIC_KEY *)pvSM2Key;

	char *pTop = pBuf;

	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);

	*pBuf ++= HIBYTE(nModulus);
	*pBuf ++= LOBYTE(nModulus);

	memcpy(pBuf,pSM2Key->x,nModulus);
	pBuf += nModulus;
	memcpy(pBuf,pSM2Key->y,nModulus);
	pBuf += nModulus;

	*pLen = pBuf - pTop;
}


/*
自定义的公钥格式为	2字节表示x长,
2字节表示y长,
其后为x数据和y数据,
2字节表示长度格式,ab=(a << 8) | b
*/
void R_PKCS_SM2_PublicKey(void* pvSM2Key, char* pBuf, int* pLen, int nBits)
{
	short nModulus =  MAX_SM2_MODULUS_LEN ;	

	SM2_PUBLIC_KEY *pSM2Key = (SM2_PUBLIC_KEY *)pBuf;
	unsigned char* pTop = (unsigned char *)pvSM2Key;

	pSM2Key->bits = nBits;
	int nMLen = ((*pTop) << 8) | *(pTop + 1);
	pTop += 2;
	int nELen = ((*pTop) << 8) | *(pTop + 1);
	pTop += 2;

	memcpy(pSM2Key->x+ (nModulus - nMLen), pTop ,  nMLen);
	pTop += nMLen;
	memcpy(pSM2Key->y+ (nModulus - nELen), pTop , nELen);
	pTop += nELen;

	*pLen = sizeof(SM2_PUBLIC_KEY);
}
//加解
BOOL Rx_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
						  unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2Key)
{

	PKCContext *ctx = NULL ;

	int rtn = 0;

	char buf[2048];
	int nLen = 0;
	PKCS_SM2_PublicKey(pvSM2Key, buf, &nLen);


	do
	{
		if(rtn = pkcCreate(HALG_SM2, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_ECC_GROUP, NID_X9_62_prime256_gb, NULL, NULL, NULL))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PUBLICKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcEncrypt(ctx, pszInput, nInput, pszOutput, (int*)pnOutput, HALG_SM3))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);


	return	rtn == 0 ? TRUE : FALSE;

}

BOOL Rx_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
						  unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2Key)
{

	PKCContext *ctx = NULL ;

	int rtn = 0;	

	char buf[2048];
	int nLen = 0;
	PKCS_SM2_PrivateKey(pvSM2Key, buf, &nLen);

	do
	{
		if(rtn = pkcCreate(HALG_SM2, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_ECC_GROUP, NID_X9_62_prime256_gb, NULL, NULL, NULL))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PRIVATEKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcDecrypt(ctx, pszInput, nInput, pszOutput, (int*)pnOutput, HALG_SM3))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);


	return	rtn == 0 ? TRUE : FALSE;
}



BOOL Rx_SM2_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvSM2Key)
{
	unsigned char szDigest[32];
	HashDigestPacket(HALG_SM3, pszPacket, nPacketLen,szDigest,NULL);

	PKCContext *ctx = NULL ;
	int rtn = 0;

	char buf[2048];
	int nLen = 0;
	PKCS_SM2_PrivateKey(pvSM2Key, buf, &nLen);

	do
	{
		if(rtn = pkcCreate(HALG_SM2, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_ECC_GROUP, NID_X9_62_prime256_gb, NULL, NULL, NULL))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PRIVATEKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcSign(ctx, HALG_SM3, szDigest, 32, pszSignature, (int*)pnSignLen))
			break;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);

	return	rtn == 0 ? TRUE : FALSE;
}


//验证
BOOL Rx_SM2_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvSM2Key)
{ 
	unsigned char szDigest[32];

	HashDigestPacket(HALG_SM3, pszPacket, nPacketLen,szDigest,NULL);

	SM2_PUBLIC_KEY *pSM2Key = (SM2_PUBLIC_KEY *)pvSM2Key;

	unsigned int nSignLen = pSM2Key->bits / 8;

	PKCContext *ctx = NULL ;

	int rtn = 0;	

	char buf[2048];
	int nLen = 0;
	PKCS_SM2_PublicKey(pvSM2Key, buf, &nLen);


	BOOL bSuc = FALSE;

	do
	{
		if(rtn = pkcCreate(HALG_SM2, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_ECC_GROUP, NID_X9_62_prime256_gb, NULL, NULL, NULL))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_PUBLICKEY_DATA, nLen, buf, NULL, NULL))
			break;

		if(rtn = pkcVerify(ctx, HALG_SM3, szDigest, 32, pszSignature, nSignLen))
			break;

		bSuc = TRUE;

	}while(0);


	if (ctx)
		pkcDestroy(ctx);

	return  bSuc;
}



//产生公私钥对
BOOL GenerateSM2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits)
{
	PKCContext *ctx = NULL;	

	BOOL bSuc = FALSE;
	int  rtn = 0;
	int  nLen = 0;
	do
	{
		if(rtn = pkcCreate(HALG_SM2, &ctx))
			break;

		if(rtn = pkcCtrl(ctx, PKC_SET_ECC_GROUP, NID_X9_62_prime256_gb, NULL, NULL, NULL))
			break;

		if(rtn = pkcCtrl(ctx, PKC_GEN_KEYPAIR, nBits, NULL, NULL, NULL))
			break;		

		nLen = 1440 - 16;
		if(rtn = pkcCtrl(ctx, PKC_GET_PRIVATEKEY_DATA, 0, pszPrivKey, &nLen, NULL))
			break;

		nLen = 514;
		if(rtn = pkcCtrl(ctx, PKC_GET_PUBLICKEY_DATA, 0, pszPubKey, &nLen, NULL))
			break;

		bSuc = TRUE;

	}while(0);

	if (ctx)
		pkcDestroy(ctx);

	if(bSuc)
	{
		char szTemp[2048];
		memset(szTemp, 0, sizeof(szTemp));
		R_PKCS_SM2_PublicKey(pszPubKey, szTemp, &nLen, nBits);
		memcpy(pszPubKey, szTemp, nLen);

		memset(szTemp, 0, sizeof(szTemp));
		R_PKCS_SM2_PrivateKey(pszPrivKey, szTemp, &nLen, nBits);
		memcpy(pszPrivKey, szTemp, nLen);
	}
	return bSuc;
}

//产生RSA密钥对并加密
BOOL GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits)
{
	unsigned char szDigest[32];
	memset(szDigest, 0, sizeof(szDigest));

	char szKey1[16];
	char szKey2[16];
	int32 lNoUse = 1440;

	if(!GenerateSM2KeyPair(pszPubKey, pszPrivKey + 32, nBits))
		return FALSE;

	Rx_SM3_DigestPacket((unsigned char *)(pszPrivKey + 32), 1440 - 32, szDigest);
	memcpy(pszPrivKey, szDigest, 32);

	if(bRaw)
	{
		Rx_SM3_DigestPacket((unsigned char *)pszPassword, strlen(pszPassword), szDigest); 
		memcpy(szKey1, szDigest, 16);
		memcpy(szKey2, &szDigest[16], 16);
	}
	else
	{
		memcpy(szKey1, pszPassword, 16);
		memcpy(szKey2, &pszPassword[16], 16);
	}

	Sm4_CBC(pszPrivKey, pszPrivKey, &lNoUse, (const char *)szKey1, (const char *)szKey2, 0, 32);
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
BOOL TL_SM3_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest)
{
	return Rx_SM3_DigestPacket(pszPacket, nPacketLen, pszDigest);
}

void TL_Sm4CBC(const char* pszSrc, char* pszDest, int32* nLen, const char *pszKey, int nMode, int32 nKeyLen)
{
	int nK2s = nKeyLen / 2;
	Sm4_CBC(pszSrc, pszDest, nLen, pszKey, &pszKey[nK2s], nMode, nKeyLen);
}

BOOL TL_GenerateSm2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits)
{
	return GenerateSM2KeyPair(pszPubKey, pszPrivKey, nBits);
}

BOOL TL_GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits /* = 512 */)
{
	return GenerateSm2KeyPairAndSm4(pszPassword, bRaw, pszPubKey, pszPrivKey, nBits);
}

BOOL TL_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2PubKey)
{
	return Rx_SM2_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvSM2PubKey);
}

BOOL TL_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2PrivKey)
{
	return Rx_SM2_DecryptPacket(pszInput, nInput, pszOutput, pnOutput, pvSM2PrivKey);
}

BOOL TL_SM2_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvSM2Key)
{
	return Rx_SM2_SignPacket(pszPacket, nPacketLen, pszSignature, pnSignLen, pvSM2Key);
}

BOOL TL_SM2_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvSM2Key)
{
	return Rx_SM2_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature, pvSM2Key);
}


///////////////////////////////////////////////////////////////////////////////////////////////////


