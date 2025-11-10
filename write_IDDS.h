// write_IDDS.h: interface for the write_IDDS class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WRITE_IDDS_H__0C729C6F_236B_4E04_974D_0BE9861504E6__INCLUDED_)
#define AFX_WRITE_IDDS_H__0C729C6F_236B_4E04_974D_0BE9861504E6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ConvertDAT_IDDS.h"
class ConvertDAT_IDDS;
class write_IDDS  
{
public:
	void SetParent(ConvertDAT_IDDS*);
	float htonf(float *, float *);
	int WriteMessage20(char *, int&, threat_players *);
	int WriteMessage15(char *, int&, players *, wpnsim_database *);
	int WriteMessage8(char *, int& bufptr);
	int WriteMessage24(char *, int&);
	int WriteMessage16(char *, int&, players *);
	int WriteMessage3(char *, int&, players *);
	void WriteRecordHeader(char *, ds_message4 *);
	int WriteMessage1(char *, int &);
	int WriteMessage4(char *, int&, ds_message4 *, int *);
	int WriteMessage6(char *, int&, int, players *);
	int WriteMessage13(char *, int&);
	int WriteAudio(char *, int &);
	int WriteEom(char *, int&);
	unsigned int VerticalParity(char *, int);
	write_IDDS();
	virtual ~write_IDDS();

	audio_data_header audhd[12];
	int lcp;
	char rtcsta[300];
	ConvertDAT_IDDS* m_pParent;
};

#endif // !defined(AFX_WRITE_IDDS_H__0C729C6F_236B_4E04_974D_0BE9861504E6__INCLUDED_)
