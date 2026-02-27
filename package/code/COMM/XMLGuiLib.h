/*
 *	使用XML脚本产生GUI
 */

#ifndef __XMLGUILIB_H__
#define __XMLGUILIB_H__

#ifndef __CUSTOMIZABLE_H__
#include "XMLCustomizable.h"
#endif

// instantiation of CXMLCustomizableDialog for MFC class CDialog
typedef CXMLCustomizableDialog<CDialog> CXMLGUIDialog;

// instantiation of CXMLCustomizablePage for MFC class CPropertyPage
typedef CXMLCustomizablePage<CPropertyPage> CXMLGUIPropertyPage;

// instantiation of CXMLCustomizableForm for MFC class CFormView
typedef CXMLCustomizableForm<CFormView> CXMLGUIFormView;

#endif  //__XMLGUILIB_H__