// DTDIoptions.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "DTDIoptions.h"
#include "CommonFunctions.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CommonFunctions cmnf;

/////////////////////////////////////////////////////////////////////////////
// DTDIoptions dialog


DTDIoptions::DTDIoptions(CWnd* pParent /*=NULL*/)
	: CDialog(DTDIoptions::IDD, pParent)
{
	//{{AFX_DATA_INIT(DTDIoptions)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);
	m_nID = DTDIoptions::IDD;
}


void DTDIoptions::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DTDIoptions)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DTDIoptions, CDialog)
	//{{AFX_MSG_MAP(DTDIoptions)
	ON_BN_CLICKED(IDC_MSNFILE, OnMsnfile)
	ON_BN_CLICKED(IDC_ResimAll, OnResimAll)
	ON_BN_CLICKED(IDC_ResimMiss, OnResimMiss)
	ON_BN_CLICKED(IDC_NoResim, OnNoResim)
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DTDIoptions message handlers

void DTDIoptions::OnMsnfile() 
{
	m_pParent->useMSNFILE = !m_pParent->useMSNFILE;
	
}

void DTDIoptions::SetParent(CDtdiDlg * pParent)
{
	m_pParent = (CDtdiDlg *) pParent;
}

void DTDIoptions::OnResimAll() 
{
	simall = !simall;
	simsome = false;
	if (simall) {
		simnone = false;
	} else {
		simnone = true;
	}
	DTDIoptions::SetButtons();
}

void DTDIoptions::OnResimMiss() 
{
	simsome = !simsome;
	if (simsome) {
		simall = simnone = false;
	} else {
		simall = false;
		simnone = true;
	}
	DTDIoptions::SetButtons();
}

void DTDIoptions::OnNoResim() 
{
	simnone = !simnone;
	if (simnone) {
		simall = simsome = false;
	} else {
		simall = true;
		simsome = false;
	}
	DTDIoptions::SetButtons();
}

void DTDIoptions::SetButtons()
{
	DTDIoptions::SetButton(simnone, IDC_NoResim);
	DTDIoptions::SetButton(simall, IDC_ResimAll);
	DTDIoptions::SetButton(simsome, IDC_ResimMiss);

}

void DTDIoptions::SetButton(bool var, int varButton)
{
	if (var)
		SendDlgItemMessage(varButton,    // button identifier 
                    BM_SETCHECK,          // message 
                    1,                    // check state unchecked) 
                    0);                   // must be zero 
	else
		SendDlgItemMessage(varButton,    // button identifier 
                    BM_SETCHECK,          // message 
                    0,                    // check state unchecked) 
                    0);                   // must be zero 
}

BOOL DTDIoptions::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	strSection = "DTDI";
	int mflag;
	cmnf.GetKeyString("CfgPath", CfgFileName, CFG_DIR);
	strcat(CfgFileName, "rics.ini");

	mflag = GetPrivateProfileInt("DTDI", "SIMNONE", 0, CfgFileName);
	simnone = (mflag == 1);
	if (simnone) {
		simall = simsome = false;
	} else {
		mflag = GetPrivateProfileInt("DTDI", "SIMALL", 1, CfgFileName);
		simall = (mflag == 1);
		simsome = !simall;
	}
	DTDIoptions::SetButtons();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DTDIoptions::OnCancelMode() 
{
	CDialog::OnCancelMode();
}

void DTDIoptions::OnOK() 
{
#ifdef _JORDAN
	simall = false;
	simsome = false;
	simnone = true;
#endif
	resimAll = simall;
	resimSome = simsome;
	resimNone = simnone;
	if (simnone) {
		WritePrivateProfileString("DTDI", "SIMNONE", "1", CfgFileName);
		WritePrivateProfileString("DTDI", "SIMALL", "0", CfgFileName);
	} else if (simsome) {
		WritePrivateProfileString("DTDI", "SIMNONE", "0", CfgFileName);
		WritePrivateProfileString("DTDI", "SIMALL", "0", CfgFileName);
	} else if (simall) {
		WritePrivateProfileString("DTDI", "SIMNONE", "0", CfgFileName);
		WritePrivateProfileString("DTDI", "SIMALL", "1", CfgFileName);
	}

	CDialog::OnOK();
}
