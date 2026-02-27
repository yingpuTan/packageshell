#pragma once

#include <windows.h>
#include <tchar.h>

#include <string>

class CHardwareConfig
{
public:
    CHardwareConfig(void);
    ~CHardwareConfig(void);

public:
    // 获得BIOS发布日期。
    bool GetBiosDate(std::basic_string<TCHAR>& strBiosDate) const;

    // 获得CPU字串。分宽字符和窄字符。
    bool GetCpuBrand(std::wstring& strCpuBrand) const;
    bool GetCpuBrand(std::string& strCpuBrand) const;

    int GetCpuCoreNumber() const;
};
