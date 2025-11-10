// UnloadData.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "UnloadData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// UnloadData dialog


UnloadData::UnloadData(CWnd* pParent /*=NULL*/)
	: CDialog(UnloadData::IDD, pParent)
{
	//{{AFX_DATA_INIT(UnloadData)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);

	m_pParent = pParent;
	m_nID = UnloadData::IDD;
}


void UnloadData::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(UnloadData)
	DDX_Control(pDX, IDC_ANIMATE1, m_download_data_animate);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(UnloadData, CDialog)
	//{{AFX_MSG_MAP(UnloadData)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// UnloadData message handlers

BOOL UnloadData::Create()
{
	int retval = CDialog::Create(m_nID, m_pParent);
	m_download_data_animate.Open(IDR_AVI1);
	m_download_data_animate.Play(0,-1,-1);
	return retval;
}

void UnloadData::PostNcDestroy()
{
	delete this;
}
