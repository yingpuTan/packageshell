// ZCardModem.h: interface for the ZCardModem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ZCARDMODEM_H__83C4979B_FAC5_4638_942B_97AD19C2961B__INCLUDED_)
#define AFX_ZCARDMODEM_H__83C4979B_FAC5_4638_942B_97AD19C2961B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CardPort.h"
#include "ZMODEM.H"

class ZCardModem : public ZModem  
{
public:
	virtual BOOL HasRing();
	ZCardModem();
	virtual ~ZCardModem();

protected:
	CCardPort* m_pCardPort;
	
};

#endif // !defined(AFX_ZCARDMODEM_H__83C4979B_FAC5_4638_942B_97AD19C2961B__INCLUDED_)
