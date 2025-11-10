// createfile.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "createfile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// createfile dialog


createfile::createfile(CWnd* pParent /*=NULL*/)
	: CDialog(createfile::IDD, pParent)
{
	//{{AFX_DATA_INIT(createfile)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);

	m_pParent = pParent;
	m_nID = createfile::IDD;
}


void createfile::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(createfile)
	DDX_Control(pDX, IDC_ANIMATE1, m_create);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(createfile, CDialog)
	//{{AFX_MSG_MAP(createfile)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// createfile message handlers
BOOL createfile::Create()
{
	int retval = CDialog::Create(m_nID, m_pParent);
	m_create.Open(IDR_AVI3);
	m_create.Play(0,-1,-1);
	return retval;
}

void createfile::PostNcDestroy() 
{
	delete this;	
}
