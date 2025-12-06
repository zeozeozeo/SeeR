// wseerc1.h : main header file for the WSEERC1 application
//

#if !defined(AFX_WSEERC1_H__64C51026_2F93_11D2_94BC_444553540000__INCLUDED_)
#define AFX_WSEERC1_H__64C51026_2F93_11D2_94BC_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CWseerc1App:
// See wseerc1.cpp for the implementation of this class
//

class CWseerc1App : public CWinApp
{
public:
	CWseerc1App();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWseerc1App)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CWseerc1App)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSEERC1_H__64C51026_2F93_11D2_94BC_444553540000__INCLUDED_)
