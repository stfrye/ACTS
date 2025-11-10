#if !defined(AFX_CREATEFILE_H__23DB2FC9_1F00_43B6_AA54_3326AB3B98A4__INCLUDED_)
#define AFX_CREATEFILE_H__23DB2FC9_1F00_43B6_AA54_3326AB3B98A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// createfile.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// createfile dialog

class createfile : public CDialog
{
// Construction
public:
	createfile(CWnd* pParent = NULL);   // standard constructor
	BOOL Create();

// Dialog Data
	//{{AFX_DATA(createfile)
	enum { IDD = IDD_CREATING_FILE };
	CAnimateCtrl	m_create;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(createfile)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:
	CWnd* m_pParent;
	int m_nID;

	// Generated message map functions
	//{{AFX_MSG(createfile)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CREATEFILE_H__23DB2FC9_1F00_43B6_AA54_3326AB3B98A4__INCLUDED_)
