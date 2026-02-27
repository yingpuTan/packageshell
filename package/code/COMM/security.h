/////////////////////////////////////////////////////////////////////////////////////////////
// 文件名:		security.h
// 创建者:		王建
// 创建时间:	    2008.05.24
// 内容描述:	    提供加密相关的处理函数
///////////////////////////////////////////////////////////////////////////////////////////// 

#ifndef INC_SECURITY_H
#define INC_SECURITY_H

#include "hcrypt.h"

#include <inc/cifox_def.h>
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//以下是baratol新接口函数///

//!加密库初始化函数
 /*!
  *\return 无
  *\remark 调用其他加密函数之前，必须调用该函数，否则其他函数会不正常
  */
_CIFOX_DLL_API int TL_CryptInit();

//!加密库退出函数
_CIFOX_DLL_API void TL_CryptEnd();

//!取数据摘要，使用md5算法
    /*!
	 *\param pszPacket  需要取摘要的数据指针
	 *\param nPacketLen 需要取摘要的数据长度
	 *\param pszDigest  计算出来的摘要数据，最小保证长度大于等于16字节
	 *\return  成功返回TRUE，失败返回FALSE
	 *\remarks 需要保证pszDigest的内存长度
	 */
_CIFOX_DLL_API BOOL TL_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);

//!取数据摘要，使用md5算法
/*!
*\param f	需要取摘要的数据的回调，格式是 int f(char* buf, int cbMaxBuf);返回值
			>0，表示当前需要处理的数据长度
			=0，表示数据处理完毕
			<0, 有错误，处理终止，函数返回FALSE
*\param pszDigest  计算出来的摘要数据，最小保证长度大于等于16字节
*\return  成功返回TRUE，失败返回FALSE
*\remarks 需要保证pszDigest的内存长度
*/
template<typename F>
BOOL TL_DigestPacket(F f, unsigned char* pszDigest)
{
	HASHContext *context;
	if (::hashCreate(HALG_MD5,&context) < 0)
		return FALSE;

	BOOL bSuc = TRUE;
	char buf[8096] = {0};
	int  nBufSize = sizeof(buf);

	int  nDigestLen = 16;
	::hashInit(context);
	do 
	{
		int nLen = f(buf, nBufSize);
		if(nLen > 0)
		{
			::hashUpdate(context,(const char*)buf,nLen);
		}
		else if(nLen < 0)
		{
			bSuc = FALSE;
			break;
		}
		else if(nLen == 0)
		{
			::hashFinal(context,pszDigest, &nDigestLen);		
			break;
		}
	} while(1);

	::hashDestroy(context);
	return bSuc;
}
//!取文件的摘要，使用md5算法
/*!
*\param lpszFilename	需要取摘要的磁盘文件名
*\param pszDigest  计算出来的摘要数据，最小保证长度大于等于16字节
*\return  成功返回TRUE，失败返回FALSE
*\remarks 需要保证pszDigest的内存长度
*/
_CIFOX_DLL_API BOOL TL_DigestFile(LPCTSTR lpszFilename, unsigned char* pszDigest);

//!取数据摘要，可以指定算法
    /*!
	 *\param hashalg 算法类型
	 * <ul>
	 *    <li>HALG_MD2 MD2算法
	 *    <li>HALG_MD4 MD4算法
	 *    <li>HALG_MD5 MD5算法
	 * </ul>
	 *\param data  需要取摘要的数据指针
	 *\param datal 需要取摘要的数据长度
	 *\param md    计算出来的hash数据
	 *\param mdl   hash数据的长度，可以传NULL
	 *\return  成功返回TRUE，失败返回FALSE
	 */
_CIFOX_DLL_API BOOL TL_HashDigestPacket(int hashalg, const void *data, int datal, unsigned char *md, int *mdl);


//!CBC算法的3DES加密
    /*!
	 *\param pszSrc  需要处理的数据指针
	 *\param pszDest 数据输出指针
	 *\param nLen    数据长度，输出时为输出长度
	 *\param pszKey  加解密密钥，16个字节有效
	 *\param nMode   操作方式 0 加密 1解密
	 *\return  无
	 *\remarks 需要处理的数据长度应该是8的整数倍
	 */
_CIFOX_DLL_API void TL_SDesCBC(const char* pszSrc, char* pszDest, int32* nLen, 
				 const char *pszKey, int nMode);

//!3DES加密加密算法
    /*!
	 *\param pszSrc  需要处理的数据指针
	 *\param pszDest 数据输出指针
	 *\param nLen    数据长度，输出时为输出长度
	 *\param pszKey  加解密密钥，16个字节有效
	 *\param nMode   操作方式 0 加密 1解密
	 *\return  无
	 *\remarks 需要处理的数据长度应该是8的整数倍
	 */
_CIFOX_DLL_API void TL_SPacket3Des(const char* pszSrc, char* pszDest, int32* nLen, const char *pszKey, int nMode);


//!DES加密加密算法
    /*!
	 *\param pszSrc  需要处理的数据指针
	 *\param pszDest 数据输出指针
	 *\param nLen    数据长度，输出时为输出长度
	 *\param pszKey  加解密钥,8个字节有效
	 *\param nMode   操作方式 0 加密 1解密
	 *\return  无
	 *\remarks 需要处理的数据长度应该是8的整数倍
	 */
_CIFOX_DLL_API void TL_PacketDes(const char* pszSrc, char* pszDest, int32* nLen,  const char *pszKey, int nMode);


//!生成公私钥对
  /*!
   *\param pszPubKey  公钥存放指针,长度至少1440字节
   *\param pszPrivKey 私钥存放指针,长度至少514字节
   *\param nBits      私钥数据长度，现在用1024,最大支持2048
   *\return 成功返回TRUE,失败返回FALSE
  */
_CIFOX_DLL_API BOOL TL_GenerateRsaKeyPair(char* pszPubKey, char* pszPrivKey, int nBits = 1024);

//!生成加密的公私钥对
 /*!
   *\param pszPassword 加密私钥的密钥，为明文时则取MD5摘要做加密私钥的密钥
   *\param bRaw        加密私钥的密钥的类型，TRUE表示pszPassword为明文，FALSE表示pszPassword是一个16字节的MD5摘要
   *\param pszPubKey  公钥存放指针,长度至少1440字节,其中前16个字节存放私钥的md5计算的摘要
   *\param pszPrivKey 私钥存放指针,长度至少514字节
   *\param nBits      私钥数据长度，现在用1024,最大支持2048
   *\return 成功返回TRUE,失败返回FALSE
  */
_CIFOX_DLL_API BOOL TL_GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits = 1024);


//!使用RSA私钥加密数据
 /*
  *\param pszInput  需要加密的数据。
  *\param nInput    需要加密的数据长度
  *\param pszOutput 加密过的数据，至少128字节
  *\param pnOutput  返回加密的数据长度
  *\param pszRSAKey 加密用的RSA公钥
  *\return 成功返回TRUE,失败返回FALSE
  */
_CIFOX_DLL_API BOOL TL_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAPubKey);

//!使用RSA密钥解密数据
 /*
  *\param pszInput  需要解密的数据。
  *\param nInput    需要解密的数据长度
  *\param pszOutput 解密过的数据，至少128字节
  *\param pnOutput  返回解密的数据长度
  *\param pszRSAKey 解密用的RSA私钥
  *\return 成功返回TRUE,失败返回FALSE
  */
_CIFOX_DLL_API BOOL TL_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAPrivKey);

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvRSAKey：签名用的私钥。
//
//输出：是否正确
//
_CIFOX_DLL_API BOOL TL_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);

//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//

_CIFOX_DLL_API BOOL TL_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvRSAKey);

/************************************************************************/
/*	
*** author: yujianchu@myhexin.com
*** create: 2015-03-25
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
_CIFOX_DLL_API BOOL TL_SM3_DigestPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszDigest);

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
_CIFOX_DLL_API void TL_Sm4CBC(const char* pszSrc, char* pszDest, int32* nLen, 
							  const char *pszKey, int nMode, int32 nKeyLen = 16);


//!生成SM2公私钥对
/*!
*\param pszPubKey  公钥存放指针,长度至少1440字节
*\param pszPrivKey 私钥存放指针,长度至少514字节
*\param nBits      私钥数据长度，现在用1024,最大支持2048
*\return 成功返回TRUE,失败返回FALSE
*/
_CIFOX_DLL_API BOOL TL_GenerateSm2KeyPair(char* pszPubKey, char* pszPrivKey, int nBits = 512);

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
_CIFOX_DLL_API BOOL TL_GenerateSm2KeyPairAndSm4(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey, int nBits = 512);

//!使用SM2私钥加密数据
/*
*\param pszInput  需要加密的数据。
*\param nInput    需要加密的数据长度
*\param pszOutput 加密过的数据，至少128字节
*\param pnOutput  返回加密的数据长度
*\param pszRSAKey 加密用的RSA公钥
*\return 成功返回TRUE,失败返回FALSE
*/
_CIFOX_DLL_API BOOL TL_SM2_EncryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2PubKey);

//!使用SM2密钥解密数据
/*
*\param pszInput  需要解密的数据。
*\param nInput    需要解密的数据长度
*\param pszOutput 解密过的数据，至少128字节
*\param pnOutput  返回解密的数据长度
*\param pszRSAKey 解密用的RSA私钥
*\return 成功返回TRUE,失败返回FALSE
*/
_CIFOX_DLL_API BOOL TL_SM2_DecryptPacket(unsigned char *pszInput, unsigned int nInput, unsigned char *pszOutput, unsigned int *pnOutput, void *pvSM2PrivKey);

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvSM2Key：签名用的私钥。
//
//输出：是否正确
//
_CIFOX_DLL_API BOOL TL_SM2_SignPacket(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvSM2Key);

//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvSM2Key：解密签名用的公钥。
//
//输出：是否正确
//

_CIFOX_DLL_API BOOL TL_SM2_VerifyPacketSignature(unsigned char *pszPacket, uint32 nPacketLen, unsigned char *pszSignature, void *pvSM2Key);


#ifdef _CIFOX_AS_TEMPLATE_
#include "security.cpp"
#endif

#endif

