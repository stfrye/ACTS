#if !defined(AFX_UNLOADDATA_H__73BCB7F4_5C2B_4CE7_AFC4_A7ACA6B1262D__INCLUDED_)
#define AFX_UNLOADDATA_H__73BCB7F4_5C2B_4CE7_AFC4_A7ACA6B1262D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UnloadData.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// UnloadData dialog

class UnloadData : public CDialog
{
// Construction
public:
	UnloadData(CWnd* pParent);   // standard constructor
	BOOL Create();

// Dialog Data
	//{{AFX_DATA(UnloadData)
	enum { IDD = IDD_UNLOAD_DATA };
	CAnimateCtrl	m_download_data_animate;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(UnloadData)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	CWnd* m_pParent;
	int m_nID;

	// Generated message map functions
	//{{AFX_MSG(UnloadData)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UNLOADDATA_H__73BCB7F4_5C2B_4CE7_AFC4_A7ACA6B1262D__INCLUDED_)
