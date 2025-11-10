// dtdi.h : main header file for the DTDI application
//

#if !defined(AFX_DTDI_H__8DE32D17_94B8_11D4_817A_0050046315EC__INCLUDED_)
#define AFX_DTDI_H__8DE32D17_94B8_11D4_817A_0050046315EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
extern int nvStartOfMission;
extern int nvEndOfMission;
extern ds_message4 gtStart;
extern ds_message4 gtEnd;
extern int nvStartOfMissionMinutes;
extern int nvEndOfMissionMinutes;
extern bool bvLongMission;
/////////////////////////////////////////////////////////////////////////////
// CDtdiApp:
// See dtdi.cpp for the implementation of this class
//

class CDtdiApp : public CWinApp
{
public:
	CDtdiApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDtdiApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDtdiApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DTDI_H__8DE32D17_94B8_11D4_817A_0050046315EC__INCLUDED_)
