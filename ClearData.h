#if !defined(AFX_LEARDATA_H__68C4685A_8DFE_4EF3_838E_933F0FC6009C__INCLUDED_)
#define AFX_LEARDATA_H__68C4685A_8DFE_4EF3_838E_933F0FC6009C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ClearData.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// ClearData dialog

class ClearData : public CDialog
{
// Construction
public:
	ClearData(CWnd* pParent = NULL);   // standard constructor
	BOOL Create();

// Dialog Data
	//{{AFX_DATA(ClearData)
	enum { IDD = IDD_CLEARING_DATA };
	CAnimateCtrl	m_clear_data;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ClearData)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	CWnd* m_pParent;
	int m_nID;

	// Generated message map functions
	//{{AFX_MSG(ClearData)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEARDATA_H__68C4685A_8DFE_4EF3_838E_933F0FC6009C__INCLUDED_)
