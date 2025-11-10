// SelectSize.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "SelectSize.h"
#include "dtdiDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SelectSize dialog


SelectSize::SelectSize(CWnd* pParent /*=NULL*/)
	: CDialog(SelectSize::IDD, pParent)
{
	//{{AFX_DATA_INIT(SelectSize)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void SelectSize::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SelectSize)
	DDX_Control(pDX, IDC_SIZECOMBO, m_sizecombo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SelectSize, CDialog)
	//{{AFX_MSG_MAP(SelectSize)
	ON_CBN_SELENDOK(IDC_SIZECOMBO, OnSelendokSizecombo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SelectSize message handlers

void SelectSize::OnSelendokSizecombo() 
{
	int temp;

	temp = m_sizecombo.GetCurSel();
	mFileSize = temp * 10 + 10;
	CDialog::OnOK();
	//msndat.kill_blue = temp;	
	
}
