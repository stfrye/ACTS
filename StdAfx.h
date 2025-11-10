// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__8DE32D1B_94B8_11D4_817A_0050046315EC__INCLUDED_)
#define AFX_STDAFX_H__8DE32D1B_94B8_11D4_817A_0050046315EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef WINVER				// Allow use of features specific to Windows 95 and Windows NT 4 or later.
#define WINVER 0x0400		// Change this to the appropriate value to target Windows 98 and Windows 2000 or later.
#endif

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <fstream.h>
#include "parms.h"
#include "msgtypes.h"
#include "typenums.h"
#include "m29types.h"
#include "f10types.h"
#include "ds_types.h"
#include "ds_teq.h"
#include "ds_rpt.h"
#include "mission_data.h"
#include "shmem.h"
#include "wparms.h"
#include "sw_vers.h"
#include "globals.h"
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
#endif // !defined(AFX_STDAFX_H__8DE32D1B_94B8_11D4_817A_0050046315EC__INCLUDED_)
