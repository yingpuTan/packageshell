#ifndef INC_REGISTRY_H
#define INC_REGISTRY_H
#pragma	pack(1)

//////////////////////////////////////////////////////////////////////
//Registry Functions
class CRegistry
{
public:  // Constructors/destructor
	CRegistry();

	CRegistry(BOOL bReadOnly, HKEY hkeyRoot, LPCTSTR pszSubkey);
	
	virtual ~CRegistry();

public:  // Opening/closing registry subkey functions
	operator HKEY() const { return(m_hkeySubkey); }

	LONG OpenSubkey(BOOL bReadOnly, HKEY hkeyRoot, LPCTSTR pszSubkey);
	void CloseKey();

	static DWORD GetMultiStringLength(LPCTSTR psz);
	static BOOL  CompMultiString(LPTSTR psz1, LPTSTR psz2);
	static BOOL  DeleteMultiString(LPTSTR psz, LPCTSTR pszFind);
	static BOOL  FindMultiString(LPCTSTR psz, LPCTSTR pszFind);

public:  // Reading/writing registry value functions
	LONG GetDWORD(LPCTSTR pszValName, PDWORD pdw) const;
	LONG SetDWORD(LPCTSTR pszValName, DWORD dw) const;

	LONG GetString(LPCTSTR pszValName, LPTSTR psz, int nMaxSize) const;
	LONG SetString(LPCTSTR pszValName, LPCTSTR psz) const;

	LONG GetMultiString(LPCTSTR pszValName, LPTSTR psz, int nMaxSize) const;
	LONG SetMultiString(LPCTSTR pszValName, LPCTSTR psz) const;
	LONG AddMultiString(LPCTSTR pszValName, LPCTSTR psz) const;
	
	LONG GetBinary(LPCTSTR pszValName, PBYTE pb, PDWORD pcbData) const;
	LONG SetBinary(LPCTSTR pszValName, CONST BYTE* pb, int nSize) const;

	LONG GetSize(LPCTSTR pszValName, PDWORD pdw) const;

	LONG EnumValueName(CStringArray &ayValueName);
private:
	HKEY  m_hkeySubkey;
	BOOL  m_bClose;
private:
	LONG GetVal(LPCTSTR pszValName, PBYTE pbData, PDWORD pcb) const;
	LONG SetVal(LPCTSTR pszValName, DWORD dwType, CONST BYTE *pbData, DWORD cb) const;
};
//////////////////////////////////////////////////////////////////////
#pragma pack()
#endif //INC_REGISTRY_H
