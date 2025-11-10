#if !defined(AFX_DATACOPYANIMATION_H__AA2E47A3_1F99_4B8C_9112_6B49B0955294__INCLUDED_)
#define AFX_DATACOPYANIMATION_H__AA2E47A3_1F99_4B8C_9112_6B49B0955294__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataCopyAnimation.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DataCopyAnimation dialog

class DataCopyAnimation : public CDialog
{
// Construction
public:
	DataCopyAnimation(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DataCopyAnimation)
	enum { IDD = IDD_DATACOPYANIMATION_DIALOG };
	CAnimateCtrl	m_animate1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DataCopyAnimation)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(DataCopyAnimation)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATACOPYANIMATION_H__AA2E47A3_1F99_4B8C_9112_6B49B0955294__INCLUDED_)
