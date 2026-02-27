// -*- C++ -*-
#ifndef _CREGEXP_HEAD_H
#define _CREGEXP_HEAD_H

#include "regexp.h"
#include <iostream>
#include <vector>

#include "regexp_custom.h"
using namespace std;
class CRegExpException
{
public:
    CRegExpException(int nError);

    int GetError() const;
    CString GetErrorString() const;

private:
    int m_nError;
};

class CRegExp
{
public:
    CRegExp(LPCTSTR pszPattern);
    ~CRegExp();

    BOOL Exec(LPCTSTR sMatch);
	BOOL Exec();	//接着上次的继续匹配

    BOOL IsMatched(int nSubExp = 0) const;
    int GetMatchStart(int nSubExp = 0) const;
    int GetMatchEnd(int nSubExp = 0) const;
    CString GetMatch(int nSubExp = 0) const;
	int GetNumberOfMatches() const;
	int GetMatchOffset() const; //取得上次匹配截至的偏移量

protected:
    void ResetMatches();
    void ConvertError(int nErrorCode) const;
    
    typedef regexp *PREGEXP;
    PREGEXP m_preCompiled;
    CString m_sMatch;
    std::vector<regmatch> m_arMatches;

private:
    // disable copying
    CRegExp(const CRegExp&);
    CRegExp& operator=(const CRegExp&);
};

#endif