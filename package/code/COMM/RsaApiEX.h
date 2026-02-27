/************************************************************************/
/*	
*** author: xiejunyong
*** create: 2015-04-08
*** note: 将原来的rsaapi.h中的函数经过一层封装，增加国密处理函数
          增加sm2 + sm3 + sm4 encrypt 国密相关处理函数
*/
/************************************************************************/
#ifndef INC_RSA_APIEX_H
#define INC_RSA_APIEX_H


void Rx_GetRSAKeySizeEx(unsigned int *pnPubKeySize, unsigned int *pnPrivKeySize);
BOOL Rx_GenerateRSAKeyEx(void *pvPubKey, void *pvPrivKey, int nKeySize);
BOOL Rx_DigestPacketEx(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);
BOOL Rx_SignPacketEx(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);
BOOL Rx_VerifyPacketSignatureEx(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, void *pvRSAKey);
BOOL Rx_EncryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);
BOOL Rx_DecryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);

#ifdef _RSAKEY
void PacketDesEx(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey, int nMode);
void Packet3DesEx(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey1, const char *pszKey2, int nMode);
void MakeMacEx(unsigned char *pszBuffer, long nLen, unsigned char *pszMac);
void CreateKey1Ex(unsigned char *pszKey, unsigned char *pszAccount);

//产生RSA密钥对
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
BOOL GenerateRsaKeyPairEx(char *pszPubKey, char *pszPrivKey);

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
BOOL GenerateRsaKeyPairAndDESEx(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey);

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
BOOL VerifyRsaPrivKeyEx(const char *pszPassword, BOOL bRaw, char *pszPrivKey);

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
						 unsigned char *pszSignature, void *pvRSAKey);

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
				  unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);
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
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);

//加密RSA数据包
//pvRSAKey：加密用的公钥。
BOOL EncryptPacketEx(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);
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
				 const char *pszKey1, const char *pszKey2, int nMode);

void SDes_CBCEx(const char* pszSrc, char* pszDest, long* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode);
//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要
BOOL DigestPacketEx(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);

#endif //_RSAKEY

/************************************************************************/
/*	
*** author: xiejunyong
*** create: 2015-04-09
*** note: sm2 + sm3 + sm4 encrypt 国密相关处理函数
*/
/************************************************************************/

//!取数据摘要，使用sm3算法
/*!
*\param pszPacket  需要取摘要的数据指针
*\param nPacketLen 需要取摘要的数据长度
*\param pszDigest  计算出来的摘要数据，最小保证长度大于等于16字节
*\return  成功返回TRUE，失败返回FALSE
*\remarks 需要保证pszDigest的内存长度
*/
BOOL TL_SM3_DigestPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszDigest);

//!CBC算法的SM4加密
/*!
*\param pszSrc  需要处理的数据指针
*\param pszDest 数据输出指针
*\param nLen    数据长度，输出时为输出长度
*\param pszKey  加解密密钥，16个字节有效
*\param nMode   操作方式 0 加密 1解密
*\return  无
*\remarks 需要处理的数据长度应该是8的整数倍
*/
void TL_Sm4CBC(const char* pszSrc, char* pszDest, long* nLen, 
			   const char *pszKey, int nMode, long nKeyLen = 16);


//!生成SM2公私钥对
/*!
*\param pszPubKey  公钥存放指针,长度至少1440字节
*\param pszPrivKey 私钥存放指针,长度至少514字节
*\param nBits      私钥数据长度，现在用1024,最大支持2048
*\return 成功返回TRUE,失败返回FALSE
*/
BOOL TL_GenerateSm2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits = 512);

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
BOOL TL_GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey, 
								 char *pszPrivKey, int nBits = 512);

//!使用SM2私钥加密数据
/*
*\param pszInput  需要加密的数据。
*\param nInput    需要加密的数据长度
*\param pszOutput 加密过的数据，至少128字节
*\param pnOutput  返回加密的数据长度
*\param pszRSAKey 加密用的RSA公钥
*\return 成功返回TRUE,失败返回FALSE
*/
BOOL TL_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, 
						  unsigned int *pnOutput, void *pvSM2PubKey);

//!使用SM2密钥解密数据
/*
*\param pszInput  需要解密的数据。
*\param nInput    需要解密的数据长度
*\param pszOutput 解密过的数据，至少128字节
*\param pnOutput  返回解密的数据长度
*\param pszRSAKey 解密用的RSA私钥
*\return 成功返回TRUE,失败返回FALSE
*/
BOOL TL_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, 
						  unsigned int *pnOutput, void *pvSM2PrivKey);

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvSM2Key：签名用的私钥。
//
//输出：是否正确
//
BOOL TL_SM2_SignPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszSignature, 
					   unsigned int *pnSignLen, void *pvSM2Key);

//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvSM2Key：解密签名用的公钥。
//
//输出：是否正确
//

BOOL TL_SM2_VerifyPacketSignature(unsigned char *pszPacket,  unsigned long nPacketLen, 
								  unsigned char *pszSignature, void *pvSM2Key);

/********************sm3摘要*****************************/

//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要 最小24个字节

BOOL Rx_SM3_DigestPacket(unsigned char *pszPacket,  unsigned long nPacketLen, unsigned char *pszDigest);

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

void Sm4_CBC(const char* pszSrc, char* pszDest, long* nLen, 
			 const char *pszKey1, const char *pszKey2, int nMode, long nKeyLen = 16);


#define VERSION_0 0//旧版本算法
#define VERSION_1 1//支持国密算法
int GetCodecVersion();
void SetCodeVersion(int nVersion);

#endif // INC_RSA_APIEX_H
