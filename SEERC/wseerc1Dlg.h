// wseerc1Dlg.h : header file
//
#include "MessDlg.h"
#include "SeeR.h"
#if !defined(AFX_WSEERC1DLG_H__64C51028_2F93_11D2_94BC_444553540000__INCLUDED_)
#define AFX_WSEERC1DLG_H__64C51028_2F93_11D2_94BC_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CWseerc1Dlg dialog

class CWseerc1Dlg : public CDialog
{
// Construction
public:
	CWseerc1Dlg(CWnd* pParent = NULL);	// standard constructor
	int m_Command;
	char *m_Argv;
	int MakeFilenames(CString& p,CString& q,CString& deb);

// Dialog Data
	//{{AFX_DATA(CWseerc1Dlg)
	enum { IDD = IDD_WSEERC1_DIALOG };
	CButton	m_CheckDebug;
	CEdit	m_EditDebug;
	CStatic	m_Bmp_Compiling;
	CEdit	m_EditOutput;
	CEdit	m_EditSource;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWseerc1Dlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CWseerc1Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBUTAbout();
	afx_msg void OnBUTCompile();
	afx_msg void OnBrowse();
	afx_msg void OnCheckDebug();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSEERC1DLG_H__64C51028_2F93_11D2_94BC_444553540000__INCLUDED_)
