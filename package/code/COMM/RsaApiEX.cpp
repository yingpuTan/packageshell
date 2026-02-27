#include "stdafx.h"

#include "hcrypt.h"
#include <afxmt.h>
#include "rsaapi.h"
#include "rsaapiex.h"

#define MIN_RSA_MODULUS_BITS 508
#define MAX_RSA_MODULUS_BITS 2048
#define MAX_RSA_MODULUS_LEN ((MAX_RSA_MODULUS_BITS + 7) / 8)
#define MAX_RSA_PRIME_BITS ((MAX_RSA_MODULUS_BITS + 1) / 2)
#define MAX_RSA_PRIME_LEN ((MAX_RSA_PRIME_BITS + 7) / 8)

int g_CodecVerison = VERSION_0; // 加密版本，支持国密SM算法

int GetCodecVersion()
{
	return g_CodecVerison;
}

void SetCodeVersion(int nVersion)
{
	g_CodecVerison = nVersion;
}

void Rx_GetRSAKeySizeEx(unsigned int *pnPubKeySize, unsigned int *pnPrivKeySize)
{
	Rx_GetRSAKeySize(pnPubKeySize,pnPrivKeySize);
}

BOOL Rx_GenerateRSAKeyEx(void *pvPubKey, void *pvPrivKey, int nKeySize)
{
	return	Rx_GenerateRSAKey(pvPubKey, pvPrivKey, nKeySize);
}

//modify 国密算法数据长度16位升级到32位
BOOL Rx_DigestPacketEx(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszDigest)
{
	BOOL bValue = FALSE;
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		bValue = TL_SM3_DigestPacket(pszPacket, nPacketLen, pszDigest);
		return bValue;
	}
	else
	{
		return Rx_DigestPacket(pszPacket, (UINT)nPacketLen, pszDigest); //MD5算法 xiejunyong 
	}
}

//modify 国密算法数据长度16位升级到32位
BOOL Rx_SignPacketEx(unsigned char *pszPacket,  unsigned long nPacketLen, 
				   unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey)
{	
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_SignPacket(pszPacket, nPacketLen,pszSignature,pnSignLen,pvRSAKey);
	}
	return Rx_SignPacket(pszPacket, nPacketLen,pszSignature,pnSignLen,pvRSAKey);
}

BOOL Rx_VerifyPacketSignatureEx(unsigned char *pszPacket,  unsigned long nPacketLen,
							  unsigned char *pszSignature, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_VerifyPacketSignature(pszPacket,nPacketLen,pszSignature,pvRSAKey);
	}
	return Rx_VerifyPacketSignature(pszPacket,nPacketLen,pszSignature,pvRSAKey);
}

BOOL Rx_EncryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_EncryptPacket(pszInput,nInput,pszOutput,pnOutput,pvRSAKey);
	}
	return Rx_EncryptPacket(pszInput,nInput,pszOutput,pnOutput,pvRSAKey); //rsa加密
}

BOOL Rx_DecryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_DecryptPacket(pszInput, nInput,pszOutput, pnOutput, pvRSAKey);
	}
	return Rx_DecryptPacket(pszInput, nInput,pszOutput, pnOutput, pvRSAKey);//rsa解密
}

#ifdef _RSAKEY
void PacketDesEx(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey, int nMode)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		TL_Sm4CBC(pszSrc,pszDest, nLen, pszKey, nMode);
	}
	else {
		PacketDes(pszSrc,pszDest, nLen, pszKey, nMode);
	}
}

void Packet3DesEx(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey1, 
				const char *pszKey2, int nMode)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
	//	TL_Sm4CBC(pszSrc,pszDest, nLen, pszKey, nMode);
		Sm4_CBC(pszSrc, pszDest,nLen,pszKey1,pszKey2, nMode);
	}
	else 
	{
		Packet3Des(pszSrc, pszDest,nLen,pszKey1,pszKey2, nMode);
	}
}

void MakeMacEx(unsigned char *pszBuffer, long nLen, unsigned char *pszMac)
{
	MakeMac(pszBuffer, nLen, pszMac);
}

void CreateKey1Ex(unsigned char *pszKey, unsigned char *pszAccount)
{
	CreateKey1(pszKey,pszAccount);
}

//产生RSA密钥对
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
BOOL GenerateRsaKeyPairEx(char *pszPubKey, char *pszPrivKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_GenerateSm2KeyPair(pszPubKey,pszPrivKey);
	}
	return GenerateRsaKeyPair(pszPubKey,pszPrivKey);
}
//产生RSA密钥对并加密
//输入 
//pszPassword: 加密私钥用的DES密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串。
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出
//成功与否
BOOL GenerateRsaKeyPairAndDESEx(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_GenerateSm2KeyPairAndSm4(pszPassword,bRaw,pszPubKey,pszPrivKey);
	}
	return GenerateRsaKeyPairAndDES(pszPassword,bRaw,pszPubKey,pszPrivKey);
}
//验证RSA密钥对
//
//输入 
//pszPassword: 加密私钥用的DES密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串。
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出：输入密码是否正确
//
BOOL VerifyRsaPrivKeyEx(const char *pszPassword, BOOL bRaw, char *pszPrivKey)
{
	return VerifyRsaPrivKey(pszPassword, bRaw, pszPrivKey);
}

//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//
BOOL VerifyPacketSignatureEx(unsigned char *pszPacket, unsigned long nPacketLen, 
						   unsigned char *pszSignature, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature,pvRSAKey);
	}
	return VerifyPacketSignature(pszPacket, nPacketLen, pszSignature,pvRSAKey);
}

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvRSAKey：签名用的私钥。
//
//输出：是否正确
//
BOOL SignPacketEx(unsigned char *pszPacket, unsigned long nPacketLen, 
				  unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return	TL_SM2_SignPacket(pszPacket, nPacketLen,pszSignature,pnSignLen,pvRSAKey);
	}
	return SignPacket(pszPacket, nPacketLen,pszSignature,pnSignLen,pvRSAKey);
}
//解密RSA数据包
//输入 
//pszInput: 需要解密的数据。
//nInput：需要解密的数据长度
//pszOutput：输出数据缓冲区。最小长度128
//pnOutput：输出数据长度
//pvRSAKey：解密用的私钥。
//
//输出：是否正确
//
BOOL DecryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM2_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
	}
	return DecryptPacket(pszInput, nInput, pszOutput, pnOutput, pvRSAKey);
}

//加密RSA数据包
//pvRSAKey：加密用的公钥。
BOOL EncryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return	TL_SM2_DecryptPacket(pszInput, nInput,pszOutput, pnOutput, pvRSAKey);
	}
	return EncryptPacket(pszInput, nInput,pszOutput, pnOutput, pvRSAKey);
}
//DES加密或解密数据包
//输入 
//pszSrc: 源数据。
//pszDest：目的数据
//nLen：	数据长度
//pszKey1：DES密钥，8字节
//pszKey2：DES密钥，8字节
//nMode：
//1 解密  0 加密
//输出：无
//
void SPacket3DesEx(const char* pszSrc, char* pszDest, long* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		Sm4_CBC(pszSrc, pszDest, nLen, pszKey1, pszKey2, nMode);
	//	TL_Sm4CBC(pszSrc, pszDest,nLen,pszKey1,pszKey2, nMode);
	}
	else
	{
		SPacket3Des(pszSrc, pszDest,nLen,pszKey1,pszKey2, nMode);
	}
}

void SDes_CBCEx(const char* pszSrc, char* pszDest, long* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		char szKey[16] = {0};
		memcpy(szKey, pszKey1, 16);
		Sm4_CBC(pszSrc, pszDest, nLen, szKey, pszKey2, 0, 16);
	//	TL_Sm4CBC(pszSrc, pszDest,nLen,pszKey1,pszKey2, nMode);
	}
	else
	{
		SDes_CBC( pszSrc,pszDest,  nLen, pszKey1, pszKey2, nMode);
	}
}

//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要
BOOL DigestPacketEx(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest)
{
	if ( g_CodecVerison == VERSION_1) //支持国密算法
	{
		return TL_SM3_DigestPacket(pszPacket, nPacketLen, pszDigest);
	}
	else
		return DigestPacket(pszPacket, nPacketLen, pszDigest);
}

#endif //_RSAKEY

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


BOOL HashDigestPacket(int hashalg, const void *data, int datal, unsigned char *md, int *mdl)
{
	return hashAlgData(hashalg, data, datal,md,mdl) == 0;
}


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
BOOL Rx_SM2_SignPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature,
					   unsigned int *pnSignLen, void *pvSM2Key);



//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//

BOOL Rx_SM2_VerifyPacketSignature(unsigned char *pszPacket,  unsigned long nPacketLen, 
								  unsigned char *pszSignature, void *pvSM2Key);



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

BOOL Rx_SM3_DigestPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszDigest)
{
	int nDigest = 0;
	return hashAlgData(HALG_SM3, pszPacket, nPacketLen, pszDigest,&nDigest) == 0;
}


void Sm4_CBC(const char* pszSrc, char* pszDest, long* nLen, 
			 const char *pszKey1, const char *pszKey2, int nMode, long nKeyLen)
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

		//if (rtn = convCtrl(ctx, CONV_SET_KEY_LEN, nKeyLen, NULL, NULL, NULL))
		//	break;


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



BOOL Rx_SM2_SignPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvSM2Key)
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
BOOL Rx_SM2_VerifyPacketSignature(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, void *pvSM2Key)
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
	long lNoUse = 1440;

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
BOOL TL_SM3_DigestPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszDigest)
{
	return Rx_SM3_DigestPacket(pszPacket, nPacketLen, pszDigest);
}

void TL_Sm4CBC(const char* pszSrc, char* pszDest, long* nLen, const char *pszKey, int nMode, long nKeyLen)
{
	int nK2s = nKeyLen / 2;
	const char* pszKey2 = NULL;
	if(nKeyLen > 16)
	   pszKey2 = &pszKey[16];
	Sm4_CBC(pszSrc, pszDest, nLen, pszKey, pszKey2, nMode, nKeyLen);
}

BOOL TL_GenerateSm2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits)
{
	return GenerateSM2KeyPair(pszPubKey, pszPrivKey, nBits);
}

BOOL TL_GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey,
								 char *pszPrivKey, int nBits /* = 512 */)
{
	return GenerateSm2KeyPairAndSm4(pszPassword, bRaw, pszPubKey, pszPrivKey, nBits);
}

BOOL TL_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, 
						  unsigned int *pnOutput, void *pvSM2PubKey)
{
	return Rx_SM2_EncryptPacket(pszInput, nInput, pszOutput, pnOutput, pvSM2PubKey);
}

BOOL TL_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput,
						  unsigned int *pnOutput, void *pvSM2PrivKey)
{
	return Rx_SM2_DecryptPacket(pszInput, nInput, pszOutput, pnOutput, pvSM2PrivKey);
}

BOOL TL_SM2_SignPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, 
					   unsigned int *pnSignLen, void *pvSM2Key)
{
	return Rx_SM2_SignPacket(pszPacket, nPacketLen, pszSignature, pnSignLen, pvSM2Key);
}

BOOL TL_SM2_VerifyPacketSignature(unsigned char *pszPacket,  unsigned long nPacketLen, 
								  unsigned char *pszSignature, void *pvSM2Key)
{
	return Rx_SM2_VerifyPacketSignature(pszPacket, nPacketLen, pszSignature, pvSM2Key);
}


///////////////////////////////////////////////////////////////////////////////////////////////////