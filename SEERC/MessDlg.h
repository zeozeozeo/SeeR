#if !defined(AFX_MESSDLG_H__F2A40AC2_2FC7_11D2_94BC_444553540000__INCLUDED_)
#define AFX_MESSDLG_H__F2A40AC2_2FC7_11D2_94BC_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MessDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMessDlg dialog

class CMessDlg : public CDialog
{
// Construction
public:
	CString msg;
	CMessDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMessDlg)
	enum { IDD = IDD_Message };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMessDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMessDlg)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MESSDLG_H__F2A40AC2_2FC7_11D2_94BC_444553540000__INCLUDED_)
