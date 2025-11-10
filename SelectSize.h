#if !defined(AFX_SELECTSIZE_H__ED018988_4873_4B32_AE90_A5BC07F68D60__INCLUDED_)
#define AFX_SELECTSIZE_H__ED018988_4873_4B32_AE90_A5BC07F68D60__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SelectSize.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SelectSize dialog

class SelectSize : public CDialog
{
// Construction
public:
	SelectSize(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SelectSize)
	enum { IDD = IDD_SELECTSIZE };
	CComboBox	m_sizecombo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SelectSize)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SelectSize)
	afx_msg void OnSelendokSizecombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELECTSIZE_H__ED018988_4873_4B32_AE90_A5BC07F68D60__INCLUDED_)
