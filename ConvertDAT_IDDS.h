// ConvertDAT_IDDS.h: interface for the ConvertDAT_IDDS class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CONVERTDAT_IDDS_H__C12FB70A_EB75_4169_BE0D_F20692C17BBC__INCLUDED_)
#define AFX_CONVERTDAT_IDDS_H__C12FB70A_EB75_4169_BE0D_F20692C17BBC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "write_IDDS.h"

class ConvertDAT_IDDS  
{
public:
	bool f5ss0(message_29_gen *, int);
	unsigned long gnptime(unsigned short gnp_time_in, unsigned short msg_time_in[]);
	unsigned long wpntime3(unsigned short time_in[]);
	void set_pos(unsigned short, long *, float);
	void set_pos(unsigned short, float *, float);
	// Correct for F16 wing twist
	void WingTwistCorrect(double w[], int idx);
	void InitMissionData();
	short Polygone2ACMI(int);
	bool ThreatLaunch(int, int);
	void TimeSearch();
	void WriteRICSothrFile();
	bool f16ss0b(message_29_f16_blk50_ss0*, int);
	void WriteRICS29File(message_29_pod *);
	void WriteRICSFile(message_17_pod *);
	void ThreatFileProc();
	void Msg29WpnProc();
	bool f16ss0(message_29_f16_blk50_ss0 *, int);
	bool f15ss0(message_29_f15_ss0 *, int);
	bool Msg29Proc(message_29_pod *, int);
	void DatFileProc();
	int CreateMissionData(rpt_buffer&);
	int rec_compare(unsigned short *, unsigned short *, int, int);
	void InitData();
	bool OpenFiles(char *, char *);
	void ProcessData(int, char *, char *);
	void trk(int);
	void trk_aid(int);
	ConvertDAT_IDDS();
	virtual ~ConvertDAT_IDDS();

	ds_message4 * msg4;
	class ds_teq * _ds_teq;
	class write_IDDS * _write_idds;
	class GenUtil * _genutil;
	class Wsisim * _wsisim;


	ofstream msnfile;
	ofstream rptfile;
	ofstream dat17file;
	ofstream dat18file;
	ofstream dat19file;
	ofstream dat20file;
	ofstream dat29file;

	double elm[3][3];
	double origin_ecef[3];
	double lat_rad;
	double lon_rad;
	int range_floor;
	int alt_met;
	int numpods;
	int numtgts;
	int numthts;
	int ept_base;
	unsigned int ept_index;
	unsigned int rpt_index;
	short ept_offset;
	bool notdone;
	int bad_time[MAXAC];
	int start_time;
	int cur_time;
	bool not_end_of_datfile[MAXAC];
	bool not_end_of_wpnfile[MAXAC];
	bool not_end_of_thtfile;
	bool wpn_data;
	bool bom_data;
	bool tht_data;
	unsigned int current_record[MAXAC];
	unsigned int file_idx;
	message_17_pod dat[MAXAC];
	message_29_pod m29dat[MAXAC];
	rpt_buffer rptbuf;
	char datfilename[160];
	char dat29filename[160];
	char dat18filename[160];
	char dat19filename[160];
	char dat20filename[160];
	unsigned int m_bytes17Processed;
	int nvEndTimeSeconds;
	bool ThtSimActv;
	bool MslActv;
	bool simall;
	bool simsome;
	bool simnone;

};

#endif // !defined(AFX_CONVERTDAT_IDDS_H__C12FB70A_EB75_4169_BE0D_F20692C17BBC__INCLUDED_)
