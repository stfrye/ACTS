// ClearData.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "ClearData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ClearData dialog


ClearData::ClearData(CWnd* pParent /*=NULL*/)
	: CDialog(ClearData::IDD, pParent)
{
	//{{AFX_DATA_INIT(ClearData)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);

	m_pParent = pParent;
	m_nID = ClearData::IDD;
}


void ClearData::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ClearData)
	DDX_Control(pDX, IDC_ANIMATE1, m_clear_data);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(ClearData, CDialog)
	//{{AFX_MSG_MAP(ClearData)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// ClearData message handlers

BOOL ClearData::Create()
{
	int retval = CDialog::Create(m_nID, m_pParent);
	m_clear_data.Open(IDR_AVI2);
	m_clear_data.Play(0,-1,-1);
	return retval;
}

void ClearData::PostNcDestroy() 
{
	delete this;	
}
