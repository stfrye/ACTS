#if !defined(AFX_DTDIOPTIONS_H__292BF6BB_AB35_4824_AC75_F67076C4CF8E__INCLUDED_)
#define AFX_DTDIOPTIONS_H__292BF6BB_AB35_4824_AC75_F67076C4CF8E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DTDIoptions.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DTDIoptions dialog
#include "dtdiDlg.h"
class CDtdiDlg;

class DTDIoptions : public CDialog
{
// Construction
public:
	void SetButton(bool, int);
	void SetButtons();
	void SetParent(CDtdiDlg *);
	DTDIoptions(CWnd* pParent);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DTDIoptions)
	enum { IDD = IDD_OPTIONS_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DTDIoptions)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	CDtdiDlg * m_pParent;
	int m_nID;
	char CfgFileName[200];
	CString strSection;
	bool simnone;
	bool simsome;
	bool simall;
	// Generated message map functions
	//{{AFX_MSG(DTDIoptions)
	afx_msg void OnMsnfile();
	afx_msg void OnResimAll();
	afx_msg void OnResimMiss();
	afx_msg void OnNoResim();
	virtual BOOL OnInitDialog();
	afx_msg void OnCancelMode();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DTDIOPTIONS_H__292BF6BB_AB35_4824_AC75_F67076C4CF8E__INCLUDED_)
