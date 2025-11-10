// SelectTime.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "SelectTime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SelectTime dialog


SelectTime::SelectTime(CWnd* pParent /*=NULL*/)
	: CDialog(SelectTime::IDD, pParent)
{
	//{{AFX_DATA_INIT(SelectTime)
	m_MsnStartTime = 0;
	m_MsnEndTime = 0;
	//}}AFX_DATA_INIT
}


void SelectTime::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SelectTime)
	DDX_Text(pDX, IDC_MSN_START_TIME, m_MsnStartTime);
	DDV_MinMaxInt(pDX, m_MsnStartTime, 0, 2400);
	DDX_Text(pDX, IDC_MSN_END_TIME, m_MsnEndTime);
	DDV_MinMaxInt(pDX, m_MsnEndTime, 0, 2400);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SelectTime, CDialog)
	//{{AFX_MSG_MAP(SelectTime)
	ON_EN_CHANGE(IDC_MSN_START_TIME, OnChangeMsnStartTime)
	ON_EN_CHANGE(IDC_MSN_END_TIME, OnChangeMsnEndTime)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SelectTime message handlers

void SelectTime::OnOK() 
{
	int nvTemp;
	nvTemp = atoi(szStartMsn);
	nvStartOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;
	nvTemp = atoi(szEndMsn);
	nvEndOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;
	if (nvMsnLen > 179) {
		CWnd::MessageBox("Mission must be less than 180 minutes","DTD Interface",MB_ICONERROR);
	} else if (nvMsnLen <= 0) {
		CWnd::MessageBox("Mission length must be greater than 0 minutes","DTD Interface",MB_ICONERROR);
	} else {
		CDialog::OnOK();
	}
}

BOOL SelectTime::OnInitDialog() 
{
	CDialog::OnInitDialog();
	char szStartData[6];
	char szEndData[6];
	char temp[25];
	int nvTemp;
	nvStartDataTime = SelectTime::ConvertTime(gtStart.hrs, gtStart.min, szStartData);
	SetDlgItemText(IDC_DATA_START_TIME, szStartData);
	nvEndDataTime = SelectTime::ConvertTime(gtEnd.hrs, gtEnd.min, szEndData);
	SetDlgItemText(IDC_DATA_END_TIME, szEndData);
	strcpy(szStartMsn, szStartData);
	SetDlgItemText(IDC_MSN_START_TIME, szStartMsn);
	nvTemp = atoi(szStartMsn);
	nvStartOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;

	strcpy(szEndMsn, szEndData);
	SetDlgItemText(IDC_MSN_END_TIME, szEndMsn);
	nvTemp = atoi(szEndMsn);
	nvEndOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;

	nvMsnLen = nvEndDataTime - nvStartDataTime;
	_itoa(nvMsnLen, temp, 10);
	strcat(temp, " minutes");
	SetDlgItemText(IDC_MSNLEN, temp);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int SelectTime::ConvertTime(char nvHr, char nvMin, char * svOuttext)
{
	int nvTime;
	int nvReturnValue;
	char temp[6];
	nvTime = nvHr * 100 + nvMin;
	nvReturnValue = nvHr * 60 + nvMin;
	_itoa(nvTime, svOuttext, 10);
	if (nvTime < 1000) {
		strcpy(temp, svOuttext);
		svOuttext[0] = '0';
		strcpy(&svOuttext[1], temp);
	}
	return nvReturnValue;
}

void SelectTime::OnChangeMsnStartTime() 
{
	int nvTemp;
	CString str;
	char temp[25];

	GetDlgItemText(IDC_MSN_START_TIME, str);
	strcpy(szStartMsn, str);
	nvTemp = atoi(szStartMsn);
	nvStartOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;
	nvMsnLen = nvEndOfMissionMinutes - nvStartOfMissionMinutes;
	_itoa(nvMsnLen, temp, 10);
	strcat(temp, " minutes");
	SetDlgItemText(IDC_MSNLEN, temp);

}

void SelectTime::OnChangeMsnEndTime() 
{
	int nvTemp;
	CString str;
	char temp[25];

	GetDlgItemText(IDC_MSN_END_TIME, str);
	strcpy(szEndMsn, str);
	nvTemp = atoi(szEndMsn);
	nvEndOfMissionMinutes = (nvTemp /100) * 60 + nvTemp % 100;
	nvMsnLen = nvEndOfMissionMinutes - nvStartOfMissionMinutes;
	_itoa(nvMsnLen, temp, 10);
	strcat(temp, " minutes");
	SetDlgItemText(IDC_MSNLEN, temp);
}
