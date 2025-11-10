// ConvertACMI_IDDS.h: interface for the ConvertACMI_IDDS class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CONVERTACMI_IDDS_H__E917D85C_DA66_4168_AB23_334DA7E9EE80__INCLUDED_)
#define AFX_CONVERTACMI_IDDS_H__E917D85C_DA66_4168_AB23_334DA7E9EE80__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "write_IDDS.h"

class ConvertACMI_IDDS  
{
public:
	void trk(int);
	void trk_aid(int);
	int rec_compare(acmi_record&, acmi_record&, int, int);
	int GpsTime(ds_message4 *, unsigned int *);
	void DatFileProc();
	int WriteMessage15(char *, int&);
	int WriteMessage4(char *, int&);
	int WriteMessage3(char *, int&);
	int CreateMissionData(rpt_buffer&);
	bool OpenFiles(char *);
	void ProcessData(int, char *);
	void InitData();
	ConvertACMI_IDDS();
	virtual ~ConvertACMI_IDDS();

	double origin_lat;
	double origin_lon;
	double elm[3][3];
	double origin_ecef[3];
	double lat_rad;
	double lon_rad;
	int range_floor;
	int alt_met;
	int numpods;
	int ept_base;
	unsigned int ept_index;
	unsigned int rpt_index;
	short ept_offset;
	int bad_time[MAXAC];
	int start_time;
	int cur_time;
	bool not_end_of_datfile[MAXAC];
	ds_message4 * msg4;
	class ds_teq * _ds_teq;
	class write_IDDS * _write_idds;
	ofstream msnfile;
	ofstream rptfile;
	//ofstream teqfile;
	players player_data[MAXAC];
	wpnsim_database sim_db[MAXSIMS + 1];
	acmi_record dat[MAXAC];
	unsigned int current_record[MAXAC];
	unsigned int file_idx;
	bool notdone;

};

#endif // !defined(AFX_CONVERTACMI_IDDS_H__E917D85C_DA66_4168_AB23_334DA7E9EE80__INCLUDED_)
