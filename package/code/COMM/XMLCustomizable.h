/***********************************************************************
*
* This module is part of the XMLGUI system 
*
* File name:       XMLCustomizablePages.h
*
* Creation date:   [21 AUGUST 2002] 
*
* Author(s):       [Kolosenko Ruslan]
*
* Description:     Declares class CXMLCustomizablePage - template class
*                  for various kinds of customizable property pages
*
**********************************************************************/

#ifndef __CUSTOMIZABLE_H__
#define __CUSTOMIZABLE_H__


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DlgTemplate.h"
class CXMLElement;

#ifndef _AFX_NO_OCC_SUPPORT
void XMLGUI_EXT_CLASS CXMLCustomizable_InitializeForm(CFormView* pFormView,
          _AFX_OCC_DIALOG_INFO* pOccDialogInfo, CDlgTemplate* pDlgTemplate,
          LPCTSTR szTemplateName);
#endif /* _AFX_NO_OCC_SUPPORT */


template <class PageClass> class CXMLCustomizablePage : public PageClass
{
public:
       // one version of constructor accepts resource ID as a reserve
       // for form creation if the XML file is not valid
    CXMLCustomizablePage(CXMLElement* pXMLElement, UINT nIDTemplate = 0, UINT nIDCaption = 0)
        : PageClass(nIDTemplate, nIDCaption)
    {
        m_pXMLElement = pXMLElement;   // store the name of the XML file

           // try to read dialog template from the specified XML file
        if ( !m_pXMLElement.IsEmpty() && m_Template.SerializeFrom(pXMLElement) )
        {
               // if XML is read successfully - initialize the property page
               // with the obtained dialog template
            m_psp.dwFlags |= PSP_DLGINDIRECT;
            m_psp.pResource = (LPDLGTEMPLATE)m_Template;
            m_lpDialogInit = m_Template.GetInitData();
        }
    }

       // another version of constructor accepts resource name as a reserve
       // for dialog creation if the XML file is not valid
    CXMLCustomizablePage(CXMLElement* pXMLElement, LPCTSTR szTemplateName, UINT nIDCaption = 0)
        : PageClass(szTemplateName, nIDCaption)
    {
        m_pXMLElement = pXMLElement;

           // try to read dialog template from the specified XML file
        if ( !m_pXMLElement.IsEmpty() && m_Template.SerializeFrom(pXMLElement) )
        {
               // if XML is valid - initialize the property page from XML
            m_psp.dwFlags |= PSP_DLGINDIRECT;
            m_psp.pResource = (LPDLGTEMPLATE)m_Template;
            m_lpDialogInit = m_Template.GetInitData();
        }
    }

protected:
    CDlgTemplate m_Template;   // dialog template object holding the Win32 DLGTEMPLATE
    CString      m_pXMLElement;  // full name of the file with XML-style dialog template
};


template <class FormClass> class CXMLCustomizableForm : public FormClass
{
public:
       // one version of constructor accepts resource ID as a reserve
       // for form creation if the XML file is not valid
    CXMLCustomizableForm(CXMLElement* pXMLElement, UINT nDlgResourceID = 0)
           :FormClass(nDlgResourceID)
    {
           // store the name of the XML file for later use in the Create method
        m_pXMLElement = pXMLElement;
    }

       // another version of constructor accepts resource name as a reserve
       // for dialog creation if the XML file is not valid
    CXMLCustomizableForm(CXMLElement* pXMLElement, LPCTSTR szTemplateName)
           :FormClass(szTemplateName)
    {
           // store the name of the XML file for later use in the Create method
        m_pXMLElement = pXMLElement;
    }

    virtual ~CXMLCustomizableForm() {};

       // Create method is similar to MFC class CFormView::Create
       // only functionality to load dialog template from XML is added
    virtual BOOL Create(LPCTSTR /*lpszClassName*/, LPCTSTR /*lpszWindowName*/,
	   DWORD dwRequestedStyle, const RECT& rect, CWnd* pParentWnd, UINT nID,
	   CCreateContext* pContext)
    {
        m_pCreateContext = pContext;    // save state for later OnCreate

           // call PreCreateWindow to get prefered extended style
        CREATESTRUCT cs;
        memset(&cs, 0, sizeof(CREATESTRUCT));
        if ( dwRequestedStyle == 0 )
        {
            dwRequestedStyle = AFX_WS_DEFAULT_VIEW;
        }
        cs.style = dwRequestedStyle;

        if ( !PreCreateWindow(cs) )
        {
               // form view creation is aborted in the overriden PreCreateWindow
            return FALSE;
        }

           // try to parse XML file with dialog template
        if ( m_pXMLElement && m_Template.SerializeFrom(m_pXMLElement) )
        {
               // it is necessary to set WS_CHILD style bit for a Form View
            m_Template.style |= WS_CHILD;
               // if XML file is valid - create form using the read template
            CreateDlgIndirect((LPDLGTEMPLATE)m_Template,pParentWnd);
        }
        else
        {
               // otherwise switch to the template contained in the resource file
            CreateDlg(m_lpszTemplateName,pParentWnd);
        }

        m_pCreateContext = NULL;

           // we use the style from the template - but make sure that
           // the WS_BORDER bit is correct
           // the WS_BORDER bit will be whatever is in dwRequestedStyle
        ModifyStyle(WS_BORDER|WS_CAPTION, cs.style & (WS_BORDER|WS_CAPTION));
        ModifyStyleEx(WS_EX_CLIENTEDGE, cs.dwExStyle & WS_EX_CLIENTEDGE);
        
           // set view's child window ID
        SetDlgCtrlID(nID);
        
           // adjust scrolling characteristics
        CRect rectTemplate;
        GetWindowRect(rectTemplate);
        SetScrollSizes(MM_TEXT, rectTemplate.Size());

           // initialize OLE controls on the form view
        ExecuteDlgInit((LPVOID)NULL);

           // adjust window position of the form view
        SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, SWP_NOZORDER|SWP_NOACTIVATE);
        
           // make visible if requested
        if ( dwRequestedStyle & WS_VISIBLE )
        {
            ShowWindow(SW_NORMAL);
        }

        return TRUE;  // creation of the form view is done successfully
    }

protected:
       // Windows messages handler for the form view
    virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
    {
        if ( message == WM_INITDIALOG )   // OLE controls initialization
        {
            Default();   // allow default to initialize first (common dialogs/etc)
            
               // create OLE controls
#ifndef _AFX_NO_OCC_SUPPORT
            CXMLCustomizable_InitializeForm(this,m_pOccDialogInfo,
                                            &m_Template,m_lpszTemplateName);
#endif /* _AFX_NO_OCC_SUPPORT */
            
            return FALSE;   // do not call parent's initialization routine
        }      
           // pass the message to the base class window procedure
        return FormClass::OnWndMsg(message,wParam,lParam,pResult);
    }

    CDlgTemplate m_Template;    // dialog template object holding the Win32 DLGTEMPLATE
    CXMLElement* m_pXMLElement;
};

   
template <class DialogClass> class CXMLCustomizableDialog : public DialogClass
{
public:
       // one version of constructor accepts resource ID as a reserve
       // for dialog creation if the XML file is not valid
    CXMLCustomizableDialog(CXMLElement* pXMLElement, UINT nResourceID = 0, CWnd* pParent = NULL)
    {
           // store full name of XML file
        m_pXMLElement = pXMLElement;

           // first, try to read dialog template from the XML file
        if ( m_pXMLElement && m_Template.SerializeFrom(m_pXMLElement) )
        {
               // if the XML file with dialog template is valid
               // we initialize our dialog with template read from XML
            InitModalIndirect((LPDLGTEMPLATE)m_Template,pParent,
                m_Template.GetInitData());
        }
        else
        {
               // otherwise we switch to resource dialog's definition
            m_lpszTemplateName = MAKEINTRESOURCE(nResourceID);
            m_nIDHelp = nResourceID;
            m_pParentWnd = pParent;
        }
    }

       // another version of constructor accepts resource name as a reserve
       // for dialog creation if the XML file is not valid
    CXMLCustomizableDialog(CXMLElement* pXMLElement, LPCTSTR szTemplateName, CWnd* pParent = NULL)
    {
        m_pXMLElement = pXMLElement;

           // try to parse XML file with dialog template
        if ( m_pXMLElement && m_Template.SerializeFrom(m_pXMLElement) )
        {
               // if XML parsing successful - initialize dialog from XML
            InitModalIndirect((LPDLGTEMPLATE)m_Template,pParent,
                m_Template.GetInitData());
        }
        else
        {
               // otherwize initialize dialog from the resource file
            m_lpszTemplateName = szTemplateName;
            if (HIWORD(m_lpszTemplateName) == 0)
            {
                m_nIDHelp = LOWORD((DWORD)m_lpszTemplateName);
            }
            m_pParentWnd = pParent;
        }
    }

	BOOL Create(CWnd* pParentWnd = NULL)
	{
		ASSERT(m_lpDialogTemplate);
		if(m_lpDialogTemplate == NULL)
			return FALSE;

		HINSTANCE hInst = AfxGetResourceHandle();
		return CreateIndirect((LPCDLGTEMPLATE)m_lpDialogTemplate, pParentWnd, NULL);				 
	}
	virtual ~CXMLCustomizableDialog() {};

protected:

    
    CDlgTemplate m_Template;   // dialog template object holding the Win32 DLGTEMPLATE
    CXMLElement* m_pXMLElement;
};

#endif // __CUSTOMIZABLE_H__