
#ifdef _WIN32
#define _huge 
#endif

void PacketDes(const char _huge *pszSrc, char _huge *pszDest, long & nLen, const char *pszKey, int nMode);
void Packet3Des(const char _huge *pszSrc, char _huge *pszDest, long & nLen, const char *pszKey1, const char *pszKey2, int nMode);
void MakeMac(unsigned char _huge *pszBuffer, long nLen, unsigned char *pszMac);
void CreateKey1(unsigned char *pszKey, unsigned char *pszAccount);

