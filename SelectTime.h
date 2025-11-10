#if !defined(AFX_SELECTTIME_H__3BF1D347_79EF_46EF_8696_7660A4357314__INCLUDED_)
#define AFX_SELECTTIME_H__3BF1D347_79EF_46EF_8696_7660A4357314__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SelectTime.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SelectTime dialog

class SelectTime : public CDialog
{
// Construction
public:
	int ConvertTime(char, char, char *);
	SelectTime(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SelectTime)
	enum { IDD = IDD_SELECTTIME };
	int		m_MsnStartTime;
	int		m_MsnEndTime;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SelectTime)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
	int nvStartDataTime;
	int nvEndDataTime;
	int nvStartMsnTime;
	int nvEndMsnTime;
	int nvMsnLen;
	char szStartMsn[6];
	char szEndMsn[6];
protected:

	// Generated message map functions
	//{{AFX_MSG(SelectTime)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeMsnStartTime();
	afx_msg void OnChangeMsnEndTime();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELECTTIME_H__3BF1D347_79EF_46EF_8696_7660A4357314__INCLUDED_)
