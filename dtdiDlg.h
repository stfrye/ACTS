// dtdiDlg.h : header file
//

#if !defined(AFX_DTDIDLG_H__8DE32D19_94B8_11D4_817A_0050046315EC__INCLUDED_)
#define AFX_DTDIDLG_H__8DE32D19_94B8_11D4_817A_0050046315EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ReadCards.h"
#include "polygone_types.h"
/////////////////////////////////////////////////////////////////////////////
// CDtdiDlg dialog

class CDtdiDlg : public CDialog
{
// Construction
public:
	void ParseThreatSignal(char *, pg_threat_event *);
	void FillThreatParms();
	void ParsePolygoneThtTxt(char *, pg_threat_event *);
	double ParseLatLon(char *);
	void CreateThreatMissionData();
	void CreateThreatDataFile(fstream& );
	short PolygoneToACMI(int, unsigned short *);
	void CreateThreatMissionData(fstream&);
	void CreateFile(int);
	int ParseInt(char *);
	float ParseFloat(char *);
	void ParseText(char *, char *);
	void ReadConfig();
	bool CreateMissionData(int, char *, char *);
	void ClearDTD(int);
	void Unload(int);
	bool CheckSlots(bool *);
	void InfoDialog(char *message);
	void ErrorDialog(char *message);
	CDtdiDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDtdiDlg)
	enum { IDD = IDD_DTDI_DIALOG };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDtdiDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation

public:
	int slots[4];
	CListBox * pList[4];
	pg_header ftimes;
	pg_threat_id pg_thtdat[MAXTHT];
	int temp_file_num;
	bool slots_loaded[MAXSLOTS];
	bool file_selected;
	bool no_mission_file;
	bool useMissionData;
	bool isURITS;
	fstream msnfile;
	ifstream infile_msn[MAXAC];
	ReadCards _readcards;
	char range_name[50];
	float LAT;
	float LON;
	float ALT;
	int range_id;
	int firstmissionfile;
	bool useMSNFILE;
	bool unloadALLDATA;
	threat_mission_data thtdat[MAXTHT];

	typedef struct SlotInfo {
		int acnum;
		bool dtdpresent;
		bool dtdloaded;
		bool dtdcleared;
		bool filepresent;
	} slotinfo;

	slotinfo slotwin[4];

protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CDtdiDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnUnload1();
	afx_msg void OnClear1();
	afx_msg void OnUnload2();
	afx_msg void OnClear2();
	afx_msg void OnUnload3();
	afx_msg void OnClear3();
	afx_msg void OnUnload4();
	afx_msg void OnClear4();
	afx_msg void OnClearAllSlots();
	afx_msg void OnUnloadAllSlots();
	afx_msg void OnRefresh();
	afx_msg void OnMergeFiles();
	afx_msg void OnDestroy();
	afx_msg void OnOptions();
	afx_msg void OnCreate1();
	afx_msg void OnCreate2();
	afx_msg void OnCreate3();
	afx_msg void OnCreate4();
	afx_msg void OnUnloadPolygone();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	// Flag indicating that Clear All was selected
	bool ClearAll;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DTDIDLG_H__8DE32D19_94B8_11D4_817A_0050046315EC__INCLUDED_)
