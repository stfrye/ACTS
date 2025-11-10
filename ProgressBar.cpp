// ProgressBar.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "ProgressBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ProgressBar dialog


ProgressBar::ProgressBar(CWnd* pParent /*=NULL*/)
	: CDialog(ProgressBar::IDD, pParent)
{
	//{{AFX_DATA_INIT(ProgressBar)
	m_progressPercent = _T("");
	//}}AFX_DATA_INIT
	m_pParent = pParent;
	m_nID = ProgressBar::IDD;
}


void ProgressBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ProgressBar)
	DDX_Control(pDX, IDC_MERGEPROGRESS, m_progress1);
	DDX_Text(pDX, IDC_ProgressPercent, m_progressPercent);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(ProgressBar, CDialog)
	//{{AFX_MSG_MAP(ProgressBar)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// ProgressBar message handlers

BOOL ProgressBar::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_progress1.SetRange(0,100);
	m_progress1.SetStep(1);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



BOOL ProgressBar::Create() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::Create(m_nID, NULL);
}

BOOL ProgressBar::DestroyWindow() 
{
	delete this;
	
	return CDialog::DestroyWindow();
}
