#include "stdafx.h"
#include "HardwareConfig.h"

CHardwareConfig::CHardwareConfig(void)
{
}

CHardwareConfig::~CHardwareConfig(void)
{
}


bool CHardwareConfig::GetBiosDate(std::basic_string<TCHAR>& strBiosDate) const
{
    HKEY hKey;

    if (ERROR_SUCCESS == ::RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DESCRIPTION\\System"), 0, KEY_READ, &hKey))
    {
        BYTE data[20];      // 日期格式："03/11/2010"
        DWORD cbData = 10;

        LPCTSTR pszData = (LPCTSTR)data;

        ::RtlZeroMemory(data, cbData);

        // 在Win7上，第一次调用RegQueryValueEx会返回ERROR_MORE_DATA。但是此时data仍为空。
        LONG ret = ::RegQueryValueEx(hKey, _T("SystemBiosDate"), NULL, NULL, data, &cbData);
        while (ERROR_MORE_DATA == ret)
        {
            ret = ::RegQueryValueEx(hKey, _T("SystemBiosDate"), NULL, NULL, data + ::lstrlen(pszData) * sizeof(TCHAR), &cbData);
        }

        if (ERROR_SUCCESS != ret)
        {
            ::RegCloseKey(hKey);
            return false;
        }

        strBiosDate = pszData;

        ::RegCloseKey(hKey);
        return true;
    }

    return false;
}

bool CHardwareConfig::GetCpuBrand(std::wstring& strCpuBrand) const
{
    strCpuBrand.erase();
	
    std::string strCpuBrandA;
    if (GetCpuBrand(strCpuBrandA))
    {
		for(int i=0; i<strCpuBrandA.length(); i++)
		{
			strCpuBrand.append(1, strCpuBrandA[i]);
		}
        return true;
    }

    return false;
}

bool CHardwareConfig::GetCpuBrand(std::string& strCpuBrand) const
{
    strCpuBrand.erase();

    int CpuInfo[4];
    static char pszCpuBrandString[4 * sizeof(CpuInfo)];

    ::RtlZeroMemory(pszCpuBrandString, sizeof(pszCpuBrandString));
    ::RtlZeroMemory(CpuInfo, sizeof(CpuInfo));

    enum
    {
        CPUID_INFO_TYPE = 0x80000000,
        CPUID_INFO_TYPE_BRAND_STRING_1 = 0x80000002,
        CPUID_INFO_TYPE_BRAND_STRING_2 = 0x80000003,
        CPUID_INFO_TYPE_BRAND_STRING_3 = 0x80000004
    };


    // __cpuid(CpuInfo, CPUID_INFO_TYPE);
    __asm
    {
        PUSHAD

        MOV EAX, CPUID_INFO_TYPE
        CPUID

        MOV CpuInfo, EAX

        POPAD
    }

    unsigned nExIds = CpuInfo[0];

    if (nExIds >= CPUID_INFO_TYPE_BRAND_STRING_3)
    {
        for (int i = CPUID_INFO_TYPE_BRAND_STRING_1; i <= CPUID_INFO_TYPE_BRAND_STRING_3; ++i)
        {
            // Protopyte:
            // void __cpuid(int CPUInfo[4], int InfoType);
            //__cpuid(CpuInfo, i);

            ///////////////////////////////////////////////////////////////////////////
            // Frm MSDN:
            // +----------+-------------+-----------+---------------------------------+
            // | InfoType | Array index | Bit range |          Information            |
            // +----------+-------------+-----------+---------------------------------+
            // |0x80000002|     0-3     |   0-31    |Processor brand string           |
            // |0x80000003|     0-3     |   0-31    |Processor brand string, continued|
            // |0x80000004|     0-3     |   0-31    |Processor brand string, continued|
            // +----------+-------------+-----------+---------------------------------+
            ///////////////////////////////////////////////////////////////////////////

            __asm
            {
                PUSHAD

                MOV EAX, i
                CPUID

                MOV CpuInfo[0],  EAX
                MOV CpuInfo[4],  EBX
                MOV CpuInfo[8],  ECX
                MOV CpuInfo[12], EDX

                POPAD
            }

            switch (i)
            {
            case CPUID_INFO_TYPE_BRAND_STRING_1:
                memcpy(pszCpuBrandString, CpuInfo, sizeof(CpuInfo));
                break;

            case CPUID_INFO_TYPE_BRAND_STRING_2:
                memcpy(pszCpuBrandString + 16, CpuInfo, sizeof(CpuInfo));
                break;

            case CPUID_INFO_TYPE_BRAND_STRING_3:
                memcpy(pszCpuBrandString + 32, CpuInfo, sizeof(CpuInfo));
                break;
            }
        }

        strCpuBrand = pszCpuBrandString;

        if (strCpuBrand.empty())
        {
            return false;
        }

        return true;
    }

    return false;
}

int CHardwareConfig::GetCpuCoreNumber() const
{
    typedef void (WINAPI *PGNSI)(LPSYSTEM_INFO);

    SYSTEM_INFO si;
    PGNSI pGNSI;

    ::ZeroMemory(&si, sizeof(si));

    // 优先使用GetNativeSystemInfo。因为它在WOW64环境中能更准确地获得系统信息。
    pGNSI = (PGNSI)::GetProcAddress(::GetModuleHandle(_T("kernel32.dll")),
                                    "GetNativeSystemInfo");

    if (NULL != pGNSI)
    {
        pGNSI(&si);
    }
    else
    {
        ::GetSystemInfo(&si);
    }

    return si.dwNumberOfProcessors;
}

