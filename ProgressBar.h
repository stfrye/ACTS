#if !defined(AFX_PROGRESSBAR_H__96D455CD_C9AE_4741_A1CB_0E8A95DFFABC__INCLUDED_)
#define AFX_PROGRESSBAR_H__96D455CD_C9AE_4741_A1CB_0E8A95DFFABC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProgressBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// ProgressBar dialog

class ProgressBar : public CDialog
{
// Construction
public:
	ProgressBar(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(ProgressBar)
	enum { IDD = IDD_MERGE_PROGRESS };
	CProgressCtrl	m_progress1;
	CString	m_progressPercent;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ProgressBar)
	public:
	virtual BOOL Create();
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CWnd* m_pParent;
	int m_nID;

	// Generated message map functions
	//{{AFX_MSG(ProgressBar)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROGRESSBAR_H__96D455CD_C9AE_4741_A1CB_0E8A95DFFABC__INCLUDED_)
