// DataFileOps.h: interface for the DataFileOps class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATAFILEOPS_H__B7E8ABE9_B88F_11D4_8CE0_E09854C10000__INCLUDED_)
#define AFX_DATAFILEOPS_H__B7E8ABE9_B88F_11D4_8CE0_E09854C10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <fstream>
#include "parms.h"
#include "msgtypes.h"
#include "ds_types.h"

class DataFileOps  
{
public:
	bool getNextMsg29(ifstream&, unsigned short *, ofstream&);
	bool getNextMsg(ifstream&, unsigned short *, int, ofstream&, int *);

	typedef struct {
		unsigned short gpstime[4];
	} TimeHistory;

	int getPodId(ifstream&);
	bool GetRecord(acmi_record *, ifstream&);
	void GetRecord();
	int getDataFormat(ifstream&);
	bool isMode6(message_17_pod *);
	bool CheckSum(unsigned short *, int);
	bool getMsg29(ifstream&, message_29_pod *, message_29_missile *, message_29_bomb *, ofstream&);
	bool getNextMsg17(ifstream&, message_17_pod *, message_18_pod *, message_19_pod *, 
		message_29_pod *, message_29_missile *, message_29_bomb *, int, ofstream&);
	bool getSync(ifstream&);
	static bool previous_sync;
	static bool end_of_data;
	static bool mode6;
	static int bad_checksums;
	TimeHistory timHist[4];
	static bool f_Mode6;
	static bool write18;
	static bool write19;
	static bool write20;

	DataFileOps();
	virtual ~DataFileOps();

};


#endif // !defined(AFX_DATAFILEOPS_H__B7E8ABE9_B88F_11D4_8CE0_E09854C10000__INCLUDED_)
