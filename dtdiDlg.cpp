// dtdiDlg.cpp : implementation file
//

#include "stdafx.h"
#include "dtdi.h"
#include "dtdiDlg.h"
#include "ConvertACMI_IDDS.h"
#include "ConvertDAT_IDDS.h"
#include "DataFileOps.h"
#include "UnloadData.h"
#include "ClearData.h"
#include "urmsn.h"
#include "initdata.h"
#include "ProgressBar.h"
#include "CommonFunctions.h"
#include "SelectSize.h"
#include "createfile.h"
#include "SelectTime.h"
#include "polygone_types.h"
#include "Eceflib.h"
#include "DTDIoptions.h"
#include "dtdiDlg.h"
#include "genutil.h"
#include "shmem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/*#define SLOT1	"e://fssrdata.dat"
#define SLOT2	"h://fssrdata.dat"
#define SLOT3	"j://fssrdata.dat"
#define SLOT4	"l://fssrdata.dat"*/

char *pccard_name[4];
int stat_win[] = {
   IDC_StatusMsg1,
   IDC_StatusMsg2,
   IDC_StatusMsg3,
   IDC_StatusMsg4};

unsigned int gpsStart;
mission_data msndat;
range_location_data locdata;
ifstream infile[MAXAC];
ifstream infile_wpn[MAXAC];
ifstream infile_othr[MAXAC];
ifstream infile_tht;
bool ADDS_format;
bool gf_RICSformat;
bool read_polygone_threat_file;
int podids[MAXAC];
unsigned int g_TotalBytesToMerge = 0;
int mFileSize = 50;
bomsim_database  bomsim_db[MAXSIMS + 1];
wpnsim_database sim_db[MAXSIMS + 1];
players player_data[MAXAC];
threat_players threat_player_data[MAXTHT];
threat_parameters thtparms[100];
int nvStartOfMission = 0;
int nvEndOfMission = 0;
int nvStartOfMissionMinutes = 0;
int nvEndOfMissionMinutes = 0;
ds_message4 gtStart;
ds_message4 gtEnd;
bool bvLongMission;
bool first_time;
ofstream tempfiles[MAXAC];
bool owndata[MAXAC];
bool foundMessage29[MAXAC];
bool writeTempFile[MAXAC];
CommonFunctions mUtil;

   /////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	CString	m_Author;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	m_Author = _T("");
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDtdiDlg dialog

CDtdiDlg::CDtdiDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDtdiDlg::IDD, pParent)
	, ClearAll(false)
{
	//{{AFX_DATA_INIT(CDtdiDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDtdiDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDtdiDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDtdiDlg, CDialog)
	//{{AFX_MSG_MAP(CDtdiDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_UNLOAD_1, OnUnload1)
	ON_BN_CLICKED(IDC_CLEAR_1, OnClear1)
	ON_BN_CLICKED(IDC_UNLOAD_2, OnUnload2)
	ON_BN_CLICKED(IDC_CLEAR_2, OnClear2)
	ON_BN_CLICKED(IDC_UNLOAD_3, OnUnload3)
	ON_BN_CLICKED(IDC_CLEAR_3, OnClear3)
	ON_BN_CLICKED(IDC_UNLOAD_4, OnUnload4)
	ON_BN_CLICKED(IDC_CLEAR_4, OnClear4)
	ON_BN_CLICKED(IDC_CLEAR_ALL_SLOTS, OnClearAllSlots)
	ON_BN_CLICKED(IDC_UNLOAD_ALL_SLOTS, OnUnloadAllSlots)
	ON_BN_CLICKED(IDC_REFRESH, OnRefresh)
	ON_BN_CLICKED(IDC_MERGE_FILES, OnMergeFiles)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_OPTIONS, OnOptions)
	ON_BN_CLICKED(IDC_CREATE_1, OnCreate1)
	ON_BN_CLICKED(IDC_CREATE_2, OnCreate2)
	ON_BN_CLICKED(IDC_CREATE_3, OnCreate3)
	ON_BN_CLICKED(IDC_CREATE_4, OnCreate4)
	ON_BN_CLICKED(IDC_UNLOAD_POLYGONE, OnUnloadPolygone)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDtdiDlg message handlers

BOOL CDtdiDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	int i;

	mUtil.GetVersion();
	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	CDtdiDlg::ReadConfig();
	for (i = 0; i < 4; i++)
		pccard_name[i] = new char[80];
	strcpy(pccard_name[0], SLOT1);
	strcpy(pccard_name[1], SLOT2);
	strcpy(pccard_name[2], SLOT3);
	strcpy(pccard_name[3], SLOT4);

	file_selected = CDtdiDlg::CheckSlots(slots_loaded);
	temp_file_num = 0;
	resimAll = false;
	resimSome = false;
	resimNone = true;
	useMSNFILE = false;
	unloadALLDATA = false;
	useMissionData = false;
	no_mission_file = true;
	nvStartOfMission = 0;
	first_time = true;
	ClearAll = false;
	for (i = 0; i < MAXAC; i++) {
		owndata[i] = false;
		foundMessage29[i] = false;
	}
	mUtil.ReadConfig();
	slots[0] = IDC_LIST1;
	slots[1] = IDC_LIST2;
	slots[2] = IDC_LIST3;
	slots[3] = IDC_LIST4;

	for (i = 0; i < 4; i++) {
		pList[i] = (CListBox*) GetDlgItem(slots[i]);
	}



	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CDtdiDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDtdiDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDtdiDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CDtdiDlg::OnUnload1() 
{
	UnloadData * _unloadData = new UnloadData(this);

	_unloadData->Create();
	GetDlgItem(IDC_UNLOAD_1)->EnableWindow(false);
	CDtdiDlg::Unload(0);
	GetDlgItem(IDC_UNLOAD_1)->EnableWindow();
	delete _unloadData;
	
}

void CDtdiDlg::OnClear1() 
{
	bool doit = true;

	if (ClearSafety && !ClearAll) {
		doit = mUtil.QueryDialog("Are you sure you want to clear all data from the data file?");
	}
	if (doit) {
		ClearData * _clearData = new ClearData(this);

		_clearData->Create();
		GetDlgItem(IDC_CLEAR_1)->EnableWindow(false);
		CDtdiDlg::ClearDTD(0);	
		GetDlgItem(IDC_CLEAR_1)->EnableWindow();
		delete _clearData;
	}
}

void CDtdiDlg::OnUnload2() 
{
	UnloadData * _unloadData = new UnloadData(this);

	_unloadData->Create();
	GetDlgItem(IDC_UNLOAD_2)->EnableWindow(false);
	CDtdiDlg::Unload(1);
	GetDlgItem(IDC_UNLOAD_2)->EnableWindow();
	delete _unloadData;
	
}

void CDtdiDlg::OnClear2() 
{
	bool doit = true;

	if (ClearSafety && !ClearAll) {
		doit = mUtil.QueryDialog("Are you sure you want to clear all data from the data file?");
	}
	if (doit) {
		ClearData * _clearData = new ClearData(this);

		_clearData->Create();
		GetDlgItem(IDC_CLEAR_2)->EnableWindow(false);
		CDtdiDlg::ClearDTD(1);	
		GetDlgItem(IDC_CLEAR_2)->EnableWindow();
		delete _clearData;
	}
}

void CDtdiDlg::OnUnload3() 
{
	UnloadData * _unloadData = new UnloadData(this);

	_unloadData->Create();
	GetDlgItem(IDC_UNLOAD_3)->EnableWindow(false);
	CDtdiDlg::Unload(2);
	GetDlgItem(IDC_UNLOAD_3)->EnableWindow();
	delete _unloadData;
}

void CDtdiDlg::OnClear3() 
{
	bool doit = true;

	if (ClearSafety && !ClearAll) {
		doit = mUtil.QueryDialog("Are you sure you want to clear all data from the data file?");
	}
	if (doit) {
		ClearData * _clearData = new ClearData(this);

		_clearData->Create();
		GetDlgItem(IDC_CLEAR_3)->EnableWindow(false);
		CDtdiDlg::ClearDTD(2);	
		GetDlgItem(IDC_CLEAR_3)->EnableWindow();
		delete _clearData;
	}
}

void CDtdiDlg::OnUnload4() 
{
	UnloadData * _unloadData = new UnloadData(this);

	_unloadData->Create();
	GetDlgItem(IDC_UNLOAD_4)->EnableWindow(false);
	CDtdiDlg::Unload(3);
	GetDlgItem(IDC_UNLOAD_4)->EnableWindow();
	delete _unloadData;
	
}

void CDtdiDlg::OnClear4() 
{
	bool doit = true;

	if (ClearSafety && !ClearAll) {
		doit = mUtil.QueryDialog("Are you sure you want to clear all data from the data file?");
	}
	if (doit) {
		ClearData * _clearData = new ClearData(this);

		_clearData->Create();
		GetDlgItem(IDC_CLEAR_4)->EnableWindow(false);
		CDtdiDlg::ClearDTD(3);	
		GetDlgItem(IDC_CLEAR_4)->EnableWindow();
		delete _clearData;
	}
}


void CDtdiDlg::OnClearAllSlots() 
{
	bool doit = true;

	if (ClearSafety) {
		doit = mUtil.QueryDialog("Are you sure you want to clear all data from the data file?");
	}
	if (doit) {
		ClearAll = true;
		CDtdiDlg::OnClear1();	
		CDtdiDlg::OnClear2();	
		CDtdiDlg::OnClear3();	
		CDtdiDlg::OnClear4();
		UpdateWindow();
		Sleep(CLRDELAY);
		CDtdiDlg::InfoDialog("All DTDs have been cleared.");
	}
	ClearAll = false;

}

void CDtdiDlg::OnUnloadAllSlots() 
{
	CDtdiDlg::OnUnload1();
	CDtdiDlg::OnUnload2();
	CDtdiDlg::OnUnload3();
	CDtdiDlg::OnUnload4();
	CDtdiDlg::InfoDialog("All DTDs have been unloaded.");
	
}

void CDtdiDlg::ErrorDialog(char *message)
{
	CWnd::MessageBox(message,"DTD Interface",MB_ICONERROR);
}


void CDtdiDlg::InfoDialog(char *message)
{
	CWnd::MessageBox(message,"DTD Interface",MB_ICONINFORMATION);
}



bool CDtdiDlg::CheckSlots(bool slots[])
{
	int i;
	bool file_found = false;
	CFileStatus status;

	for (i = 0; i < MAXSLOTS; i++) {
		status.m_size = 0;
		if (CFile::GetStatus(pccard_name[i], status)) {
			slots[i] = true;
			file_found = true;
			SetDlgItemText(stat_win[i], (LPCTSTR) "DTD present");
		} else {
			slots[i] = false;
			SetDlgItemText(stat_win[i], (LPCTSTR) "Slot Empty");
		}
	}
	UpdateWindow();

	return (file_found);
}

void CDtdiDlg::OnRefresh() 
{
	CDtdiDlg::CheckSlots(slots_loaded);
	
}

void CDtdiDlg::Unload(int slotnum)
{
	ifstream msgfile;
	ifstream mission_file;
	ofstream wpnfile;
	ofstream outfile;
	ofstream othrfile;
	ofstream outmsnfile;
	char othrfilename[80];
	char outfilename[80];
	char outfilename2[80];
	char outmsnfilename[80];
	char msnfilename[80];
	char line[80];
	int counter = 0;
	CFileStatus status;
	bool file_found = true;
	bool file_selected = false;
	bool noterr = true;
	CString filename;
	DataFileOps df_ops;
	pod_mission_data bvr_msndat;
	int ownpodid;
	int i;

	char tempfilename1[80];
	char tempfilenamewpn[80];
	char tempFileDir[200];
	char tempname[10];
	int idx = 0;
	char tmptime[20];
	GenUtil _util;

	
	g_TotalBytesToMerge = 0;

	if (slots_loaded[slotnum]) {

		// Create file name strings
		mUtil.GetKeyString("ReplayPath", tempFileDir, "..\\replay_data\\");
		strcat(tempFileDir, "temp\\");
		// main data file name string
		filename = pccard_name[slotnum];
		// mission.dat file name string
		strncpy(msnfilename, filename, strlen(filename) - 12);
		msnfilename[strlen(filename) - 12] = 0;
		strcat(msnfilename, "mission.dat");

		// open main data file
		msgfile.open(filename, ios::in | ios::binary NOCREATE);
		if (msgfile.fail()) {
			CDtdiDlg::ErrorDialog("Input file not found.");
			noterr = false;
		} else {
			if (useMSNFILE) {
				// Select mission data file on this computer to use instead
				// of mission.dat from flash card
			}
			// open mission.dat file
			mission_file.open(msnfilename, ios::in | ios::binary);
			if (mission_file.fail()) {
				useMissionData = false;
				isURITS = false;			
			} else {
				mission_file.read((char *) &bvr_msndat, sizeof bvr_msndat);
				if (mission_file.fail()) {
					CDtdiDlg::ErrorDialog("Error reading mission.dat file");
					useMissionData = false;
					isURITS = false;
				} else {
					mission_file.read((char *) &msndat, sizeof msndat);
					if (mission_file.fail()) {
						useMissionData = false;
						isURITS = true;
					} else {
						useMissionData = true;
						isURITS = false;
					}
				}
				mission_file.close();
			}

			// Get data format
			dataFormat = df_ops.getDataFormat(msgfile);

			if (dataFormat == 10) {
				// Data format is wmsp98-01
				sprintf(tempname, "pod%03d.", temp_file_num++);
				strcpy(tempfilename1, tempFileDir);
				strcat(tempfilename1, tempname);
				strcpy(outfilename, tempfilename1);
				strcat(outfilename, "acmi");
				
			} else if (dataFormat == 17) {
				// data format is ARDS
				// Get pod id for this DTD
				ownpodid = df_ops.getPodId(msgfile);
				if (useMissionData) {
					for (i = 0; i < msndat.number_of_ac; i++) {
						if (ownpodid == msndat.acdata[i].podid) {
							// create Temp file name strings for this DTDs pod id
							idx = i;
							sprintf(tempname, "pod%03d.", i);
							strcpy(tempfilename1, tempFileDir);
							strcat(tempfilename1, tempname);
							strcpy(outmsnfilename, tempfilename1);
							strcat(outmsnfilename, "msn");
							outmsnfile.open(outmsnfilename, ios::out | ios::binary | ios::trunc);
							outmsnfile.write((char *) &bvr_msndat, sizeof bvr_msndat);
							outmsnfile.write((char *) &msndat, sizeof msndat); 
							outmsnfile.close();
							strcpy(outfilename, tempfilename1);
							strcat(outfilename, "dat");
							tempfiles[i].open(outfilename, ios::out | ios::binary | ios::trunc);
							strcpy(tempfilenamewpn, tempfilename1);
							strcat(tempfilenamewpn, "wpn");
							wpnfile.open(tempfilenamewpn, ios::out | ios::binary | ios::trunc);
							if (wpnfile.fail()) {
								CDtdiDlg::ErrorDialog("Error opening output file.");
								noterr = false;
							}
							strcpy(othrfilename, tempfilename1);
							strcat(othrfilename, "othr");
							othrfile.open(othrfilename, ios::out | ios::binary | ios::trunc);
							if (othrfile.fail()) {
								CDtdiDlg::ErrorDialog("Error opening output file.");
								noterr = false;
							}
							writeTempFile[i] = true;
							owndata[i] = true;
						} else {
							sprintf(tempname, "pod%03d.", i);
							strcpy(tempfilename1, tempFileDir);
							strcat(tempfilename1, tempname);
							strcpy(outfilename2, tempfilename1);
							strcat(tempfilename1, "msn");
							if (mUtil.CheckFileExists(tempfilename1)) {
								writeTempFile[i] = false;
							} else {
								strcat(outfilename2, "dat");
								tempfiles[i].open(outfilename2, ios::out | ios::binary | ios::trunc);
								writeTempFile[i] = true;
							}
						}
					}
				} else if (isURITS) {
					// init msndat struct from bvr_msndat
				} else {
					// Call routine to init msndat struct
				} 
			}
			if (noterr) {
				SetDlgItemText(stat_win[slotnum], (LPCTSTR) "Unloading DTD file...");
				UpdateWindow();
				counter = _readcards.UnloadCard(msgfile, tempfiles[idx], wpnfile, othrfile, idx);
				for (i = 0; i < msndat.number_of_ac; i++) {
					tempfiles[i].close();
				}
				wpnfile.close();
				sprintf(line, "%d kbytes extracted.", counter);
				strcpy(tmptime, "Start Time: ");
				strcat(tmptime, _util.Msg4toChar(gtStart.hrs, gtStart.min));
				pList[slotnum]->AddString(tmptime);//nvStartOfMission
				strcpy(tmptime, "  End Time: ");
				strcat(tmptime, _util.Msg4toChar(gtEnd.hrs, gtEnd.min));
				pList[slotnum]->AddString(tmptime);//nvEndOfMission
			} else {
				sprintf(line, "Error while downloading");
			}
		}
		
		SetDlgItemText(stat_win[slotnum], (LPCTSTR) line);
		mission_file.close();
		outmsnfile.close();
		msgfile.close();
		UpdateWindow();
	}
}

void CDtdiDlg::ClearDTD(int slotnum)
{
	fstream msgfile;
	char buf[1024];
	unsigned short clrbuf[512];
	bool eofile = false;
	int i;
	CString filename;

	if (slots_loaded[slotnum]) {

		filename = pccard_name[slotnum];
		msgfile.open(filename, ios::in | ios::out | ios::binary NOCREATE);
		if (msgfile.fail()) {
			CDtdiDlg::ErrorDialog("File not found.");
			return;
		}
		SetDlgItemText(stat_win[slotnum], (LPCTSTR) "Clearing DTD file...");
		UpdateWindow();

		for (i = 0; i < 512; i++) {
			clrbuf[i] = 0xaa55;
		}

		eofile = false;
		do {
			msgfile.read(buf, 1024);

			if (msgfile.fail()) {
				eofile = true;
			} else {
				for (i = 0; i < 1024; i += 2) {
					if ((buf[i] == 0xaa && buf[i + 1] == 0x55)) {
						eofile = true;
					} else if ((buf[i] == 0x55 && buf[i + 1] == 0xaa)) {
						eofile = true;
					} else {
						eofile = false;
						break;
					}
				}
				if (!eofile) {
					msgfile.seekg(-1024, ios::cur);
					msgfile.write((char *) clrbuf, 1024);
				}
			}
			
		} while (!eofile);
	
		msgfile.close();
		Sleep(CLRDELAY);
		SetDlgItemText(stat_win[slotnum], (LPCTSTR) "DTD Cleared");
		UpdateWindow();

	}

}

void CDtdiDlg::OnMergeFiles() 
{
	int i;
	bool file_found = false;
	CFileStatus status;
	char tempfilename1[200];
	char tempfilename2[200];
	char tempfilenamewpn[200];
	char tempfilenamemsn[200];
	char tempfilenameothr[200];
	char tempfilenametht[200];
	int numfiles = 0;
	char fname[80];
	char fileonlyname[40];
	DataFileOps df_ops;
	char line[256];
	bool noterr = true;
	bool m_checkStat = false;
	char tempFileDir[200];
	char tempname[10];
	bool bvAbort = false;
	bvLongMission = false;
	first_time = true;

	if (nvEndOfMission - nvStartOfMission > 3 * 3600 * 100) {
		bvLongMission = true;
		SelectTime dlg;
		if (dlg.DoModal() == IDCANCEL) {
			bvAbort = true;
		}
	}
	firstmissionfile = -1;

	if (bvAbort) {
		CDtdiDlg::InfoDialog("Action Cancelled.");
	} else {
		mUtil.GetKeyString("ReplayPath", tempFileDir, "..\\replay_data\\");
		strcat(tempFileDir, "temp\\");

		for (i = 0; i < MAXAC; i++) {
			status.m_size = 0;
			sprintf(tempname, "pod%03d.", i);
			strcpy(tempfilename1, tempFileDir);
			strcat(tempfilename1, tempname);
		
			if (dataFormat == 10) {
				strcpy(tempfilename2, tempfilename1);
				strcat(tempfilename2, "acmi");
			} else if (dataFormat == 17) {
				strcpy(tempfilenamewpn, tempfilename1);
				strcat(tempfilenamewpn, "wpn");
				if (CFile::GetStatus(tempfilenamewpn, status)) {
					infile_wpn[i].open(tempfilenamewpn, ios::in | ios::binary NOCREATE);
					if (infile_wpn[i].fail()) {
						CDtdiDlg::ErrorDialog("Input file not found.");
					}
				}
				strcpy(tempfilenamemsn, tempfilename1);
				strcat(tempfilenamemsn, "msn");
				if (CFile::GetStatus(tempfilenamemsn, status)) {
					infile_msn[i].open(tempfilenamemsn, ios::in | ios::binary NOCREATE);
					if (infile_msn[i].fail()) {
						CDtdiDlg::ErrorDialog("Input file not found.");
					} else {
						useMissionData = true;
						firstmissionfile = i;
					}
				}
				strcpy(tempfilenameothr, tempfilename1);
				strcat(tempfilenameothr, "othr");
				if (CFile::GetStatus(tempfilenameothr, status)) {
					infile_othr[i].open(tempfilenameothr, ios::in | ios::binary NOCREATE);
					if (infile_othr[i].fail()) {
						CDtdiDlg::ErrorDialog("Input file not found.");
					}
				}
				strcpy(tempfilename2, tempfilename1);
				strcat(tempfilename2, "dat");

			}
			if (CFile::GetStatus(tempfilename2, status)) {
				infile[i].clear();
				infile[i].open(tempfilename2, ios::in | ios::binary NOCREATE);
				if (infile[i].fail()) {
					CDtdiDlg::ErrorDialog("Input file not found.");
					numfiles--;
				}
				numfiles++;
				podids[i] = df_ops.getPodId(infile[i]);
				g_TotalBytesToMerge += (unsigned int) status.m_size;
			} else {
				break;
			}
		}
		g_TotalBytesToMerge /= 100;

		strcpy(tempfilenametht, tempFileDir);
		strcat(tempfilenametht, "thtdat.tdat");
		if (CFile::GetStatus(tempfilenametht, status)) {
			infile_tht.open(tempfilenametht, ios::binary NOCREATE);
			read_polygone_threat_file = true;
			if (infile_tht.fail()) {
				CDtdiDlg::ErrorDialog("Input threat file not found.");
				read_polygone_threat_file = false;
			}
		} else {
			read_polygone_threat_file = false;
		}

		if (numfiles > 0) {
			if (CDtdiDlg::CreateMissionData(numfiles, fname, fileonlyname)) {
				if (dataFormat == 10) {
					ConvertACMI_IDDS * _AcmiToIDDS = new ConvertACMI_IDDS;
					_AcmiToIDDS->ProcessData(numfiles, fname);
					delete _AcmiToIDDS;
				} else if (dataFormat == 17) {
					for (i = 0; i < numfiles; i++)
						infile_msn[i].close();
					ConvertDAT_IDDS * _DatToIDDS = new ConvertDAT_IDDS;
					_DatToIDDS->ProcessData(numfiles, fname, fileonlyname);
					delete _DatToIDDS;
			
				} else {
					CDtdiDlg::ErrorDialog("Unknown data format");
					noterr = false;
				}
				if (noterr) {
					sprintf(line, "Merged file is %s%s", fname, "msn50");
					CDtdiDlg::InfoDialog(line);
					for (i = 0; i < msndat.number_of_ac; i++) {
						sprintf(tempname, "pod%03d.", i);
						strcpy(tempfilename1, tempFileDir);
						strcat(tempfilename1, tempname);

						if (dataFormat == 17) {
							infile_msn[i].close();
							//if (!infile_msn[i].fail()) {
								strcpy(line, "Could not delete ");
								strcpy(tempfilenamemsn, tempfilename1);
								strcat(tempfilenamemsn, "msn");
								strcat(line, tempfilenamemsn);
								remove( tempfilenamemsn );
								//if (remove( tempfilenamemsn ) == -1 )
									//CDtdiDlg::ErrorDialog(line);
							//}
							infile_othr[i].close();
							if (!infile_othr[i].fail()) {
								strcpy(line, "Could not delete ");
								strcpy(tempfilenameothr, tempfilename1);
								strcat(tempfilenameothr, "othr");
								strcat(line, tempfilenameothr);
								if (remove( tempfilenameothr ) == -1 )
									CDtdiDlg::ErrorDialog(line);
							}
							infile_wpn[i].close();
							if (!infile_wpn[i].fail()) {
								strcpy(line, "Could not delete ");
								strcpy(tempfilenamewpn, tempfilename1);
								strcat(tempfilenamewpn, "wpn");
								strcat(line, tempfilenamewpn);
								if (remove( tempfilenamewpn ) == -1 )
									CDtdiDlg::ErrorDialog(line);
							}
							strcpy(tempfilename2, tempfilename1);
							strcat(tempfilename2, "dat");
						} else if (dataFormat == 10) {
							strcpy(tempfilename2, tempfilename1);
							strcat(tempfilename2, "acmi");
						}
						strcpy(line, "Could not delete ");
						infile[i].close();
						Sleep(50);
						strcat(line, tempfilename2);
						if (remove( tempfilename2 ) == -1 )
							CDtdiDlg::ErrorDialog(line);
					}
					temp_file_num = 0;
				}
			} else {
				CDtdiDlg::InfoDialog("Action Cancelled.");
			}
		} else {
			CDtdiDlg::InfoDialog("No downloaded files found.");
		}
	}
}

bool CDtdiDlg::CreateMissionData(int numfiles, char fullname[], char fname[])
{
	char s[5];
	char rplyFileDir[200];
	char thtmsnfilename[200];
	fstream infile_tht;
	//char ltime[9];
	//char ldate[9];
	//struct tm *lt;
	bool fileselected = false;
	int i;
	int k;
	pod_mission_data bvr_msndat;
	CFileStatus statust;
	char msnname[20];


	CFileDialog dlgFile(false, "msn50", NULL, OFN_HIDEREADONLY, "Mission Files (*.msn50) |*.msn50||");

	mUtil.GetKeyString("ReplayPath", rplyFileDir, "..\\replay_data\\");

	//dlgFile.m_ofn.lpstrFilter = "Mission Files (*.msn50)";
	dlgFile.m_ofn.lpstrInitialDir = rplyFileDir;
	dlgFile.m_ofn.lpstrTitle = "Select Output File Name";
	dlgFile.m_ofn.Flags = dlgFile.m_ofn.Flags | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
	strcpy(msnname, msndat.msgdatname);
	msnname[strlen(msndat.msgdatname) - 5] = 0;
	strcat(msnname, ".msn50");
	dlgFile.m_ofn.nMaxFile = 256;
	strcpy(dlgFile.m_ofn.lpstrFile, msnname);

	if (dlgFile.DoModal() == IDOK) {
		CString pathname = dlgFile.GetPathName();
		CString filename = dlgFile.GetFileName();
		CString extname = dlgFile.GetFileExt();
		strcpy(fullname, (LPCSTR)pathname);
		//SetDlgItemText(IDC_FILESELECTED, (LPCTSTR)fname);
		fileselected = true;
		fullname[strlen(fullname) - strlen(extname)] = 0;
		strcpy(fname, (LPCSTR)filename);
		fname[strlen(filename) - strlen(extname)] = 0;


		memset(&msndat, 0, sizeof msndat);

		if (useMissionData && firstmissionfile != -1) {
			infile_msn[firstmissionfile].read((char *) &bvr_msndat, sizeof bvr_msndat);
			infile_msn[firstmissionfile].read((char *) &msndat, sizeof msndat);
			if (infile_msn[firstmissionfile].fail()) {
				isURITS = true;
			} else {
				for (i = 0; i < numfiles; i++) {
					itoa(msndat.acdata[i].formation, s, 10);
					strcat(msndat.acdata[i].callsign, s);
					msndat.acdata[i].color += 1;
					podids[i] = msndat.acdata[i].podid;
				}
			}
			if (isURITS) {
				msndat.msn_id = 1;
				msndat.mode = 1;
				msndat.dry_temp = 70;
				strcpy(msndat.mission_time, "");
				strncpy(msndat.msnnam, filename, strlen(filename) - strlen(extname) - 1);
				msndat.range_ctr_lat = bvr_msndat.range_center_lat/100.0;
				msndat.range_ctr_long = bvr_msndat.range_center_lon/100.0;
				msndat.range_ctr_alt = (long) (bvr_msndat.range_center_alt * METERS_TO_FEET);
				msndat.number_of_ac = numfiles;
				msndat.kill_blue = 5;
				msndat.kill_red = 5;

				msndat.acdata[0].msn_id = 1;
				msndat.acdata[0].id[0] = 1;
				msndat.acdata[0].actype = bvr_msndat.acdata.ac_type;
				msndat.acdata[0].podid = bvr_msndat.acdata.pod_id;
				msndat.acdata[0].color = bvrcolor_idx[bvr_msndat.acdata.color];
				strcpy(msndat.acdata[0].callsign, bvr_msndat.acdata.call_sign);
				itoa(bvr_msndat.acdata.formation_num, s, 10);
				strcat(msndat.acdata[0].callsign, s);
				msndat.acdata[0].g_limit = 99;
				msndat.acdata[0].aoa_limit = 40;
				msndat.acdata[0].ias_limit = 100;
				msndat.acdata[0].descent_limit = 100;
				for (k = 0; k < 4; k++) {
					msndat.acdata[0].qty[k] = bvr_msndat.acdata.wpn_qty[k];
					msndat.acdata[0].wpntype[k] = bvr_msndat.acdata.wpn_type[k];
				}

				for (i = 1; i < numfiles; i++) {
					infile_msn[i].read((char *) &bvr_msndat, sizeof bvr_msndat);
					msndat.acdata[i].msn_id = 1;
					msndat.acdata[i].id[0] = i + 1;
					msndat.acdata[i].actype = bvr_msndat.acdata.ac_type;
					strcpy(msndat.acdata[i].callsign, bvr_msndat.acdata.call_sign);
					itoa(bvr_msndat.acdata.formation_num, s, 10);
					strcat(msndat.acdata[i].callsign, s);
					msndat.acdata[i].podid = bvr_msndat.acdata.pod_id;
					msndat.acdata[i].g_limit = 99;
					msndat.acdata[i].aoa_limit = 40;
					msndat.acdata[i].ias_limit = 100;
					msndat.acdata[i].descent_limit = 100;
					msndat.acdata[i].color = bvrcolor_idx[bvr_msndat.acdata.color];
					for (k = 0; k < 4; k++) {
						msndat.acdata[i].qty[k] = bvr_msndat.acdata.wpn_qty[k];
						msndat.acdata[i].wpntype[k] = bvr_msndat.acdata.wpn_type[k];
					}
				}
			}
		} else {
			msndat.number_of_ac = numfiles;
			msndat.msn_id = 1;
			msndat.range_ctr_lat = LAT;
			msndat.range_ctr_long = LON;
			msndat.range_ctr_alt = (long) ALT;
			msndat.dry_temp = 70;
			//gettimeofday(&curtim);
			//lt = localtime(&curtim.tv_sec);
			//strftime(ltime, 9, "%X", lt);	
			//strftime(ldate, 9, "%x", lt);	
			//strcpy(msndat.mission_date, ldate);
			strcpy(msndat.mission_time, "");
			strncpy(msndat.msnnam, filename, strlen(filename) - strlen(extname) - 1);
			for (int i = 0; i < numfiles; i++) {

				itoa(i + 1, s, 10);
				strcpy(&msndat.acdata[i].id[1], s);
				msndat.acdata[i].id[0] = 1;
				strcpy(msndat.acdata[i].callsign, "AC-");
				strcat(msndat.acdata[i].callsign, s);
				msndat.acdata[i].podid = podids[i];
				msndat.acdata[i].aii = 25;
				msndat.acdata[i].actype = 96; //actypes[i];
				msndat.acdata[i].color = 2;
				msndat.acdata[i].g_limit = 99;
				msndat.acdata[i].aoa_limit = 40;
				msndat.acdata[i].ias_limit = 100;
				msndat.acdata[i].descent_limit = 100;

			}
		}
		if (read_polygone_threat_file) {
			mUtil.GetKeyString("ReplayPath", thtmsnfilename, "..\\replay_data\\");
			strcat(thtmsnfilename, "temp\\thtdat.tmsn");
			if (CFile::GetStatus(thtmsnfilename, statust)) {
				infile_tht.open(thtmsnfilename, ios::in | ios::binary NOCREATE);
				if (infile_tht.fail()) {
					CDtdiDlg::ErrorDialog("Error opening mission temp file");
					read_polygone_threat_file = false;
				} else {
					infile_tht.read((char *) &thtdat, sizeof thtdat);
					infile_tht.close();
					CDtdiDlg::CreateThreatMissionData();
				}
			} else {
				read_polygone_threat_file = false;
			}
		}
	}

	return fileselected;
}

void CDtdiDlg::ReadConfig()
{
	gf_RICSformat = false;
	CLRDELAY = 15000;
	ADDS_format = true;
	mUtil.ReadConfig();
	return;


}

void CDtdiDlg::ParseText(char inbuf[], char ptr[])
{
	int i;

	for (i = 0; i < 120; i++) {
		if (inbuf[i] == '=') {
			strcpy(ptr, &inbuf[i + 2]);
			break;
		}
	}
}

float CDtdiDlg::ParseFloat(char inbuf[])
{
	int i;
	char num[20];
	float retval;

	for (i = 0; i < 120; i++) {
		if (inbuf[i] == '=') {
			strcpy(num, &inbuf[i + 1]);
			break;
		}
	}

	retval = (float) atof(num);
	return retval;
}

void CDtdiDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	int i;
	for (i = 0; i < 4; i++) 
		delete pccard_name[i];
}

int CDtdiDlg::ParseInt(char inbuf[])
{
	int i;
	char num[20];
	int retval;

	for (i = 0; i < 120; i++) {
		if (inbuf[i] == '=') {
			strcpy(num, &inbuf[i + 1]);
			break;
		}
	}

	retval = atoi(num);
	return retval;

}


void CDtdiDlg::OnOptions() 
{
	DTDIoptions dlg(this);
	dlg.SetParent(this);
	dlg.DoModal();

	CDtdiDlg::ReadConfig();	
}

void CDtdiDlg::OnCreate1() 
{
	CDtdiDlg::CreateFile(0);
}

void CDtdiDlg::OnCreate2() 
{
	CDtdiDlg::CreateFile(1);
}

void CDtdiDlg::OnCreate3() 
{
	CDtdiDlg::CreateFile(2);
}

void CDtdiDlg::OnCreate4() 
{
	CDtdiDlg::CreateFile(3);
}

void CDtdiDlg::CreateFile(int slotnum)
{
	//if (slots_loaded[slotnum]) {
		fstream dtdfile;
		SelectSize dlg;
		int i;
		unsigned short clrbuf[512];
		char * filename;
		int nResponse = dlg.DoModal();
		for (i = 0; i < 512; i++) {
			clrbuf[i] = 0xaa55;
		}
		if (nResponse == IDOK) {

			filename = pccard_name[slotnum];
			dtdfile.open(filename, ios::out | ios::binary | ios::trunc);
			if (dtdfile.fail()) {
				CDtdiDlg::ErrorDialog("File creation error.");
				return;
			}
			createfile * _createfile = new createfile(this);

		

			SetDlgItemText(stat_win[slotnum], (LPCTSTR) "Creating DTD file...");
			UpdateWindow();
			_createfile->Create();

			for (i = 0; i < mFileSize * 1000; i++) {
				dtdfile.write((char *) clrbuf, 1024);
			}
	
			dtdfile.close();
			Sleep(CLRDELAY);
			delete _createfile;
			SetDlgItemText(stat_win[slotnum], (LPCTSTR) "DTD file created");
			UpdateWindow();

		} else if (nResponse == IDCANCEL) {
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
		}
	//}

}

void CDtdiDlg::OnUnloadPolygone() 
{
	char CfgFileName[200];
	char ThtDir[200];
	char fullname[200];
	char pname[200];
	fstream tfile;
	char buf[120];

	CFileDialog dlgFile(true, "ers", NULL, OFN_HIDEREADONLY, "Threat Files (*.ers) |*.ers||");
	mUtil.GetKeyString("CfgPath", CfgFileName, CFG_DIR);
	strcat(CfgFileName, "rics.ini");

	GetPrivateProfileString("DTDI", "THTDIR", "C:\\", ThtDir, sizeof ThtDir, CfgFileName);

	dlgFile.m_ofn.lpstrInitialDir = ThtDir;
	dlgFile.m_ofn.lpstrTitle = "Select Polygone File Name";

	if(dlgFile.DoModal() == IDOK) {
		CString pathname = dlgFile.GetPathName();
		CString filename = dlgFile.GetFileName();
		CString extname = dlgFile.GetFileExt();
		strcpy(fullname, (LPCSTR)pathname);
		strcpy(pname, fullname);
		pname[strlen(pname) - strlen(filename)] = 0;
		WritePrivateProfileString("DTDI", "THTDIR", pname, CfgFileName);
		tfile.open(fullname, ios::in NOCREATE);
		if (tfile.fail()) {
			CDtdiDlg::ErrorDialog("Error opening PMR file.");
		} else {
			tfile.getline(buf, 120);
			ftimes.daynum = atoi(buf);
			tfile.getline(buf, 120);
			ftimes.starttime = atoi(buf);
			tfile.getline(buf, 120);
			ftimes.endtime = atoi(buf);
			CDtdiDlg::CreateThreatMissionData(tfile);
			tfile.close();
			tfile.open(fullname, ios::in NOCREATE);
			CDtdiDlg::CreateThreatDataFile(tfile);
			CDtdiDlg::InfoDialog("Polygone data unloaded.");
		}
	} else {
		CDtdiDlg::ErrorDialog("Action cancelled.");
	}
}

void CDtdiDlg::CreateThreatMissionData(fstream& infile)
{
	bool notdone = true;
	bool thtfound = false;
	char buf[120];
	int thtid = 0;
	int i;
	ofstream outmsnfile;
	char outmsnfilename[200];
	pg_threat_event ev;

	memset(&thtdat, 0, sizeof thtdat);
	for (i = 0; i < MAXTHT; i++) {
		pg_thtdat[i].tht_id = 0;
	}
	do {
		infile.getline(buf, 120);
		if (infile.fail()) {
			notdone = false;
		} else {
			if (strncmp(buf, "Th_Id", 5) == 0) {
				thtdat[thtid].thttype = 0;
				thtdat[thtid].msn_id = 1;
				thtdat[thtid].thtcolor = 1;
				thtdat[thtid].wpnload = 20;
				thtdat[thtid].trait = 5;
				thtdat[thtid].numgunners = 1;
				thtdat[thtid].logtht = thtid + 1;
				thtdat[thtid].thtnum = thtid + 1;

				infile.getline(buf, 120);
				thtdat[thtid].sitenum = atoi(buf);
				pg_thtdat[thtid].tht_id = thtdat[thtid].sitenum;
				infile.getline(buf, 120);
				pg_thtdat[thtid].hpos = atoi(buf);
				thtdat[thtid].alt = pg_thtdat[thtid].hpos;
				infile.getline(buf, 120);
				pg_thtdat[thtid].xpos = atoi(buf);
				infile.getline(buf, 120);
				pg_thtdat[thtid].ypos = atoi(buf);
				infile.getline(buf, 120);
				strcpy(thtdat[thtid].thtcallsign, buf);
				strcpy(pg_thtdat[thtid].thttype, thtdat[thtid].thtcallsign);
				infile.getline(buf, 120);
				strcpy(pg_thtdat[thtid].lat, buf);
				thtdat[thtid].lat = (float) CDtdiDlg::ParseLatLon(pg_thtdat[thtid].lat);
				infile.getline(buf, 120);
				strcpy(pg_thtdat[thtid].lon, buf);
				thtdat[thtid].lon = (float) CDtdiDlg::ParseLatLon(pg_thtdat[thtid].lon);
				infile.getline(buf, 120);
				strcpy(pg_thtdat[thtid].thtunits, buf);
				infile.getline(buf, 120);
				strcpy(pg_thtdat[thtid].thtsymbol, buf);
				infile.getline(buf, 120);
				strcpy(pg_thtdat[thtid].thtname, buf);
				thtid++;
				thtfound = true;
				if (thtid > MAXTHT) {
					notdone = false;
				}
			} else if (strncmp(buf, "Ev_Id", 5) == 0) {
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				ev.thtid = atoi(buf);
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				infile.getline(buf, 120);
				ev.thtsig = atoi(buf);
				infile.getline(buf, 120);
				ev.thtstat = atoi(buf);
				if (ev.thtsig > 99) {
					for (i = 0; i < MAXTHT; i++) {
						if (pg_thtdat[i].tht_id == 0) {
							break;
						}
						if (pg_thtdat[i].tht_id == ev.thtid) {
							if (thtdat[i].thttype == 0 || thtdat[i].thttype == 255) 
								thtdat[i].thttype = CDtdiDlg::PolygoneToACMI(ev.thtsig, &thtdat[i].lethal_range);
						}
					}

				}
			}
		}
	} while (notdone);
	for (i = 0; i < MAXTHT; i++) {
		if (pg_thtdat[i].tht_id == 0) {
			break;
		} else {
			if (thtdat[i].thttype == 0) {
				thtdat[i].thttype = 10;
			}
		}
	}
	if (thtfound) {
		mUtil.GetKeyString("ReplayPath", outmsnfilename, "..\\replay_data\\");
		strcat(outmsnfilename, "temp\\thtdat.tmsn");
		outmsnfile.open(outmsnfilename, ios::out | ios::binary | ios::trunc);
		if (outmsnfile.fail()) {
			CDtdiDlg::ErrorDialog("Error opening mission temp file");
		} else {
			outmsnfile.write((char *) &thtdat, sizeof thtdat);
		}
	}
}

short CDtdiDlg::PolygoneToACMI(int tsig, unsigned short * lrange)
{
	short ttype = 255;
	*lrange = 0;

	switch (tsig) {
		case BARLOCK:
			ttype = 36;
			break;
		case FLATFACE:
			// used with SA-2, SA-3, SA-4
			ttype = 37;
			break;
		case SQUATEYE:
			// used with SA-3
			ttype = 38;
			break;
		case LONGTRACK:
			// used with SA-6
			ttype = 39;
			break;
		case TOPSAIL:
			// long range search radar
			ttype = 40;
			break;
		case THINSKIN:
			// Height finder radar
			ttype = 41;
			break;
		case SIDENET:
			// Height finder
			ttype = 42;
			break;
		case ODDPAIR:
			ttype = 43;
			break;
		case NRZ2:
			ttype = 44;
			break;
		case TINSHIELD:
			ttype = 45;
			break;
		case FLATJACK:
			// Foreign AWACS
			ttype = 46;
			break;
		case FANSONGB:
			// SA2-BF
			ttype = 1;
			*lrange = (unsigned short) (50000 * METERS_TO_FEET);
			break;
		case FANSONGCE:
			// SA2-CE
			ttype = 2;
			*lrange = (unsigned short) (50000 * METERS_TO_FEET);
			break;
		case WILDCARD:
			break;
		case LOWBLOW:
			// SA-3
			ttype = 3;
			*lrange = (unsigned short) (25000 * METERS_TO_FEET);
			break;
		case PATHAND:
			// SA-4
			ttype = 5;
			*lrange = (unsigned short) (55000 * METERS_TO_FEET);
			break;
		case SQUAREPAIR:
			// SA-5
			ttype = 7;
			*lrange = (unsigned short) (50000 * METERS_TO_FEET);
			break;
		case STRAIGHTFLUSH:
			// SA-6
			ttype = 8;
			*lrange = (unsigned short) (24000 * METERS_TO_FEET);
			break;
		case LANDROLL:
			// SA-8
			ttype = 10;
			*lrange = (unsigned short) (12000 * METERS_TO_FEET);
			break;
		case FIRECAN:
			ttype = 32;
			*lrange = (unsigned short) (35000 * METERS_TO_FEET);
			break;
		case FLAPWHEEL:
			ttype = 33;
			*lrange = (unsigned short) (10000 * METERS_TO_FEET);
			break;
		case GUNDISH:
			ttype = 31;
			*lrange = (unsigned short) (10000 * METERS_TO_FEET);
			break;
		case DOGEAR:
			// SA-13
			ttype = 16;
			*lrange = (unsigned short) (80000 * METERS_TO_FEET);
			break;
		case HOTSHOT:
			ttype = 26;
			*lrange = (unsigned short) (13000 * METERS_TO_FEET);
			break;
		case PEELGROUP:
			// SA-N-1
			ttype = 4;
			*lrange = (unsigned short) (30000 * METERS_TO_FEET);
			break;
		case HEADLIGHT:
			// SA-N-3A
			ttype = 4;
			*lrange = (unsigned short) (25000 * METERS_TO_FEET);
			break;
		case POPGROUP:
			// SA-N-4
			ttype = 6;
			*lrange = (unsigned short) (55000 * METERS_TO_FEET);
			break;
		case DRUMTILT:
			// Naval AAA
			ttype = 47;
			break;
		case MUFFCOB:
			// Naval AAA
			ttype = 48;
			break;
		case SUNVISOR:
			// Naval AAA
			ttype = 49;
			break;
		case BASSTILT:
			// Naval AAA
			ttype = 49;
			break;
		case HAWKSCREECH:
			// Naval AAA
			ttype = 49;
			break;
		case OWLSCREECH:
			// Naval AAA
			ttype = 49;
			break;
		case SPINSCAN:
			// Naval AAA
			ttype = 49;
			break;
		case SCANODD:
			// Naval AAA
			ttype = 49;
			break;
		case SCANCAN:
			// Naval AAA
			ttype = 49;
			break;
		case BIGNOSE:
			// Naval AAA
			ttype = 49;
			break;
		case SKIPSPIN:
			ttype = 9;
			break;
		case JAYBIRD:
			ttype = 9;
			break;
		case FOXFIRE:
			ttype = 9;
			break;
		case TWINSCAN:
			ttype = 9;
			break;
		case HIGHLARK:
			ttype = 9;
			break;
		case VOLEA3:
			ttype = 9;
			break;
		case MARCONI802:
			ttype = 9;
			break;
		case HAWK:
			ttype = 9;
			break;
		case UAR1021:
			ttype = 9;
			break;
		case FLYCATCHER1:
			ttype = 9;
			break;
		case FLEDERMAUS:
			ttype = 9;
			break;
		case SPQ9:
			ttype = 9;
			break;
		case SPG35:
			ttype = 9;
			break;
		case DRBC32:
			ttype = 9;
			break;
		case SPG0100:
			ttype = 9;
			break;
		case Type992:
			ttype = 9;
			break;
		case DRAC38CCYRANO:
			ttype = 9;
			break;
		case DRAC39AAGAVE:
			ttype = 9;
			break;
		case ARI5982BLUEFOX:
			ttype = 9;
			break;
		case FOXHUNTER:
			ttype = 9;
			break;
		case APG66:
			ttype = 9;
			break;
		default:
			ttype = 255;
	}
	return ttype;
}

void CDtdiDlg::CreateThreatDataFile(fstream& infile)
{
	bool notdone = true;
	ofstream outmsnfile;
	char outmsnfilename[200];
	GenUtil mGenUtil;
	pg_threat_event ev;
	char buf[200];
	int i;
	//double x, y, z;
	//double lat, lon;
	//int alt;
	//long xpos, ypos, zpos;

	mUtil.GetKeyString("ReplayPath", outmsnfilename, "..\\replay_data\\");
	strcat(outmsnfilename, "temp\\thtdat.tdat");
	outmsnfile.open(outmsnfilename, ios::out | ios::binary | ios::trunc);
	if (outmsnfile.fail()) {
		CDtdiDlg::ErrorDialog("Error opening threat data file");
	} else {
		do {
			infile.getline(buf, 120);
			if (infile.fail()) {
				notdone = false;
			} else {
				if (strncmp(buf, "Ev_Id", 5) == 0) {
					infile.getline(buf, 120);
					ev.time = atoi(buf);
					infile.getline(buf, 120);
					ev.thtid = atoi(buf);
					infile.getline(buf, 120);
					ev.mode3a = atoi(buf);
					infile.getline(buf, 120);
					ev.tracknum = atoi(buf);
					infile.getline(buf, 120);
					ev.xpos = atoi(buf);
					infile.getline(buf, 120);
					ev.ypos = atoi(buf);
					infile.getline(buf, 120);
					ev.flight_level = atoi(buf);
					infile.getline(buf, 120);
					CDtdiDlg::ParseThreatSignal(buf, &ev);
					//ev.thtsig = atoi(buf);
					infile.getline(buf, 120);
					ev.thtstat = atoi(buf);
					infile.getline(buf, 120);
					strncpy(ev.threat_text, buf, 64);
					CDtdiDlg::ParsePolygoneThtTxt(buf, &ev);
					infile.getline(buf, 120);
					ev.az = (float) atoi(buf);
					infile.getline(buf, 120);
					ev.el = (float) atoi(buf);
					infile.getline(buf, 120);
					ev.range = atoi(buf);
					for (i = 0; i < MAXTHT; i++) {
						if (pg_thtdat[i].tht_id == 0) {
							break;
						}
						if (pg_thtdat[i].tht_id == ev.thtid) {
							ev.acmitht_id = i + 1;
							if (strncmp(pg_thtdat[i].thtunits, "R", 1) == 0) {
								if (ev.az != 0 && ev.el != 0) {
									ev.az = ev.az * 3.0f / 500.0f;
									ev.el = ev.el * 3.0f / 500.0f;
									ev.range = (long) (100.0 * ev.range * METERS_TO_FEET);
								}
							} else if (strncmp(pg_thtdat[i].thtunits, "N", 1) == 0) {
								ev.az = ev.az * 9.0f / 1600.0f;
								ev.el = ev.el * 9.0f / 1600.0f;
								ev.range = (long) (100.0 * ev.range * METERS_TO_FEET);
							} else if (strncmp(pg_thtdat[i].thtunits, "D", 1) == 0) {
								if (ev.az == 0 && ev.el == 0) {
									/*x = ev.xpos/100.0 - pg_thtdat[i].xpos;
									y = ev.ypos/100.0 - pg_thtdat[i].ypos;
									z = 100 * ev.flight_level - pg_thtdat[i].hpos;
									ev.az = (float) (atan2(x, y) * RAD_TO_DEG);
									ev.el = (float) (atan2(z, sqrt(x*x + y*y)) * RAD_TO_DEG);
									ev.range = (long) sqrt(x*x + y*y + z*z);*/
								} else {
									ev.az = ev.az / 10.0f;
									ev.el = ev.el / 10.0f;
									ev.range = (long) (100.0 * ev.range * NM_TO_FEET);
								}
							} else if (strncmp(pg_thtdat[i].thtunits, "K", 1) == 0) {
								ev.az = ev.az / 10.0f;
								ev.el = ev.el / 10.0f;
								ev.range = (long) (100.0 * ev.range * METERS_TO_FEET);
							} else {
								ev.az = 0;
								ev.el = 0;
								ev.range = 0;
							}
						}
					}
					outmsnfile.write((char *) &ev, sizeof ev);
				} else if (strncmp(buf, "Po_Id", 5) == 0) {
				}
			}
		} while (notdone);
	}
}

void CDtdiDlg::CreateThreatMissionData()
{
	int i;
	GenUtil mUtil;
	//msndat.number_of_tht = 0;
	double lat;
	double lon;
	int alt;
	// debug
	Eceflib _eceflib;
	double ecef[3];
	float xyz[3];
	double lat_rad = (msndat.range_ctr_lat /180)*PI;
	double lon_rad = (msndat.range_ctr_long /180)*PI;

	
	_eceflib.ecef_ltp_matrix(lat_rad, lon_rad, locdata.elm);
	_eceflib.geo_ecef_convert(lat_rad, lon_rad, msndat.range_ctr_alt, locdata.origin_ecef);

	CDtdiDlg::FillThreatParms();
	for (i = 0; i < MAXTHT; i++) {
		if (thtdat[i].thttype == 0) {
			break;
		}
		msndat.thtdata[i].msn_id = thtdat[i].msn_id;
		msndat.thtdata[i].thttype = thtdat[i].thttype;
		msndat.thtdata[i].thtcolor = thtdat[i].thtcolor;
		msndat.thtdata[i].wpnload = thtdat[i].wpnload;
		msndat.thtdata[i].trait = thtdat[i].trait;
		msndat.thtdata[i].numgunners = thtdat[i].numgunners;
		msndat.thtdata[i].logtht = thtdat[i].logtht;
		msndat.thtdata[i].thtnum = thtdat[i].thtnum;
		msndat.thtdata[i].sitenum = thtdat[i].sitenum;
		msndat.thtdata[i].lethal_range = thtdat[i].lethal_range;
		strcpy(msndat.thtdata[i].thtcallsign, thtdat[i].thtcallsign);
		lat = msndat.thtdata[i].lat = thtdat[i].lat;
		lon = msndat.thtdata[i].lon = thtdat[i].lon;
		alt = msndat.thtdata[i].alt = thtdat[i].alt;
		mUtil.GeoidToLTP(lat, lon, alt, msndat.thtdata[i].xpos,
			msndat.thtdata[i].ypos, msndat.thtdata[i].zpos);
		_eceflib.geo_ecef_convert(lat*DEG_TO_RAD, lon*DEG_TO_RAD, alt, ecef);
		_eceflib.ecef_ltp_convert(xyz, ecef, locdata.origin_ecef, &locdata.elm[0][0]);
		msndat.number_of_tht++;
	}
}

double CDtdiDlg::ParseLatLon(char inbuf[])
{
	double retval = 0;
	double t2;
	int i;
	bool foundDegrees = false;
	bool foundMinutes = false;
	bool foundSeconds = false;
	char temp[5];
	int posmin = 0;
	int possec = 0;

	for (i = 0; i < 16; i++) {
		if (inbuf[i] == ' ') {
			if (!foundDegrees) {
				foundDegrees = true;
				strncpy(temp, inbuf, i);
				temp[i] = 0;
				retval = atoi(temp);
				posmin = i + 1;
			} else if (!foundMinutes) {
				foundMinutes = true;
				strncpy(temp, &inbuf[posmin], i - 1 - posmin);
				temp[i - 1 - posmin] = 0;
				t2 = (double) atoi(temp);
				retval += t2 / 60.0;
				possec = i + 1;
			}
		} else if (inbuf[i] == '"') {
			foundSeconds = true;
			strncpy(temp, &inbuf[possec], i - 1 - posmin);
			temp[i - 1 - posmin] = 0;
			t2 = (double) atoi(temp);
			retval += t2 / 3600.0;
		}
	}

	return retval;
}

void CDtdiDlg::ParsePolygoneThtTxt(char inbuf[], pg_threat_event * thtev)
{
	int statnum = 0;
	int signum = 0;

	if (inbuf != NULL && strlen(inbuf) > 1) {
		signum = atoi(inbuf);
		statnum = atoi(&inbuf[4]);
		if (statnum == 3)
			thtev->thtstat = statnum;
		if (strstr(inbuf, "ON") != NULL) {
			thtev->isOn = true;
		}
		if (strstr(inbuf, "OFF") != NULL) {
			thtev->isOn = false;
		}
		if (strstr(inbuf, "BREAKLOCK") != NULL) {
			thtev->isBreakLock = true;
		} else {
			thtev->isBreakLock = false;
		}
	}
}

void CDtdiDlg::FillThreatParms()
{
	for (int i = 0; i < 100; i++) {
		strcpy(thtparms[i].NATOname, "None");
		thtparms[i].machnum = thtparms[i].maxalt = thtparms[i].maxrange = 0;
	}
	// SA-2BF
	strcpy(thtparms[1].NATOname, "Fan Song B");
	thtparms[1].machnum = 4.0f;
	thtparms[1].maxalt = 35000 * METERS_TO_FEET;
	thtparms[1].maxrange = 50000 * METERS_TO_FEET;
	// SA-2CE
	strcpy(thtparms[2].NATOname, "Fan Song CE");
	thtparms[2].machnum = 4.0f;
	thtparms[2].maxalt = 35000 * METERS_TO_FEET;
	thtparms[2].maxrange = 50000 * METERS_TO_FEET;
	// SA3
	strcpy(thtparms[3].NATOname, "Low Blow");
	thtparms[3].machnum = 3.0f;
	thtparms[3].maxalt = 25000 * METERS_TO_FEET;
	thtparms[3].maxrange = 25000 * METERS_TO_FEET;
	// SA3N
	strcpy(thtparms[4].NATOname, "Head Light");
	thtparms[4].machnum = 4.0f;
	thtparms[4].maxalt = 35000 * METERS_TO_FEET;
	thtparms[4].maxrange = 25000 * METERS_TO_FEET;
	// SA4
	strcpy(thtparms[5].NATOname, "Pat Hand");
	thtparms[5].machnum = 4.0f;
	thtparms[5].maxalt = 35000 * METERS_TO_FEET;
	thtparms[5].maxrange = 55000 * METERS_TO_FEET;
	// SA4N
	strcpy(thtparms[6].NATOname, "Pop Group");
	thtparms[6].machnum = 4.0f;
	thtparms[6].maxalt = 35000 * METERS_TO_FEET;
	thtparms[6].maxrange = 55000 * METERS_TO_FEET;
	// SA5
	strcpy(thtparms[7].NATOname, "Square Pair");
	thtparms[7].machnum = 5.0f;
	thtparms[7].maxalt = 30500 * METERS_TO_FEET;
	thtparms[7].maxrange = 250000 * METERS_TO_FEET;
	// SA6
	strcpy(thtparms[8].NATOname, "Straight Flush");
	thtparms[8].machnum = 2.8f;
	thtparms[8].maxalt = 12000 * METERS_TO_FEET;
	thtparms[8].maxrange = 24000 * METERS_TO_FEET;
	// SA7
	// SA8
	strcpy(thtparms[10].NATOname, "Land Roll");
	thtparms[10].machnum = 1.4f;
	thtparms[10].maxalt = 5500 * METERS_TO_FEET;
	thtparms[10].maxrange = 12000 * METERS_TO_FEET;
	// SA9
	strcpy(thtparms[11].NATOname, "SA9");
	// SA-10
	strcpy(thtparms[12].NATOname, "SA-10");
	// SA-11
	strcpy(thtparms[13].NATOname, "SA-11");
	// SA-12A
	strcpy(thtparms[14].NATOname, "SA-12A");
	// SA-12B
	strcpy(thtparms[15].NATOname, "SA-12B");
	// SA-13
	strcpy(thtparms[16].NATOname, "Dog Ear");
	// SA-14
	strcpy(thtparms[17].NATOname, "SA-14");
	// SA-16
	strcpy(thtparms[18].NATOname, "SA-16");
	// SA-18
	strcpy(thtparms[19].NATOname, "SA-18");
	// NIKE
	strcpy(thtparms[20].NATOname, "NIKE");
	// JAMMER
	strcpy(thtparms[21].NATOname, "SA-11");
	// STINGER
	strcpy(thtparms[22].NATOname, "SA-11");
	// IHAWKA
	strcpy(thtparms[23].NATOname, "Hawk");
	thtparms[23].machnum = 2.4f;
	thtparms[23].maxalt = 10000 * METERS_TO_FEET;
	thtparms[23].maxrange = 24000 * METERS_TO_FEET;
	// HAWKIA
	strcpy(thtparms[24].NATOname, "Hawk");
	thtparms[24].machnum = 3.0f;
	thtparms[24].maxalt = 10000 * METERS_TO_FEET;
	thtparms[24].maxrange = 24000 * METERS_TO_FEET;
	// HAWKIB
	strcpy(thtparms[25].NATOname, "Hawk");
	thtparms[25].machnum = 3.0f;
	thtparms[25].maxalt = 10000 * METERS_TO_FEET;
	thtparms[25].maxrange = 24000 * METERS_TO_FEET;
	// SA-19
	strcpy(thtparms[26].NATOname, "Hot Shot");

}

void CDtdiDlg::ParseThreatSignal(char inbuf[], pg_threat_event * thtev)
{
	char *pdest;
	int  result;

	if (inbuf != NULL && strlen(inbuf) > 1) {
		if ((pdest = strstr(inbuf, "-3")) != NULL) {
			result = pdest - inbuf;
			thtev->thtsig = atoi(&inbuf[result - 3]);
		}
	} else {
		thtev->thtsig = atoi(inbuf);
	}
}

BOOL CAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_Author = "Author: ";
	m_Author += AUTHOR;
	m_Author += " - ";
	m_Author += EMAIL;
	SetDlgItemText(IDC_APPNAME, APP_NAME);
	SetDlgItemText(IDC_VERSION, SW_VERSION);
	SetDlgItemText(IDC_COMPANY, COMPANY);
	SetDlgItemText(IDC_ADDRESS, ADDRESS);
	SetDlgItemText(IDC_CITY, CITY);
	SetDlgItemText(IDC_ZIPCODE, ZIPCODE);
	SetDlgItemText(IDC_PHONE, PHONE);
	SetDlgItemText(IDC_WEBSITE, WEBSITE);
	SetDlgItemText(IDC_AUTHOR, m_Author);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


