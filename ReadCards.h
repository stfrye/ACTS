// ReadCards.h: interface for the ReadCards class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_READCARDS_H__AD429277_A397_47A3_A34B_24E3978422EC__INCLUDED_)
#define AFX_READCARDS_H__AD429277_A397_47A3_A34B_24E3978422EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DataFileOps.h"
#include "GenUtil.h"

class ReadCards  
{
	typedef struct {
		unsigned int gps_time[2];
	} gpstime;

public:
	int time_compare(unsigned short *, unsigned short *);
	int time_compare2(unsigned int *, unsigned int *);
	DataFileOps df_ops;
	int time_compare_acmi(unsigned int *, unsigned int *);
	int UnloadACTS(ifstream&, ofstream&, ofstream&, ofstream&, int);
	int UnloadACMI(ifstream&, ofstream&);
	int UnloadCard(ifstream&, ofstream&, ofstream&, ofstream&, int);
	ReadCards();
	virtual ~ReadCards();

	class GenUtil * _genutil;
};

#endif // !defined(AFX_READCARDS_H__AD429277_A397_47A3_A34B_24E3978422EC__INCLUDED_)
