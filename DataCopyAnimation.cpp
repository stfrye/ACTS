// DataCopyAnimation.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "DataCopyAnimation.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DataCopyAnimation dialog


DataCopyAnimation::DataCopyAnimation(CWnd* pParent /*=NULL*/)
	: CDialog(DataCopyAnimation::IDD, pParent)
{
	//{{AFX_DATA_INIT(DataCopyAnimation)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void DataCopyAnimation::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DataCopyAnimation)
	DDX_Control(pDX, IDC_ANIMATE1, m_animate1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DataCopyAnimation, CDialog)
	//{{AFX_MSG_MAP(DataCopyAnimation)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DataCopyAnimation message handlers

BOOL DataCopyAnimation::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_animate1.Open(IDR_AVI1);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
