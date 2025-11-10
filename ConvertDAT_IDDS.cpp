// ConvertDAT_IDDS.cpp: implementation of the ConvertDAT_IDDS class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "ConvertDAT_IDDS.h"
#include "Eceflib.h"
#include "GenUtil.h"
#include "polygone_types.h"
#include "dlp_msg_types.h"
#include "AfxSock.h"
#include "ProgressBar.h"
#include "Wsisim.h"
#include "ConvertDAT_IDDS.h"
#include "CommonFunctions.h"
#include "initdata.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

char **wpntypes = new char *[256];
short wpnnum[256];
char **playertypes = new char *[256];
#ifdef _POLYGONE
char **threatTypes = new char *[64];
#endif
bool showthreat[64];
bool showplayer[256];
bool showwpn[256];

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ConvertDAT_IDDS::ConvertDAT_IDDS()
{
	wpn_data = bom_data = tht_data = ThtSimActv = MslActv = false;
	_ds_teq = new ds_teq;
	msg4 = new ds_message4;
	_write_idds = new write_IDDS;
	_genutil = new GenUtil;
	_wsisim = new Wsisim;
}

ConvertDAT_IDDS::~ConvertDAT_IDDS()
{
	delete _ds_teq;
	delete msg4;
	delete _write_idds;
	delete _genutil;
	delete _wsisim;
}

void ConvertDAT_IDDS::ProcessData(int numfiles, char outfilename[], char outdatname[])
{
	rpt_buffer rptbuf2;
	mission_data_header msnhd; 
	char temp[5];
	int bufptr;
	int rpt_bytes;
	int i;
	short numwords;
	int msnhd_bufptr;
	int m_ProgressPosition = 0;
	int m_LastProgressPosition = 0;
	streampos pos1;
	ProgressBar * pBar = new ProgressBar();
	
	pBar->Create();
	pBar->ShowWindow(SW_SHOW);

	memset(&rptbuf, 0, sizeof(rptbuf));
	memset(&rptbuf2, 0, sizeof(rptbuf2));
	m_bytes17Processed = 0;
	// Open data files
	if (ConvertDAT_IDDS::OpenFiles(outfilename, outdatname)) {
		ConvertDAT_IDDS::InitData();
		if (gf_RICSformat) {
			ConvertDAT_IDDS::WriteRICSothrFile();
		}
		if (bvLongMission) {
			ConvertDAT_IDDS::TimeSearch();
			nvEndTimeSeconds = nvEndOfMissionMinutes * 60;
		}

		teq_head_data cup;
		cup.mode = 1;
		cup.msn_num = 1;
		cup.time.hrs = msg4->hrs;
		cup.time.min = msg4->min;
		cup.time.sec = msg4->sec;
		cup.time.hunsec = msg4->hunsec;
	
		teq_data event;
		event.event = _ds_teq->Ccs_Coms_Up;
		_ds_teq->Add_Event(&cup, &event);
		rptbuf.ept[ept_index++] = ept_base + rpt_index;
		// Create mission data message	
		rptbuf.rpt_data[rpt_index].offset = ConvertDAT_IDDS::CreateMissionData(rptbuf);
		char *record_buffer = new char[1468 + 952*numpods + 360*MAXSIMS + 400*numthts];
		for (int j = 0; j < MAXSIMS; j++) {
			sim_db[j].stat = SLOT_EMPTY;
		}

		notdone = true;
		do {
			bufptr = 12;
			rpt_bytes = 12;
			for (i = 0; i < 10; i++) {
				numwords = 0;
				msnhd_bufptr = bufptr;
				bufptr += 4;
				numwords += _write_idds->WriteMessage4(&record_buffer[bufptr], bufptr, msg4, &cur_time);
				ConvertDAT_IDDS::DatFileProc();
				numwords += _write_idds->WriteMessage3(&record_buffer[bufptr], bufptr, player_data);
				//if (bom_data)
				//	numwords += _write_idds->WriteMessage16(&record_buffer[bufptr], bufptr, player_data);
				if (tht_data)
					numwords += _write_idds->WriteMessage20(&record_buffer[bufptr], bufptr, threat_player_data);
				if (ThtSimActv || MslActv) {
					_wsisim->WpnProc(&ThtSimActv);
					MslActv = ThtSimActv;
					wpn_data = true;
				}
				if (wpn_data) {
					numwords += _write_idds->WriteMessage15(&record_buffer[bufptr], bufptr, player_data, sim_db);
					wpn_data = false;
				}
				numwords += _write_idds->WriteMessage13(&record_buffer[bufptr], bufptr);
				numwords += _write_idds->WriteEom(&record_buffer[bufptr], bufptr);
				msnhd.words = htons(numwords);
				numwords += _write_idds->WriteAudio(&record_buffer[bufptr], bufptr);
				msnhd.event_data = 0;
				msnhd.spare = 0;
				memcpy(&record_buffer[msnhd_bufptr], &msnhd, 4);
				rpt_bytes += (numwords*4 + 4);
				if (i == 0)
					_write_idds->WriteRecordHeader(record_buffer, msg4);
			}
					
			pos1 = msnfile.tellp();
			msnfile.write(record_buffer, rpt_bytes);
			rptbuf.rpt_data[rpt_index].record_length = rpt_bytes;
			rptbuf.rpt_data[rpt_index].offset = pos1;
			if (rpt_index >= MAX_RPT_SIZE - 1) {
				//Wprint("rptindex to big");
			} else {
				rpt_index++;
			}		
			if (rpt_bytes >= 1460 + 952*numpods + 360*MAXSIMS) {
				printf("rpt_bytes = %d\n", rpt_bytes);
			}	
		
			m_ProgressPosition = (m_bytes17Processed)/g_TotalBytesToMerge + 1;
			if (m_ProgressPosition > 99 || m_ProgressPosition < 0) m_ProgressPosition = 99;
			if (m_ProgressPosition > m_LastProgressPosition) {
				m_LastProgressPosition = m_ProgressPosition;
				if (m_ProgressPosition < 0) {
					m_ProgressPosition = 99;
				}
				pBar->m_progress1.SetPos(m_ProgressPosition);
				itoa(m_ProgressPosition, temp, 10);
				strcat(temp, "%");
				pBar->SetDlgItemText(IDC_ProgressPercent, temp);
				pBar->UpdateWindow();
			}
		} while (notdone);
		pBar->m_progress1.SetPos(100);
		pBar->SetDlgItemText(IDC_ProgressPercent, "Completed");
		pBar->UpdateWindow();
		rptbuf.current_rpt = rpt_index;
		rptbuf.current_ept = ept_index;
		strncpy(rptbuf.date, msndat.mission_date, 8);
		strcpy(rptbuf.name, msndat.msnnam);

		rptbuf2.current_rpt = htonl(rptbuf.current_rpt);
		rptbuf2.current_ept = htonl(rptbuf.current_ept);
		for (i = 0; i < MAX_EPT_SIZE; i++) {
			rptbuf2.ept[i] = htons(rptbuf.ept[i]);
		}
		for (i = 0; i < MAX_RPT_SIZE; i++) {
			rptbuf2.rpt_data[i].offset = htonl(rptbuf.rpt_data[i].offset);
			rptbuf2.rpt_data[i].record_length = htonl(rptbuf.rpt_data[i].record_length);
		}

		strncpy(rptbuf2.date, msndat.mission_date, 8);
		strcpy(rptbuf2.name, msndat.msnnam);
		
		rptfile.write((char *) &rptbuf2, Max_Rpt_File);
		if (rptfile.fail()) {
			//theErrorDialog->postAndWait("Error writing RPT data file.");
		}
		if (_ds_teq->Write_File()) {
			//theErrorDialog->postAndWait("Error writing TEQ data file.");
		}
		
		Sleep(1000);
		// Free memory
		delete[] record_buffer;
		delete pBar;
		for (i = 0; i < 256; i++) {
			delete wpntypes[i];
			delete playertypes[i];
		}
/*		for (i = 0; i < 64; i++) {
			delete threatTypes[i];
		}*/

		delete[] wpntypes;
		delete[] playertypes;
		//delete[] threatTypes;

		//ConvertDAT_IDDS::DeleteBuffers();
	}

	// Close data files
	for (i = 0; i < numpods; i++)
		infile[i].close();
	rptfile.close();
	msnfile.close();
	_ds_teq->Close_File();

}

bool ConvertDAT_IDDS::OpenFiles(char filename[], char datname[])
{
	char file_to_open[80];
	bool no_file_err = true;

	strcpy(file_to_open, filename);
	strcat(file_to_open, "msn50");
	msnfile.open(file_to_open, ios::out | ios::trunc | ios::binary);
	if (rptfile.fail()) {
		//theErrorDialog->postAndWait("Error opening RPT data file.");
		no_file_err = false; 
	}
	strcpy(file_to_open, filename);
	strcat(file_to_open, "rpt");
	rptfile.open(file_to_open, ios::out | ios :: trunc | ios::binary);
	if (rptfile.fail()) {
		//theErrorDialog->postAndWait("Error opening RPT data file.");
		no_file_err = false; 
	}
	strcpy(file_to_open, filename);
	strcat(file_to_open, "teq");
	//teqfile.open(file_to_open, ios::out | ios::trunc | ios::binary);
	if (_ds_teq->Open_File(file_to_open)) {
		//theErrorDialog->postAndWait("Error opening TEQ data file.");
		no_file_err = false; 
	}

	if (gf_RICSformat) {
		strcpy(file_to_open, DATA_DIR);
		strcat(file_to_open, datname);
		strcat(file_to_open, "rics17");
		strcpy(datfilename, file_to_open);
		dat17file.open(file_to_open, ios::out | ios :: trunc | ios::binary);
		if (dat17file.fail()) {
			//theErrorDialog->postAndWait("Error opening RPT data file.");
			no_file_err = false; 
		}
		strcpy(file_to_open, DATA_DIR);
		strcat(file_to_open, datname);
		strcat(file_to_open, "ricsothr");
		strcpy(dat18filename, file_to_open);
		dat18file.open(file_to_open, ios::out | ios :: trunc | ios::binary);
		if (dat18file.fail()) {
			//theErrorDialog->postAndWait("Error opening RPT data file.");
			no_file_err = false; 
		}
		/*strcpy(file_to_open, DATA_DIR);
		strcat(file_to_open, datname);
		strcat(file_to_open, "rics19");
		strcpy(dat19filename, file_to_open);
		dat19file.open(file_to_open, ios::out | ios :: trunc | ios::binary);
		if (dat19file.fail()) {
			no_file_err = false; 
		}
		strcpy(file_to_open, DATA_DIR);
		strcat(file_to_open, datname);
		strcat(file_to_open, "rics20");
		strcpy(dat20filename, file_to_open);
		dat20file.open(file_to_open, ios::out | ios :: trunc | ios::binary);
		if (dat20file.fail()) {
			no_file_err = false; 
		}*/
		strcpy(file_to_open, DATA_DIR);
		strcat(file_to_open, datname);
		strcat(file_to_open, "rics29");
		strcpy(dat29filename, file_to_open);
		dat29file.open(file_to_open, ios::out | ios :: trunc | ios::binary);
		if (dat29file.fail()) {
			//theErrorDialog->postAndWait("Error opening RPT data file.");
			no_file_err = false; 
		}
	}

	return no_file_err;
}

void ConvertDAT_IDDS::InitData()
{
	Eceflib * _eceflib = new Eceflib;
	int i;
	message_17_pod dat[MAXAC];
	bool abort = false;
	int count;
	CommonFunctions * _cmf = new CommonFunctions;

	_write_idds->SetParent(this);
	lat_rad = (msndat.range_ctr_lat /180)*PI;
	lon_rad = (msndat.range_ctr_long /180)*PI;
	range_floor = msndat.range_ctr_alt;
	alt_met = (int)(range_floor * FEET_TO_METERS);
	_eceflib->ecef_ltp_matrix(lat_rad, lon_rad, elm);
	_eceflib->geo_ecef_convert(lat_rad, lon_rad, range_floor, origin_ecef);
	bool found_time = false;
	delete _eceflib;
	for (i = 0; i < 256; i++) {
		wpntypes[i] = new char[20];
		strcpy(wpntypes[i], WeaponTypes[i]);
		showwpn[i] = false;
		playertypes[i] = new char[20];
		strcpy(playertypes[i], AirCraftTypes[i]);
		showplayer[i] = false;
		if (strncmp(playertypes[i], "SPARE", 5) != 0)
			showplayer[i] = true;

	}

#ifdef _SIMBLD
	_cmf->InitSimBuilder();
	delete _cmf;
#endif
	//wpn_shmem.simset.hfloor = range_floor;
	//wpn_shmem.simset.tnhlng = tan(lon_rad/2);
	//wpn_shmem.simset.tnhlat = tan(lat_rad/2);

	
	for (i = 0; i < MAXSIMS; i++) {
		sim_db[i].stat = SLOT_EMPTY;
	}
		
	for (i = 0; i < MAXAC; i++) {
		memset(&player_data[i].mdm.spare1, 0, 88);
		memset(&player_data[i].partdat.misn_id, 0, PARTICIPANT_DATA_SIZE);
		player_data[i].mdm.itrace = 101;
		player_data[i].mdm.pos[0] = 999999;
		player_data[i].mdm.pos[1] = 999999;
		player_data[i].mdm.pos[2] = 0;
		player_data[i].mdm.acc = 10;
		not_end_of_datfile[i] = false;
		player_data[i].rebirth.time_interval = 5;
	}
	numtgts = msndat.number_of_tgt;
	numthts = msndat.number_of_tht;
	numpods = msndat.number_of_ac;
	for (i = 0; i < numpods; i++) {
		player_data[i].live = true;
		player_data[i].partdat.misn_id = msndat.acdata[i].id[0];
		player_data[i].partdat.color = (unsigned char) msndat.acdata[i].color;
		player_data[i].partdat.acnum = i + 1;
		player_data[i].partdat.actype = (unsigned char) msndat.acdata[i].actype;
		player_data[i].partdat.pod_id = (unsigned short) msndat.acdata[i].podid;
		player_data[i].partdat.ew_desig = (char) msndat.acdata[i].ewdesig;
//		player_data[i].partdat.aii_desig = msndat.acdata[i].aii;
		player_data[i].partdat.msn_code = (char) msndat.acdata[i].color;
		player_data[i].partdat.logical_player = atoi(&msndat.acdata[i].id[1]);
		strcpy(player_data[i].partdat.tail_no, "        ");
		//strcpy(player_data[i].partdat.tail_no, "        ");
		//strcpy(tn, msndat.acdata[i].tailnum);
		//tn[9] = 0;		
		//strcpy(&player_data[i].partdat.tail_no[8 - strlen(tn)], tn);*/
		strcpy(player_data[i].partdat.call_sign, msndat.acdata[i].callsign);
		strcpy(player_data[i].partdat.pilot_name, msndat.acdata[i].pilot);
		player_data[i].partdat.g_limit = msndat.acdata[i].g_limit;
		player_data[i].partdat.aoa_limit = msndat.acdata[i].aoa_limit;
		player_data[i].partdat.ias_limit = msndat.acdata[i].ias_limit;
		//player_data[i].partdat.pod_type = (char) msndat.acdata[i].spcm = 0;
		player_data[i].partdat.ac_grp = 0; //255;
		player_data[i].partdat.descent_limit = msndat.acdata[i].descent_limit;
		for (int j = 0; j < 4; j++){
			player_data[i].partdat.wpn_load[j] = (short) msndat.acdata[i].qty[j];
			player_data[i].partdat.wpn_type[j] = (short) msndat.acdata[i].wpntype[j];
		}
		// Rebirth parameters - turned off until implemented in MPI
		player_data[i].rebirth.criteria_flag = 0;
		player_data[i].rebirth.direction = 0;

		player_data[i].partdat.spare1 = 0x00010102;
		player_data[i].partdat.spare2 = 0x00000019;
		not_end_of_datfile[i] = true;
		not_end_of_wpnfile[i] = true;
	}
	memset(threat_player_data, 0, sizeof (threat_player_data));
	for (i = 0; i < numthts; i++) {
		//threat_player_data[i].thtpartdat.id = msndat.thtdata[i].id;
		threat_player_data[i].thtpartdat.csnum = msndat.thtdata[i].csnum;
		threat_player_data[i].thtpartdat.lethal_range = msndat.thtdata[i].lethal_range;
		threat_player_data[i].thtpartdat.logtht = msndat.thtdata[i].logtht;
		threat_player_data[i].thtpartdat.msn_id = msndat.thtdata[i].msn_id;
		threat_player_data[i].thtpartdat.numgunners = msndat.thtdata[i].numgunners;
		threat_player_data[i].thtpartdat.sitenum = msndat.thtdata[i].sitenum;
		threat_player_data[i].thtpartdat.thtcolor = msndat.thtdata[i].thtcolor;
		threat_player_data[i].thtpartdat.thtnum = msndat.thtdata[i].thtnum;
		threat_player_data[i].thtpartdat.thttype = msndat.thtdata[i].thttype;
		threat_player_data[i].thtpartdat.trait = msndat.thtdata[i].trait;
		threat_player_data[i].thtpartdat.wpnload = msndat.thtdata[i].wpnload;
		threat_player_data[i].thtpartdat.xpos = msndat.thtdata[i].xpos;
		threat_player_data[i].thtpartdat.ypos = msndat.thtdata[i].ypos;
		threat_player_data[i].thtpartdat.zpos = msndat.thtdata[i].zpos;
		strcpy(threat_player_data[i].thtpartdat.thtcallsign, msndat.thtdata[i].thtcallsign);
		threat_player_data[i].live = true;
	}
	
	//num_missions = 1 + msn2 + msn3;
	
	ept_base = 0x4000;
	ept_index = 0;
	rpt_index = 0;
	ept_offset = 1;
	
	file_idx = 0;
	//sim_active = False;
	for (i = 0; i < numpods; i++) {
			infile[i].seekg(0);
	}
	count = 0;
	abort = false;
	do {
		for (i = 0; i < numpods; i++) {
			if (not_end_of_datfile[i]) {
				infile[i].read((char *) &dat[i], sizeof (message_17_pod));
				if (foundMessage29[i]) {
					infile[i].read((char *) &m29dat[i], sizeof (message_29_pod));
				}
				if (infile[i].fail()) {
					not_end_of_datfile[i] = false;
					count++;
					dat[i].gps_time[0] = dat[i].gps_time[1] = dat[i].gps_time[2] = dat[i].gps_time[3] = 0;
				} else {
					file_idx = ConvertDAT_IDDS::rec_compare(&dat[file_idx].gps_time[0], &dat[i].gps_time[0], file_idx, i);
				}
			} else {
				if (count == numpods) {
					abort = true;
				}
			}
		}
		start_time = _genutil->GpsTime(msg4, &dat[file_idx].gps_time[0]);
		if (start_time > 360000 && start_time < 60480000) {
			found_time = true;
		}
	} while (! found_time && !abort);	
	cur_time = start_time - 10;
	not_end_of_thtfile = read_polygone_threat_file;
	for (i = 0; i < numthts; i++) {
		threat_player_data[i].thtdm.t_id = i + 101;
	}

}

int ConvertDAT_IDDS::rec_compare(unsigned short cur_time[], unsigned short test_time[], int idx, int testidx)
{
	int newidx = idx;
	unsigned int tm1[2];
	unsigned int tm2[2];

    tm1[0] = ((unsigned long) cur_time[0] * 0x10000) | cur_time[1];
    tm1[1] = ((unsigned long) cur_time[2] * 0x10000) | cur_time[3];
    tm2[0] = ((unsigned long) test_time[0] * 0x10000) | test_time[1];
    tm2[1] = ((unsigned long) test_time[2] * 0x10000) | test_time[3];

	if ((tm2[0]*100 +  tm2[1]/ 21474836.48)
		> ( tm1[0]*100 +  tm1[1]/ 21474836.48)) {
		newidx = testidx;	
	}

	return newidx;
}

int ConvertDAT_IDDS::CreateMissionData(rpt_buffer& rptbuf)
{
	int bufptr = 16;
	int numwords;
	int rpt_bytes = 0;
	int msnhd_bufptr;
	record_header rechd;
	mission_data_header msnhd; 
	streampos pos1;


	char *record_buffer = new char[1468 + 952*numpods + 360*MAXSIMS + 400*numthts];

	memset(record_buffer, 0, 1468 + 952*numpods + 360*MAXSIMS + 400*numthts);
	
	numwords = 0;
	numwords += _write_idds->WriteMessage4(&record_buffer[bufptr], bufptr, msg4, &cur_time);
	//numwords += ConvertDAT_IDDS::WriteMessage3(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteMessage1(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteMessage6(&record_buffer[bufptr], bufptr, numpods, player_data);
	if (msndat.number_of_tht > 0)
		numwords += _write_idds->WriteMessage8(&record_buffer[bufptr], bufptr);
	if (msndat.number_of_tgt > 0)
		numwords += _write_idds->WriteMessage24(&record_buffer[bufptr], bufptr);
	//numwords += ConvertDAT_IDDS::WriteMessage13(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteEom(&record_buffer[bufptr], bufptr);
	msnhd.words = htons(numwords);
	numwords += _write_idds->WriteAudio(&record_buffer[bufptr], bufptr);
	msnhd.event_data = 0x20;
	msnhd.spare = 0;
	memcpy(&record_buffer[12], &msnhd, 4);
	rpt_bytes = numwords*4 + 16;
	rechd.event_header_byte = 0;	
	rechd.engage_header_byte = 0;	
	rechd.msn_dta_header_byte = 1;	
	rechd.msn_id_header_byte = 1;	
	rechd.comm_header_byte = 0;	
	rechd.tape_blck_header_byte = 0;	
	rechd.usr_evnt_header_byte2 = 0;	
	rechd.usr_evnt_header_byte1 = 0;	
	rechd.hour_header_byte = msg4->hrs;	
	rechd.min_header_byte = msg4->min;	
	rechd.sec_header_byte = msg4->sec;	
	rechd.hsec_header_byte = msg4->hunsec;	

	memcpy(record_buffer, &rechd, 12);
	for (int i = 1; i < 10; i++) {
		numwords = 0;
		msnhd_bufptr = bufptr;
		bufptr += 4;
		numwords += _write_idds->WriteMessage4(&record_buffer[bufptr], bufptr, msg4, &cur_time);
		ConvertDAT_IDDS::DatFileProc();
		if (i == 2) {
			numwords += _write_idds->WriteMessage1(&record_buffer[bufptr], bufptr);
			numwords += _write_idds->WriteMessage6(&record_buffer[bufptr], bufptr, numpods, player_data);
			if (msndat.number_of_tht > 0)
				numwords += _write_idds->WriteMessage8(&record_buffer[bufptr], bufptr);
			if (msndat.number_of_tgt > 0)
				numwords += _write_idds->WriteMessage24(&record_buffer[bufptr], bufptr);
		} else {
			numwords += _write_idds->WriteMessage3(&record_buffer[bufptr], bufptr, player_data);
			numwords += _write_idds->WriteMessage13(&record_buffer[bufptr], bufptr);
		}
		numwords += _write_idds->WriteEom(&record_buffer[bufptr], bufptr);
		msnhd.words = htons(numwords);
		numwords += _write_idds->WriteAudio(&record_buffer[bufptr], bufptr);
		msnhd.event_data = 0;
		msnhd.spare = 0;
		memcpy(&record_buffer[msnhd_bufptr], &msnhd, 4);
		rpt_bytes += (numwords*4 + 4);
	}

	pos1 = msnfile.tellp();
	msnfile.write(record_buffer, rpt_bytes);
	rptbuf.rpt_data[rpt_index].record_length = rpt_bytes;
	rptbuf.rpt_data[rpt_index].offset = pos1;
	delete[] record_buffer;
	rpt_index++;

	
	return bufptr;

}

void ConvertDAT_IDDS::DatFileProc()
{
	int cur_gps = 0;
	int i;
	float tas;
	ds_message4 gt;
	int j;
	bool new_data[MAXAC];
	streampos dat_rec;
	message_17_pod dattmp;
	message_29_pod2 dat29tmp;
	bool not_done_here;
	int nvGpsSeconds;
	int nvTotalFilePos;
	unsigned short msghd;
	header2 * tmp;
	bool msg17 = false;
	bool msg29 = false;

	notdone = false;	
	nvTotalFilePos = 0;
	tmp = (header2 *) &msghd;
	for (i = 0; i < numpods; i++) {
		new_data[i] = false;
		if (not_end_of_datfile[i]) {
			notdone = true;
			not_done_here = true;
			cur_gps = 0;
			do {
				dat_rec = infile[i].tellg();
				infile[i].read((char *) &msghd, 2);
				infile[i].read((char *) &msghd, 2);
				if ((msghd & 0x0ff0) == 0x0110) {
					infile[i].read((char *) &dattmp.gps_time[0], sizeof (message_17_pod) - 4);
					msg17 = true;
					msg29 = false;
					cur_gps = _genutil->GpsTime(&gt, &dattmp.gps_time[0]);
				} else if ((msghd & 0x0ff0) == 0x01d0) {
					infile[i].read((char *) &dat29tmp.msghd.ac_type, sizeof (message_29_pod) - 4);
					msg17 = false;
					msg29 = true;
				}

				if (infile[i].fail()) {
					not_end_of_datfile[i] = false;
				}
				if (bvLongMission) {
					nvGpsSeconds = gt.hrs * 3600 + gt.min * 60 + gt.sec;
					if (nvGpsSeconds >= nvEndTimeSeconds) {
						not_done_here = not_end_of_datfile[i] = false;
					}
				}
				//this_time = cur_gps - start_time;
   			if (cur_gps > cur_time) {
					infile[i].seekg(dat_rec);
					nvTotalFilePos += dat_rec;
					not_done_here = false;
				} else {
					if (msg17) {
						new_data[i] = true;
						memcpy(&dat[i], &dattmp, sizeof (message_17_pod));
					}
					if (msg29) {
						memcpy(&m29dat[i], &dat29tmp, sizeof (message_29_pod));
						MslActv = MslActv || ConvertDAT_IDDS::Msg29Proc((message_29_pod *) &dat29tmp, i);
					}
				}
			} while (not_done_here && not_end_of_datfile[i]);
		}
	}		

	m_bytes17Processed = nvTotalFilePos;
	for (i = 0; i < numpods; i++) {
		player_data[i].mdm.acnum = i + 1;
		player_data[i].mdm.stat_bits = 0;
		//player_data[i].mdm.haz_bits = 0;
		player_data[i].mdm.acmi_int = 0;
		player_data[i].mdm.lgb_desig = 0;
		for (j = 0; j < 4; j++){
			player_data[i].mdm.inv[j] = player_data[i].partdat.wpn_load[j];
		}
		
		if (!new_data[i]) {
			if (bad_time[i] > 100 || player_data[i].mdm.itrace == 101) {
				player_data[i].mdm.itrace = 101;
				player_data[i].mdm.pos[0] = 999999;
				player_data[i].mdm.pos[1] = 999999;
				player_data[i].mdm.pos[2] = 0;
				player_data[i].mdm.x_vel = 0;
				player_data[i].mdm.y_vel = 0;
				player_data[i].mdm.z_vel = 0;
				player_data[i].mdm.acc = 10;

			} else {	
				ConvertDAT_IDDS::trk_aid(i);
				bad_time[i]++;
				player_data[i].mdm.itrace = 19;
			}	
		} else {
			bad_time[i] = 0;
			player_data[i].mdm.itrace = 0;
			_genutil->GpsXyz(&player_data[i].mdm.pos[0], &dat[i].x_pos_ecef[0], origin_ecef, &elm[0][0]);
			player_data[i].mdm.heading = (float) dat[i].heading_ecef/64.0f;
			if (player_data[i].mdm.heading < 0)
				player_data[i].mdm.heading = 360 + player_data[i].mdm.heading;
			player_data[i].mdm.pitch = dat[i].pitch_ecef/64.0f;
			player_data[i].mdm.roll = dat[i].roll_ecef/64.0f;
			_genutil->GpsVel(&player_data[i].mdm.x_vel, &dat[i].x_vel_ecef[0], &elm[0][0]);
			tas = (float) _genutil->GpsTas(&player_data[i].mdm.x_vel);
			player_data[i].mdm.true_airspeed = (short) ((tas * (3600.0 / 6015.0)) + .5);
			_genutil->GpsAcc(&player_data[i].x_acc, &dat[i].x_acc_ecef, &elm[0][0]);
			player_data[i].heading_rate = (short) (dat[i].fwd_attitude_rate/32);
			player_data[i].roll_rate = (short) (dat[i].rt_attitude_rate/32.0f);
			player_data[i].pitch_rate = (short) (dat[i].dwn_attitude_rate/32.0f);
			//player_data[i].time_stamp_hsec = dsgpstime2(dat[i].gps_time);
			ConvertDAT_IDDS::trk(i);
			player_data[i].this_pod = dat[i].receiver_id;
			if (gf_RICSformat) {
				ConvertDAT_IDDS::WriteRICSFile(&dat[i]);
				ConvertDAT_IDDS::WriteRICS29File(&m29dat[i]);
			}
			
		}
	}
	if (resimAll) {

	} else {
		ConvertDAT_IDDS::Msg29WpnProc();
	}
	ConvertDAT_IDDS::ThreatFileProc();

}

bool ConvertDAT_IDDS::Msg29Proc(message_29_pod *m29, int idx)
{
	bool isData = false;
	short msg29_part_type;
	bool wpnfired = false;
	bool do_resim = false;

	if (resimAll) {
		do_resim = true;
	}

    msg29_part_type = m29->msghd.ac_type;
    if (m29->msghd.sub_slot_num == 0) {

        switch (msg29_part_type) {
		case F5:
			wpnfired = ConvertDAT_IDDS::f5ss0((message_29_gen *) &m29->msghd.sync, idx);
            case F15PLAIN:
                wpnfired = ConvertDAT_IDDS::f15ss0((message_29_f15_ss0 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3M:
                wpnfired = ConvertDAT_IDDS::f15ss0((message_29_f15_ss0 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3MPLUS:
                wpnfired = ConvertDAT_IDDS::f15ss0((message_29_f15_ss0 *) &m29->msghd.sync, idx);
                break;
            case F16BLOCK15:
                wpnfired = ConvertDAT_IDDS::f16ss0b((message_29_f16_blk50_ss0 *) &m29->msghd.sync, idx);
                break;
            case F16Z1:
                wpnfired = ConvertDAT_IDDS::f16ss0b((message_29_f16_blk50_ss0 *) &m29->msghd.sync, idx);
                break;
           case F16BLOCK30:
                wpnfired = ConvertDAT_IDDS::f16ss0((message_29_f16_blk50_ss0 *) &m29->msghd.sync, idx);
                break;
            case F16BLOCK40:
                wpnfired = ConvertDAT_IDDS::f16ss0((message_29_f16_blk50_ss0 *) &m29->msghd.sync, idx);
                break;
            case F16BLOCK50:
                wpnfired = ConvertDAT_IDDS::f16ss0((message_29_f16_blk50_ss0 *) &m29->msghd.sync, idx);

                break;
            case A10PLAIN:
                //wpnfired = a10ss0((message_29_a10 *) &m29->msghd.sync, idx);
            case F16X:
                break;
            case F16OFP:
                break;
            case F22:
                break;
            case GENERIC_TSPI:
                //wpnfired = generic_29((message_29_gen *) &m29->msghd.sync, idx);
                break;

            default:
                //wpnfired = generic_29((message_29_gen *) &m29->msghd.sync, idx);
                break;
        }

    } else if (m29->msghd.sub_slot_num == 1) {

        switch (msg29_part_type) {
            case F15PLAIN:
                //f15ss1((message_29_f15_ss1 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3M:
                //f15ss1((message_29_f15_ss1 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3MPLUS:
                //f15ss1((message_29_f15_ss1 *) &m29->msghd.sync, idx);
                break;

            case F16BLOCK50:
                //f16ss1((message_29_f16_blk50_ss1 *) &m29->msghd.sync, idx);
                break;
            default:
                break;
        }
    } else if (m29->msghd.sub_slot_num == 2 || m29->msghd.sub_slot_num == 3) {
        switch (msg29_part_type) {
            case F15PLAIN:
                //f15ss2((message_29_f15_ss2 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3M:
                //f15ss2((message_29_f15_ss2 *) &m29->msghd.sync, idx);
                break;
            case F15SUITE3MPLUS:
                //f15ss2((message_29_f15_ss2 *) &m29->msghd.sync, idx);
                break;

            case F16BLOCK50:
                //f16ss2((message_29_f16_blk50_ss2 *) &m29->msghd.sync, idx);
                break;

            default:
                break;
        }
    }
    if (wpnfired && do_resim) {
        isData = true;
        _wsisim->wpnfire(idx, player_data[idx].mdm.wpn_sel);
    }

	return isData;

}

bool ConvertDAT_IDDS::f15ss0(message_29_f15_ss0 *f15ptr, int idx)
{
//	unsigned short trigger_code;
	unsigned short wpn_code;
	bool weapon_release = false;
//	float seeker_x, seeker_y, seeker_z;
	short isign = 0;
	double angx = 0;
	double angy = 0;
	bool wpnfired = false;
	unsigned int radar_range;
	float radar_az;
	float radar_el;
	//bool rngval = false;
	//bool rrval = false;
	bool radar_lock = false;
//	int weapon_mode;
	int wpn_selected;
	//bool uncage;
	bool ag_sel = false;
	//bool skr_angle_valid;
	short wpn_select_f15[] = {M61GUN, AIM7F, AIM7M, AIM120A, AIM9J, AIM9L, AIM9M, AIM9P, AIM7M, AIM120B, AIM120C, 0, 0, 0, 0, 255};

	wpn_code = f15ptr->priority_aa_wpn;
	wpn_selected = wpn_select_f15[wpn_code];

	/* Radar antenna az and el */
	player_data[idx].wpndat.rngval = (f15ptr->range_valid > 0);
	player_data[idx].wpndat.rrval = (f15ptr->range_rate_valid > 0);
	if (player_data[idx].wpndat.rngval)
		radar_range = (unsigned int) (f15ptr->range*16);
	else
		radar_range = 0;
	if (player_data[idx].wpndat.rngval && player_data[idx].wpndat.rrval) {
		radar_lock = true;
      _genutil->set_az_el(f15ptr->radar_az, &radar_az, &player_data[idx].mdm.radar_az);
      _genutil->set_az_el(f15ptr->radar_el, &radar_el, &player_data[idx].mdm.radar_el);

	} else {
		radar_lock = false;
		player_data[idx].mdm.radar_az = 0;
		player_data[idx].mdm.radar_el = 0;
	}

	/* Aim 9 Seeker head az and el */
	player_data[idx].wpndat.aim9_uncage = (f15ptr->aim9_uncage > 0);
	player_data[idx].wpndat.skr_angle_valid = (f15ptr->aim9_seeker_lock > 0);
	
	player_data[idx].mdm.wpn_sel = (char) wpn_selected;

	// Set weapon bits
	player_data[idx].mdm.wpn_bits = 0;
	if (player_data[idx].wpndat.aim9_uncage)
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x4;
	if (!player_data[idx].live) {
		player_data[idx].dead_timer--;
		if (player_data[idx].dead_timer <= 0) {
			player_data[idx].live = 1;
		} else {
			player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x8;
		}
	}
	if (player_data[idx].wpndat.skr_angle_valid) {
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x20;
	}
	if (radar_lock)
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x40;

	return wpnfired;
}

bool ConvertDAT_IDDS::f16ss0(message_29_f16_blk50_ss0 *f16ptr0, int idx)
{
	unsigned short trigger_code;
   bool weapon_release = false;
   short isign = 0;
   short wc;
   double ay, az;
   double angx = 0;
   double angy = 0;
   double wpn_ac[3];
   bool wpnfired = false;
   unsigned long ref_time = 0;
   short temp_var;
   long interval;
   float event;
	double temp;
	int wpn_selected = 0;
	
	player_data[idx].wpndat.release_consent = (f16ptr0->release_consent > 0);
	player_data[idx].wpndat.rngval = (f16ptr0->range_valid > 0);
	player_data[idx].wpndat.radar_range = (unsigned int) (f16ptr0->range*8);
	player_data[idx].wpndat.ant_angle_valid = (f16ptr0->ant_angle_valid > 0);
	player_data[idx].wpndat.skr_angle_valid = (f16ptr0->seeker_valid > 0);
	player_data[idx].wpndat.aim9_uncage = (f16ptr0->uncage > 0);
	player_data[idx].wpndat.weapon_mode = f16ptr0->weapon_mode;
	player_data[idx].wpndat.ag_sel = false;
	if (f16ptr0->tas_valid) {
		player_data[idx].tas_dl = f16ptr0->tas * .0625f;
	} else {
		player_data[idx].tas_dl = 0;
	}

   if (player_data[idx].wpndat.ant_angle_valid) {
		player_data[idx].wpndat.radar_lock = true;
		_genutil->set_az_el(f16ptr0->radar_az, &player_data[idx].wpndat.radar_az,
			&player_data[idx].mdm.radar_az);
		_genutil->set_az_el(f16ptr0->radar_el, &player_data[idx].wpndat.radar_el,
			&player_data[idx].mdm.radar_el);

	} else {
		player_data[idx].wpndat.radar_lock = false;
		player_data[idx].mdm.radar_az = 0;
		player_data[idx].mdm.radar_el = 0;
		player_data[idx].wpndat.radar_az = 0;
		player_data[idx].wpndat.radar_el = 0;
	}
	trigger_code = (unsigned short) (f16ptr0->trigger_code);
	player_data[idx].wpndat.wpn_selected = player_data[idx].mdm.wpn_sel;

	if (player_data[idx].wpndat.weapon_mode == 1 || player_data[idx].wpndat.weapon_mode == 2) {
		player_data[idx].wpndat.ag_sel = true;
		player_data[idx].mdm.radar_mode = 5;
	}
    player_data[idx].wpndat.weapon_mode = f16ptr0->rdr_mode_select;
    if (player_data[idx].wpndat.weapon_mode == 6) {
        player_data[idx].wpndat.aim7_dogfight = true;
        player_data[idx].wpndat.weapon_mode = 3;
    }
    if (player_data[idx].wpndat.weapon_mode == 3 ||
        player_data[idx].wpndat.weapon_mode == 5 ||
        player_data[idx].wpndat.aim7_dogfight || player_data[idx].wpndat.skr_angle_valid) {
			_genutil->set_az_el(f16ptr0->seeker_az, &player_data[idx].wpndat.seeker_az,
            &player_data[idx].mdm.seeker_az);
        _genutil->set_az_el(f16ptr0->seeker_el, &player_data[idx].wpndat.seeker_el,
            &player_data[idx].mdm.seeker_el);

    } else {
        player_data[idx].mdm.seeker_az = 0;
        player_data[idx].mdm.seeker_el = 0;
		player_data[idx].wpndat.seeker_az = 0;
		player_data[idx].wpndat.seeker_el = 0;
    }

	player_data[idx].wpndat.weapon_release = False;
	if (trigger_code != 0) {
		isign = 0;
	}
	if (trigger_code == A1553TRIG && f16ptr0->fire_gnp_time != 0 &&
		player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
		player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
		ref_time = ConvertDAT_IDDS::wpntime3(f16ptr0->msghd.gps_time);
		player_data[idx].wpndat.fire_event_time = ConvertDAT_IDDS::gnptime(player_data[idx].wpndat.fe_gnptime, f16ptr0->msghd.gps_time);
		temp = (double)((double)player_data[idx].wpndat.fire_event_time - (double)ref_time);
		player_data[idx].wpndat.fire_event_delta_time = ((float)temp);
        //fp rintf(txt_file, "gnptime = %d  m29time= %d  delta = %d  m29gnptime = %d\n", 
		//player_data[idx].wpndat.fire_event_time,ref_time,player_data[idx].wpndat.fire_event_delta_time,
        //f16ptr0->fire_gnp_time);
		//player_data[idx].wpndat.fire_event_delta_time = 0; /* debug */
		if (player_data[idx].wpndat.fire_event_delta_time > 500 || player_data[idx].wpndat.fire_event_delta_time < -500) {
			player_data[idx].wpndat.fire_event_delta_time = 0;
		}

		wpnfired = player_data[idx].wpndat.weapon_release = true;
	}

		if (f16ptr0->gun_trig == 0x0e) {
			player_data[idx].mdm.wpn_sel = (char) M61F16;
		}
         /* AA Missiles */
        if (f16ptr0->selected_wpn_id == 221 || f16ptr0->selected_wpn_id == 231) {
            wpn_selected = AIM120A;
            player_data[idx].wpndat.fire_event_delta_time += 2.5;
        } else if (f16ptr0->selected_wpn_id == 222 || f16ptr0->selected_wpn_id == 232) {
            wpn_selected = AIM120B;
            player_data[idx].wpndat.fire_event_delta_time += 2.5;
        } else if (f16ptr0->selected_wpn_id == 215) {
            wpn_selected = AIM9J;
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        } else if (f16ptr0->selected_wpn_id == 216) {
            wpn_selected = AIM9M;
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        /* Bombs, Rockets, Mines */
        } else if (f16ptr0->selected_wpn_id == 50) {
            wpn_selected = M36A;
        } else if (f16ptr0->selected_wpn_id == 54) {
            wpn_selected = MK106;
        } else if (f16ptr0->selected_wpn_id == 65 || f16ptr0->selected_wpn_id == 66) {
            wpn_selected = BDU33;
        } else if (f16ptr0->selected_wpn_id == 71 || f16ptr0->selected_wpn_id == 74) {
            wpn_selected = BSU49;
        } else if (f16ptr0->selected_wpn_id == 0) {
			  if (player_data[idx].wpndat.ag_sel) {
				wpn_selected = MK82;
			  } else {
				  wpn_selected = 0;
			  }
        } else if (f16ptr0->selected_wpn_id == 75 || f16ptr0->selected_wpn_id == 76) {
            wpn_selected = MK82;
        } else if (f16ptr0->selected_wpn_id == 77 || f16ptr0->selected_wpn_id == 79) {
            wpn_selected = MK82SE;
        } else if (f16ptr0->selected_wpn_id == 78 || f16ptr0->selected_wpn_id == 80) {
            wpn_selected = M82BR;
        } else if (f16ptr0->selected_wpn_id >= 81 && f16ptr0->selected_wpn_id <= 84) {
            wpn_selected = BDU50;
        } else if (f16ptr0->selected_wpn_id == 85) {
            wpn_selected = MK84;
        } else if (f16ptr0->selected_wpn_id == 86) {
            wpn_selected = M84BR;
        } else if (f16ptr0->selected_wpn_id == 90 || f16ptr0->selected_wpn_id == 91) {
            wpn_selected = MK20;
        } else if (f16ptr0->selected_wpn_id == 110 || f16ptr0->selected_wpn_id == 111) {
            wpn_selected = CBU87;
        } else if (f16ptr0->selected_wpn_id == 112 || f16ptr0->selected_wpn_id == 113) {
            wpn_selected = CBU89;
        } else if (f16ptr0->selected_wpn_id == 114 || f16ptr0->selected_wpn_id == 115) {
            wpn_selected = CBU97;
        /* AG Missiles */
        } else if (f16ptr0->selected_wpn_id >= 193 && f16ptr0->selected_wpn_id <= 196) {
            wpn_selected = MAVRCK;
            //player_data[idx].wpndat.fire_event_delta_time += 625.3f;
        }
		player_data[idx].wpndat.wpn_selected = player_data[idx].mdm.wpn_sel = (char) wpn_selected;

	// Set weapon bits
	player_data[idx].mdm.wpn_bits = 0;
	if (player_data[idx].wpndat.aim9_uncage)
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x8;
	if (!player_data[idx].live)
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x10;
	if (player_data[idx].wpndat.skr_angle_valid) {
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x40;
	}
	if (player_data[idx].wpndat.radar_lock)
		player_data[idx].mdm.wpn_bits = player_data[idx].mdm.wpn_bits | 0x80;

   temp_var = f16ptr0->selected_station >> 6;
    if (temp_var == 1)
        player_data[idx].wpndat.selected_station = 9;
    else if (temp_var == 2)
        player_data[idx].wpndat.selected_station = 8;
    else if (temp_var == 4)
        player_data[idx].wpndat.selected_station = 7;
    else if (temp_var == 8)
        player_data[idx].wpndat.selected_station = 6;
    else if (temp_var == 16)
        player_data[idx].wpndat.selected_station = 5;
    else if (temp_var == 32)
        player_data[idx].wpndat.selected_station = 4;
    else if (temp_var == 64)
        player_data[idx].wpndat.selected_station = 3;
    else if (temp_var == 128)
        player_data[idx].wpndat.selected_station = 2;
    else if (temp_var == 256)
        player_data[idx].wpndat.selected_station = 1;
    else
        player_data[idx].wpndat.selected_station = 9;

    temp_var = f16ptr0->selected_wpn_station >> 6;
    if (temp_var == 1)
        player_data[idx].wpndat.selected_wpnstation = 9;
    else if (temp_var == 2)
        player_data[idx].wpndat.selected_wpnstation = 8;
    else if (temp_var == 4)
        player_data[idx].wpndat.selected_wpnstation = 7;
    else if (temp_var == 8)
        player_data[idx].wpndat.selected_wpnstation = 6;
    else if (temp_var == 16)
        player_data[idx].wpndat.selected_wpnstation = 5;
    else if (temp_var == 32)
        player_data[idx].wpndat.selected_wpnstation = 4;
    else if (temp_var == 64)
        player_data[idx].wpndat.selected_wpnstation = 3;
    else if (temp_var == 128)
        player_data[idx].wpndat.selected_wpnstation = 2;
    else if (temp_var == 256)
        player_data[idx].wpndat.selected_wpnstation = 1;
    else
        player_data[idx].wpndat.selected_wpnstation = 9;

    wc = _wsisim->WpnClass(player_data[idx].wpndat.wpn_selected);

    /* Radar antenna az and el */
    if (player_data[idx].wpndat.radar_lock) {
        wpn_ac[0] = cos(player_data[idx].wpndat.radar_az * DEG_TO_RAD) *
            cos(player_data[idx].wpndat.radar_el * DEG_TO_RAD);
        wpn_ac[1] = sin(player_data[idx].wpndat.radar_az * DEG_TO_RAD) *
            cos(player_data[idx].wpndat.radar_el * DEG_TO_RAD);
        wpn_ac[2] = -sin(player_data[idx].wpndat.radar_el * DEG_TO_RAD);
        if (wc == AIM7) {
            player_data[idx].wpndat.wpn_ltp_radar[0] = 
                player_data[idx].ac_dcos[0][0] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][0] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][0] * wpn_ac[2];
            player_data[idx].wpndat.wpn_ltp_radar[1] = 
                player_data[idx].ac_dcos[0][1] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][1] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][1] * wpn_ac[2];
            player_data[idx].wpndat.wpn_ltp_radar[2] = 
                player_data[idx].ac_dcos[0][2] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][2] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][2] * wpn_ac[2];
        }
    } else {
        player_data[idx].wpndat.radar_az = 0;
        player_data[idx].wpndat.radar_el = 0;
        player_data[MAXAC].mdm.radar_az = 0;
        player_data[MAXAC].mdm.radar_el = 0;
        if (wc == AIM7) {
            player_data[idx].wpndat.wpn_ltp_radar[0] = 
                player_data[idx].ac_dcos[0][0];
            player_data[idx].wpndat.wpn_ltp_radar[1] = 
                player_data[idx].ac_dcos[0][1];
            player_data[idx].wpndat.wpn_ltp_radar[2] = 
                player_data[idx].ac_dcos[0][2];
        }
    }

    /* Aim 9 Seeker head az and el */
	 if (player_data[idx].wpndat.skr_angle_valid) {
		 ay = 0;
	 }
    if (player_data[idx].wpndat.seeker_az != 0 ||
        player_data[idx].wpndat.seeker_el != 0) {
        wpn_ac[0] = cos(player_data[idx].wpndat.seeker_az * DEG_TO_RAD) *
            cos(player_data[idx].wpndat.seeker_el * DEG_TO_RAD);
        ay = sin(player_data[idx].wpndat.seeker_az * DEG_TO_RAD) *
            cos(player_data[idx].wpndat.seeker_el * DEG_TO_RAD);
        az = -sin(player_data[idx].wpndat.seeker_el * DEG_TO_RAD);
        /* Rotate 25 degrees */
        wpn_ac[1] = ay*0.906308 - az*0.422618;
        wpn_ac[2] = ay*0.422618 - az*0.906308;
        ConvertDAT_IDDS::WingTwistCorrect(wpn_ac, idx);
        if (wc == AIM9) {
            player_data[idx].wpndat.wpn_ltp_seeker[0] = 
                player_data[idx].ac_dcos[0][0] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][0] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][0] * wpn_ac[2];
            player_data[idx].wpndat.wpn_ltp_seeker[1] = 
                player_data[idx].ac_dcos[0][1] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][1] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][1] * wpn_ac[2];
            player_data[idx].wpndat.wpn_ltp_seeker[2] = 
                player_data[idx].ac_dcos[0][2] * wpn_ac[0] +
                player_data[idx].ac_dcos[1][2] * wpn_ac[1] +
                player_data[idx].ac_dcos[2][2] * wpn_ac[2];
        }
    } else {
        player_data[idx].wpndat.seeker_az = 0;
        player_data[idx].wpndat.seeker_el = 0;
        player_data[MAXAC].mdm.seeker_az = 0;
        player_data[MAXAC].mdm.seeker_el = 0;
        if (wc == AIM9) {
            player_data[idx].wpndat.wpn_ltp_seeker[0] = 
            player_data[idx].ac_dcos[0][0];
            player_data[idx].wpndat.wpn_ltp_seeker[1] = 
                player_data[idx].ac_dcos[0][1];
            player_data[idx].wpndat.wpn_ltp_seeker[2] = 
                player_data[idx].ac_dcos[0][2];
        }

    }
    if (wc == WPN120) {
    /* Radar antenna az and el */
        player_data[idx].wpndat.wpn_ltp_radar[0] = 
            player_data[idx].ac_dcos[0][0];
        player_data[idx].wpndat.wpn_ltp_radar[1] = 
            player_data[idx].ac_dcos[0][1];
        player_data[idx].wpndat.wpn_ltp_radar[2] = 
            player_data[idx].ac_dcos[0][2];
    }

    if (wc == BOMB) {
        player_data[idx].bomdat.bmbmult = (unsigned char) (f16ptr0->store_cfg & 0xc0) >> 6;
        player_data[idx].bomdat.delvymde = (unsigned char) (f16ptr0->store_cfg & 0x300) >> 8;
        player_data[idx].bomdat.bmbquant = (f16ptr0->numbombs & 0xff00) >> 8;
        if (player_data[idx].bomdat.bmbquant == 0)
            player_data[idx].bomdat.bmbquant = (f16ptr0->numbombs & 0xff);

        if (player_data[idx].wpndat.wpn_selected == CBU87) {
            player_data[idx].bomdat.spin = (unsigned char) (f16ptr0->store_cfg & 0x38) >> 3;
            player_data[idx].bomdat.spin += 1;
        }

        if (player_data[idx].bomdat.delvymde == 2) {
            ConvertDAT_IDDS::set_pos(f16ptr0->impact_separation, &interval, 1);
        } else {
            ConvertDAT_IDDS::set_pos(f16ptr0->interval, &interval, 1);
        }
        player_data[idx].bomdat.bmbintvl = (short) interval;
        player_data[idx].bomdat.fuzing_option = (unsigned char) (f16ptr0->store_cfg & 0x1c00) >> 10;
        ConvertDAT_IDDS::set_pos(f16ptr0->event_time, &event, 1/256);
        player_data[idx].bomdat.event_time = event;
        ConvertDAT_IDDS::set_pos(f16ptr0->event_alt, &interval, 1);
        player_data[idx].bomdat.event_alt = (short) interval;
        if (f16ptr0->store_cfg & 0x2000) {
            player_data[idx].bomdat.ftw = 1;
        } else {
            player_data[idx].bomdat.ftw = 0;
        }

        if (f16ptr0->store_cfg & 0x4000) {
            player_data[idx].bomdat.retard = 1;
        } else {
            player_data[idx].bomdat.retard = 0;
        }
        player_data[idx].bomdat.rackid = f16ptr0->rackid;

        if (player_data[idx].wpndat.weapon_release)
            player_data[idx].wpndat.weapon_release = player_data[idx].wpndat.ag_sel;

        if (player_data[idx].bomdat.rackid == MAU12) {
            player_data[idx].wpndat.fire_event_delta_time += 26.3f;
        } else if (player_data[idx].bomdat.rackid == TER9) {
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        } else if (player_data[idx].bomdat.rackid == SUU20) {
            player_data[idx].wpndat.fire_event_delta_time += 10.0f;
        } else {
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        }
        player_data[idx].bomdat.bom_ac_index = 7;
    }

    player_data[idx].wpndat.fire_event_delta_time += DELAY;

    if (/*player_data[idx].wpndat.aim7_eject ||*/
        player_data[idx].wpndat.gun_trigger ||
        player_data[idx].wpndat.weapon_release)
        wpnfired = true;

	return wpnfired;

}


void ConvertDAT_IDDS::trk(int acnum)
{
	double av[3];  //, aa[3];
	double ps, qc, qp;
	//short alt_acc;
	int i;
	float altitude, t1, m, ias, gee;
	
	player_data[acnum].ac_dcos[0][0] = (float) (
		cos(player_data[acnum].mdm.pitch*DEG_TO_RAD) * 
		sin(player_data[acnum].mdm.heading*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[0][1] = (float) (
		cos(player_data[acnum].mdm.pitch*DEG_TO_RAD) * 
		cos(player_data[acnum].mdm.heading*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[0][2] = (float) (
		sin(player_data[acnum].mdm.pitch*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[1][0] = (float) (
		cos(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		cos(player_data[acnum].mdm.heading*DEG_TO_RAD) +
		sin(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		sin(player_data[acnum].mdm.pitch*DEG_TO_RAD) *
		sin(player_data[acnum].mdm.heading*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[1][1] = (float) (
		sin(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		sin(player_data[acnum].mdm.pitch*DEG_TO_RAD) *
		cos(player_data[acnum].mdm.heading*DEG_TO_RAD) - 
		cos(player_data[acnum].mdm.roll*DEG_TO_RAD) *
		sin(player_data[acnum].mdm.heading*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[1][2] = (float) (
		-sin(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		cos(player_data[acnum].mdm.pitch*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[2][0] = (float) (
		cos(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		sin(player_data[acnum].mdm.pitch*DEG_TO_RAD) *
		sin(player_data[acnum].mdm.heading*DEG_TO_RAD) - 
		sin(player_data[acnum].mdm.roll*DEG_TO_RAD) *
		cos(player_data[acnum].mdm.heading*DEG_TO_RAD));
		
	player_data[acnum].ac_dcos[2][1] = (float) (
		cos(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		sin(player_data[acnum].mdm.pitch*DEG_TO_RAD) *
		cos(player_data[acnum].mdm.heading*DEG_TO_RAD) + 
		sin(player_data[acnum].mdm.roll*DEG_TO_RAD) *
		sin(player_data[acnum].mdm.heading*DEG_TO_RAD));
			
	player_data[acnum].ac_dcos[2][2] = (float) (
		-cos(player_data[acnum].mdm.roll*DEG_TO_RAD) * 
		cos(player_data[acnum].mdm.pitch*DEG_TO_RAD));

	for (i = 0; i < 3; i++) {
		av[i] = player_data[acnum].ac_dcos[i][0] * 
				player_data[acnum].mdm.x_vel +
			    player_data[acnum].ac_dcos[i][1] * 
				player_data[acnum].mdm.y_vel +	
				player_data[acnum].ac_dcos[i][2] * 
				player_data[acnum].mdm.z_vel;
	}

	if (av[0] != 0) {
		/* calculate angle of attack -- aoa */
		player_data[acnum].mdm.aoa = (short) (atan(av[2]/av[0]) * RAD_TO_DEG);
		/*player_data[acnum].mdm.aoa = 
			(short) (player_data[acnum].mdm.heading - 
			fasin((float)player_data[acnum].mdm.x_vel/
			(sqrt(player_data[acnum].mdm.x_vel *
			player_data[acnum].mdm.x_vel + 
			player_data[acnum].mdm.y_vel*player_data[acnum].mdm.y_vel))));*/
		
		/* calculate angle of side slip -- aos */
		player_data[acnum].mdm.aos = (short) (atan(-av[1]/av[0]) * RAD_TO_DEG);
		
		/* calculate yaw -- yaw */
		player_data[acnum].mdm.yaw = (short) (atan(-av[1]/av[0]) * RAD_TO_DEG);
		
		/* calculate dive/climb angle -- dive_angle */
		player_data[acnum].mdm.dive_angle = 
			(short) (atan(player_data[acnum].mdm.z_vel/
			sqrt((float) (player_data[acnum].mdm.x_vel *
			player_data[acnum].mdm.x_vel +
			player_data[acnum].mdm.y_vel *
			player_data[acnum].mdm.y_vel))) * RAD_TO_DEG);
	}

	gee = (float) (4*((float)player_data[acnum].mdm.acc)/5 -
		(player_data[acnum].ac_dcos[2][0]*((double)player_data[acnum].x_acc) +
		player_data[acnum].ac_dcos[2][1]*((double)player_data[acnum].y_acc) +
		player_data[acnum].ac_dcos[2][2]*(((double)player_data[acnum].z_acc) + 32.068))/16.034);
	
	player_data[acnum].mdm.acc = (int) (gee + .5);
				
	/* make value checks */
	if (player_data[acnum].mdm.aoa < -20 || player_data[acnum].mdm.aoa > 70 ||
		player_data[acnum].mdm.yaw > 20 || sqrt((float) (player_data[acnum].mdm.x_vel *
		player_data[acnum].mdm.x_vel + player_data[acnum].mdm.y_vel * player_data[acnum].mdm.y_vel +
		player_data[acnum].mdm.z_vel * player_data[acnum].mdm.z_vel)) > 2500) {
		
		player_data[acnum].mdm.itrace = 8;
		player_data[acnum].mdm.stat_bits = player_data[acnum].mdm.stat_bits | 0x80;
	}
	player_data[acnum].mdm.rate_of_climb = player_data[acnum].mdm.z_vel*60 / 100;
	
	/* Calculate temp at ac altitude */
	altitude = player_data[acnum].mdm.pos[2] + (player_data[acnum].mdm.pos[0] *
		player_data[acnum].mdm.pos[0] + player_data[acnum].mdm.pos[1] *
		player_data[acnum].mdm.pos[1]) * 2.389e-8f;
		
	if (altitude <= 36000) {
		t1 = msndat.dry_temp + 459.67f - .003566f * (altitude - msndat.range_ctr_alt);
		ps = pow((1.9090291 - .000013125214*altitude), 5.2561);
	} else {
		t1 = msndat.dry_temp + 331.294f;
		ps = 6.6832426 * exp(1.7345726 - .00004806353*altitude);
	}
			
	m = (float) (player_data[acnum].mdm.true_airspeed/(sqrt(t1)*29.0442));		/* 002 */

	if (m < 1) {
		qc = (pow((m*m/5.0 + 1.0), 3.5) - 1.0) * ps;
	} else {
		qc = ps*(1.2*m*m*pow(7.2*m*m/(7*m*m - 1), 2.5) - 1.0);
	}
	ias = (float) (1479.1026* sqrt(pow((qc/ps + 1.0), (2.0/7.0)) - 1.0));
	if ((qp = qc/ps) > 2.4) {
		ias = (float) ((.0380645 * qp + .94275) * ias);
	} else if (qp > 1.15) {
		ias = (float) (ias * (.009 * qp*qp - .0051 * qp + .9949));
	}	
	player_data[acnum].mdm.indicated_airspeed = (short) ias;					/* 002 */
	player_data[acnum].mdm.mach = (short) (m*100);								/* 002 */

}


void ConvertDAT_IDDS::trk_aid(int acnum)
{
	
	/* calculate position from previous velocity and acceleration */
	player_data[acnum].mdm.pos[0] = (float) (
		player_data[acnum].mdm.pos[0] + 
		player_data[acnum].mdm.x_vel*0.1 +
		player_data[acnum].x_acc/200);
		
	player_data[acnum].mdm.pos[1] = (float) (
		player_data[acnum].mdm.pos[1] + 
		player_data[acnum].mdm.y_vel*0.1 +
		player_data[acnum].y_acc/200);
		
	player_data[acnum].mdm.pos[2] = (float) (
		player_data[acnum].mdm.pos[2] + 
		player_data[acnum].mdm.z_vel*0.1 +
		player_data[acnum].z_acc/200);
		
	/* calculate velocity from previous acceleration */
	/*player_data[acnum].mdm.x_vel =
		player_data[acnum].mdm.x_vel + 
		player_data[acnum].x_acc*0.1;
		
	player_data[acnum].mdm.y_vel = 
		player_data[acnum].mdm.y_vel + 
		player_data[acnum].y_acc*0.1;
		
	player_data[acnum].mdm.z_vel = 
		player_data[acnum].mdm.z_vel + 
		player_data[acnum].z_acc*0.1;*/

	/* set status bit indicating missed downlink */	
	player_data[acnum].mdm.stat_bits = player_data[acnum].mdm.stat_bits | 0x40;

	ConvertDAT_IDDS::trk(acnum);
	
}


void ConvertDAT_IDDS::Msg29WpnProc()
{
	message_29_header msghd;
	missile_data missile_dat;
	bomb_data bomb_dat;
	int cur29_gps;
	int i, j, k;
	ds_message4 gt;
	short shooter_num;
	short target_num;
	float xyz[3];
	unsigned short podid;
	unsigned short tgtid;
	float temp;
	int message_29_count = 0;
//	char line[256];
	streampos dat_rec;
	bool isBomb = false;
	int m;

	wpn_data = false;

	for (i = 0; i < numpods; i++) {
		if (not_end_of_wpnfile[i]) {
		for (m = 0; m < 75; m++) {
			dat_rec = infile_wpn[i].tellg();
			infile_wpn[i].read((char *) &msghd, sizeof (message_29_header));
			if (infile_wpn[i].fail()) {
				not_end_of_wpnfile[i] = false;
			} else {
				isBomb = false;
				if (msghd.ac_type == MISSILE) {
					infile_wpn[i].read((char *) &missile_dat, sizeof (missile_data));
					tgtid = missile_dat.target_receiver_id;
				} else if (msghd.ac_type == BOMBMSG) {
					infile_wpn[i].read((char *) &bomb_dat, sizeof (bomb_data));
					tgtid = 0;
					isBomb = true;
				} else {
				//Wprint("Unexpected m29 ac_type\n");
				}
				// Convert raw gps time
		
				cur29_gps = _genutil->GpsTime(&gt, msghd.gps_time);
   				if (cur29_gps > cur_time) {
					break;
				}
				message_29_count++;
				podid = (msghd.receiver_id); // >> 4;
				for (k = 0; k < numpods; k++) {
					if (podid == podids[k]) {
						shooter_num = k + 1;
					}
					if (tgtid == podids[k]) {
						target_num = k;
					} else if (tgtid == 0 && isBomb) {
						target_num = bomb_dat.target;
					} else {
						target_num = 0;
					}
				}

				for (j = 0; j < MAXSIMS; j++) {
					if (!isBomb) {
						wpn_data = true;
						if (sim_db[j].stat == SLOT_EMPTY && missile_dat.sim_status == 3) {
							_genutil->GpsXyz(xyz, missile_dat.pos_ecef, origin_ecef, &elm[0][0]);
							sim_db[j].newsim = true;
							sim_db[j].stat = INIT_SIM;
							sim_db[j].id = shooter_num;
							sim_db[j].tgt = target_num;
							sim_db[j].wpn = wpnnum[missile_dat.wpn_type];
							sim_db[j].missile_id = missile_dat.missile_id;
							sim_db[j].vx = xyz[0] - sim_db[j].x;
							sim_db[j].vy = xyz[1] - sim_db[j].y;
							sim_db[j].vz = xyz[2] - sim_db[j].z;

							//sprintf(line, "%02d:%02d:%02d Fire: Weapon = %d Missile = %d\n", 
							//	gt.hrs, gt.min, gt.sec, missile_dat.wpn_type, missile_dat.missile_id);
							break;
				
						} else if (sim_db[j].missile_id == missile_dat.missile_id &&
							sim_db[j].id == shooter_num) {
				
							_genutil->GpsXyz(xyz, missile_dat.pos_ecef, origin_ecef, &elm[0][0]);
							sim_db[j].vx = xyz[0] - sim_db[j].x;
							sim_db[j].vy = xyz[1] - sim_db[j].y;
							sim_db[j].vz = xyz[2] - sim_db[j].z;
							sim_db[j].x = xyz[0];
							sim_db[j].y = xyz[1];
							sim_db[j].z = xyz[2];
							sim_db[j].tactical_pk = missile_dat.pk;
							sim_db[j].reason1 = missile_dat.miss_reason[0];
							sim_db[j].reason2 = missile_dat.miss_reason[1];
							sim_db[j].tgt = target_num;

			
							temp = (float) (RAD_TO_DEG*(asin(sim_db[j].vx/
								(sqrt(sim_db[j].vx*sim_db[j].vx + sim_db[j].vy*sim_db[j].vy)))));
			
							if (sim_db[j].vx > 0 && sim_db[j].vy > 0) {
								sim_db[j].missile_hdg = temp;
							} else if (sim_db[j].vx > 0 && sim_db[j].vy < 0) {
								sim_db[j].missile_hdg = 180 - temp;
							} else if (sim_db[j].vx < 0 && sim_db[j].vy < 0) {
								sim_db[j].missile_hdg = 180 - temp;
							} else if (sim_db[j].vx < 0 && sim_db[j].vy > 0) {
								sim_db[j].missile_hdg = 360 + temp;
							} else if (sim_db[j].vx < 0 && sim_db[j].vy == 0) {
								sim_db[j].missile_hdg = 270;
							} else if (sim_db[j].vx > 0 && sim_db[j].vy == 0) {
								sim_db[j].missile_hdg = 90;
							} else if (sim_db[j].vx == 0 && sim_db[j].vy < 0) {
								sim_db[j].missile_hdg = 180;
							} else {
								sim_db[j].missile_hdg = 0;
							}
			
							sim_db[j].missile_pitch = (float)
								(RAD_TO_DEG*(asin(sim_db[j].vz/(sqrt(sim_db[j].vx*sim_db[j].vx + 
							sim_db[j].vy*sim_db[j].vy + sim_db[j].vz*sim_db[j].vz)))));

							if (missile_dat.sim_status == 0) {
								sim_db[j].stat = INTERIM_RESULTS;
							} else if (missile_dat.sim_status == 1) {
								sim_db[j].stat = FINAL_RESULTS;
							} else if (missile_dat.sim_status == 2) {
								sim_db[j].stat = FINAL_RESULTS;
							} else {
								//Wprint("Error in sim_status");
							}
							break;
						}
					} else if (sim_db[j].stat == DATA_READ) {
						sim_db[j].stat = SLOT_EMPTY;
						sim_db[j].newsim = 0;
					} else {
						if (bomsim_db[j].stat == 10) { 
							_genutil->GpsXyz(xyz, bomb_dat.pos_ecef, origin_ecef, &elm[0][0]);
							bomsim_db[j].wpn = bomb_dat.wpn_type;
							bomsim_db[j].tgt = bomb_dat.target;
							bomsim_db[j].bomb_id_num = bomb_dat.bomb_id;
							bomsim_db[j].miss_distance = bomb_dat.miss_distance;
							bomsim_db[j].bomangl = bomb_dat.bomb_angle;
							bomsim_db[j].reason1 = bomb_dat.miss_reason;
							bomsim_db[j].x = xyz[0];
							bomsim_db[j].y = xyz[1];
							bomsim_db[j].z = xyz[2];
							bomsim_db[j].stat = 0;
							bomsim_db[j].id = shooter_num;
							break;
						} else if (bomsim_db[j].bomb_id_num == bomb_dat.bomb_id &&
							bomsim_db[j].id == shooter_num) {

							_genutil->GpsXyz(xyz, bomb_dat.pos_ecef, origin_ecef, &elm[0][0]);
							bomsim_db[j].wpn = bomb_dat.wpn_type;
							bomsim_db[j].tgt = bomb_dat.target;
							bomsim_db[j].miss_distance = bomb_dat.miss_distance;
							bomsim_db[j].bomangl = bomb_dat.bomb_angle;
							bomsim_db[j].reason1 = bomb_dat.miss_reason;
							bomsim_db[j].x = xyz[0];
							bomsim_db[j].y = xyz[1];
							bomsim_db[j].z = xyz[2];
							bomsim_db[j].stat = 2;
							break;

						}
					}
				}
			}
		}

		infile_wpn[i].seekg(dat_rec);	
		}
	}

	if (message_29_count == 0)
		wpn_data = bom_data = false;
		
}

void ConvertDAT_IDDS::ThreatFileProc()
{
	bool tht_event = false;
	bool not_done_here = true;
	streampos tht_rec;
	pg_threat_event ev[75];
	int i;
	int j;
	int cur_gps = 0;
	int daynum = 0;
	int tidx = 0;
	teq_head_data cup;
	teq_data event;
	unsigned char oldstat;
	teq_data_threat_stat_chg * tstat;
	//teq_data_threat_mode_chg * tmode;

	double lat, lon;
	long xpos, ypos, zpos;
	float x, y, z;
	int alt;
	GenUtil mGenUtil;

	tht_data = false;
	if (not_end_of_thtfile) {
		i = 0;
		
		do {
			tht_rec = infile_tht.tellg();
			infile_tht.read((char *) &ev[i], sizeof (pg_threat_event));
		
			if (infile_tht.fail()) {
				not_end_of_thtfile = false;
			}
			daynum = cur_time/100/3600/24;
			cur_gps = _genutil->GpsThtTime(ev[i].time, daynum);
   		if (cur_gps > cur_time) {
				infile_tht.seekg(tht_rec);
				not_done_here = false;
			} else {
				tht_data = true;
				if (ev[i].acmitht_id > 0 && ev[i].acmitht_id < MAXTHT) {
					tidx = ev[i].acmitht_id - 1;
					threat_player_data[tidx].thtdm.t_id = (char) ev[i].acmitht_id + 100;
					threat_player_data[tidx].thtdm.ftr_trk = 0;
					for (j = 0; j < MAXAC; j++) {
						if (msndat.acdata[j].iff_code == ev[i].mode3a) {
							threat_player_data[tidx].thtdm.ftr_trk = j + 1;
							break;
						}
					}
					oldstat = threat_player_data[tidx].thtdm.t_status;
					if (ev[i].thtstat == 1) {
						threat_player_data[tidx].thtdm.t_status = 2;
						threat_player_data[tidx].thtdm.rad_stat = 3;
					} else if (ev[i].thtstat == 2) {
						threat_player_data[tidx].thtdm.t_status = 3;
						threat_player_data[tidx].thtdm.rad_stat = 4;
					} else if (ev[i].thtstat == 3) {
						threat_player_data[tidx].thtdm.t_status = 5;
						threat_player_data[tidx].thtdm.rad_stat = 6;
						if (threat_player_data[tidx].thtdm.ftr_trk > 0 && oldstat != threat_player_data[tidx].thtdm.t_status) {
							ConvertDAT_IDDS::ThreatLaunch(tidx, ev[i].thtsig);
						}
					} else {
						threat_player_data[tidx].thtdm.t_status = 0;
						threat_player_data[tidx].thtdm.rad_stat = 0;
					}
					if (oldstat != threat_player_data[tidx].thtdm.t_status) {
						cup.mode = 1;
						cup.msn_num = 1;
						cup.time.hrs = msg4->hrs;
						cup.time.min = msg4->min;
						cup.time.sec = msg4->sec;
						cup.time.hunsec = msg4->hunsec;
						event.event = _ds_teq->Threat_Stat_Chg;
						tstat = (teq_data_threat_stat_chg *) &event.d;
						tstat->ts_threat_num = threat_player_data[tidx].thtdm.t_id;// + 100;
						tstat->ts_threat_stat = threat_player_data[tidx].thtdm.t_status;
						tstat->ts_tracking_ac = threat_player_data[tidx].thtdm.ftr_trk;
						_ds_teq->Add_Event(&cup, &event);
						//event.event = _ds_teq->Threat_Mode_Chg;
						//tmode = (teq_data_threat_mode_chg *) &event.d;
						//tmode->tm_threat_id = threat_player_data[tidx].thtdm.t_id + 100;
						//tmode->tm_new_mode = threat_player_data[tidx].thtdm.mode;
						//_ds_teq->Add_Event(&cup, &event);
					}

					threat_player_data[tidx].thtdm.no_sim = 1;
					threat_player_data[tidx].thtdm.electro_op = 0;
					threat_player_data[tidx].thtdm.mode = 2;
					threat_player_data[tidx].thtdm.launch_override = 0;
					threat_player_data[tidx].thtdm.bs = 0;
					threat_player_data[tidx].thtdm.rdr_fail_stat = 0;
					threat_player_data[tidx].thtdm.rdr_fail_code = 0;
					if (ev[i].az == 0 && ev[i].el == 0) {
						lon = ev[i].xpos/235980.0;
						lat = (ev[i].ypos + 18360000.0)/360000.0;
						alt = 100 * ev[i].flight_level;
						mGenUtil.GeoidToLTP(lat, lon, alt, xpos, ypos, zpos);
						x = (float) xpos - msndat.thtdata[tidx].xpos;
						y = (float) ypos - msndat.thtdata[tidx].ypos;
						z = (float) alt - msndat.thtdata[tidx].zpos;
						ev[i].az = (float) (atan2(x, y) * RAD_TO_DEG);
						ev[i].el = (float) (atan2(z, sqrt(x*x + y*y)) * RAD_TO_DEG);
						ev[i].range = (long) sqrt(x*x + y*y + z*z);
					}
					if (ev[i].range < msndat.thtdata[tidx].lethal_range) {
						threat_player_data[tidx].thtdm.in_out = 1;
					} else {
						threat_player_data[tidx].thtdm.in_out = 0;
					}
					threat_player_data[tidx].thtdm.az = ev[i].az;
					threat_player_data[tidx].thtdm.el = ev[i].el;
					threat_player_data[tidx].thtdm.rng = ev[i].range;
					threat_player_data[tidx].thtdm.ewr_trk = threat_player_data[tidx].thtdm.ftr_trk;
					threat_player_data[tidx].thtdm.tht_type = (char) msndat.thtdata[tidx].thttype;
					//threat_player_data[tidx].thtdm.
					//ev[i].thtsig
				}
			}
			i++;
		} while (not_done_here && not_end_of_thtfile && i < 75);
	}		
}

void ConvertDAT_IDDS::WriteRICSFile(message_17_pod * in17)
{
	msgnum17 out17;

	out17.msg_header = in17->msg_header;
	out17.gps_time[0] = in17->gps_time[0];
	out17.gps_time[1] = in17->gps_time[1];
	out17.gps_time[2] = in17->gps_time[2];
	out17.gps_time[3] = in17->gps_time[3];
	out17.receiver_id = in17->receiver_id;
	out17.tracking_status[0] = 0;
	out17.tracking_status[1] = 0;
	out17.tracking_status[2] = 0;
	out17.tracking_status[3] = 0;
	out17.figure_of_merit = in17->figure_of_merit;
	out17.x_pos_ecef[0] = in17->x_pos_ecef[0];
	out17.x_pos_ecef[1] = in17->x_pos_ecef[1];
	out17.y_pos_ecef[0] = in17->y_pos_ecef[0];
	out17.y_pos_ecef[1] = in17->y_pos_ecef[1];
	out17.z_pos_ecef[0] = in17->z_pos_ecef[0];
	out17.z_pos_ecef[1] = in17->z_pos_ecef[1];
	out17.x_vel_ecef[0] = in17->x_vel_ecef[0];
	out17.x_vel_ecef[1] = in17->x_vel_ecef[1];
	out17.y_vel_ecef[0] = in17->x_vel_ecef[0];
	out17.y_vel_ecef[1] = in17->x_vel_ecef[1];
	out17.z_vel_ecef[0] = in17->x_vel_ecef[0];
	out17.z_vel_ecef[1] = in17->x_vel_ecef[1];
	out17.x_acc_ecef = in17->x_acc_ecef;
	out17.y_acc_ecef = in17->y_acc_ecef;
	out17.z_acc_ecef = in17->z_acc_ecef;
	out17.roll_ecef = in17->roll_ecef;
	out17.pitch_ecef = in17->pitch_ecef;
	out17.heading_ecef = in17->heading_ecef;
	out17.fwd_attitude_rate = in17->fwd_attitude_rate;
	out17.rt_attitude_rate = in17->rt_attitude_rate;
	out17.dwn_attitude_rate = in17->dwn_attitude_rate;			
	out17.checksum2 = in17->check_sum2;

	dat17file.write((char *) &out17, sizeof out17);


}

void ConvertDAT_IDDS::WriteRICS29File(message_29_pod * in29)
{
	dat29file.write((char *) in29, sizeof message_29_pod);

}

bool ConvertDAT_IDDS::f16ss0b(message_29_f16_blk50_ss0 * f16ptr0, int idx)
{
    unsigned short trigger_code = 0;
    bool weapon_release = false;
    short isign = 0;
//    short wc;
//    double ay, az;
    double angx = 0;
    double angy = 0;
//    double wpn_ac[3];
    bool wpnfired = false;
//    unsigned long ref_time;
	 unsigned long max_time = 0;
//    short temp_var;
//    long interval;
//    float event;
	unsigned short *tmp;
//	double temp;
//	float m_tgtpos[3];
	float radar_az;
	float radar_el;
	int radar_range;
	bool rngval = false;


 	if (f16ptr0->wpn_rel_cmd > 0) {
		//trigger_code = 5;
		//ref_time = wpntime3(f16ptr0->msghd.gps_time);
		if (player_data[idx].wpndat.fire_event_time != 0) {
			max_time = player_data[idx].wpndat.fire_event_time + 10000;
		}

	}

	weapon_release = (f16ptr0->wpn_rel_cmd > 0);
	rngval = (f16ptr0->range_valid > 0);
    radar_range = (int) (f16ptr0->range*8);
	player_data[idx].tas_dl = f16ptr0->tas * .0625f;
    player_data[idx].ps = f16ptr0->static_pressure * .0007625f;
    player_data[idx].pd = f16ptr0->dynamic_pressure * .001525875f;

    if (rngval) {
		  _genutil->set_az_el(f16ptr0->radar_az, &radar_az,
            &player_data[idx].mdm.radar_az);
        _genutil->set_az_el(f16ptr0->radar_el, &radar_el,
            &player_data[idx].mdm.radar_el);

    } else {
        player_data[idx].mdm.radar_az = 0;
        player_data[idx].mdm.radar_el = 0;
    }


    
    trigger_code = (unsigned short) (f16ptr0->trigger_code);

    if (f16ptr0->fire_gnp_time != 0) {

//        player_data[idx].wpndat.aim7_eject = False;
    }
    if (player_data[idx].wpndat.weapon_mode == 7) {
        player_data[idx].wpndat.ag_sel = true;

    }

    weapon_release = false;
    if (trigger_code == A1553TRIG && f16ptr0->fire_gnp_time != 0 &&
        player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
		 

 		  player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
 //       ref_time = wpntime3(f16ptr0->msghd.gps_time);
//        player_data[idx].wpndat.fire_event_time = gnptime(player_data[idx].wpndat.fe_gnptime, f16ptr0->msghd.gps_time);
//			temp = (double)((double)player_data[idx].wpndat.fire_event_time - (double)ref_time);
//        player_data[idx].wpndat.fire_event_delta_time = ((float)temp);

        weapon_release = true;
		  player_data[idx].wpndat.master_Arm = (f16ptr0->master_arm > 0);
		  tmp = (unsigned short *) f16ptr0;
		  if (f16ptr0->gun_trig == 0x0e) {
				player_data[idx].mdm.wpn_sel = (char) M61F16;
		  }
        /* AA Missiles */
        if (f16ptr0->selected_wpn_id == 221) {
            player_data[idx].mdm.wpn_sel = (char) AIM120A;
            player_data[idx].wpndat.fire_event_delta_time += 2.5f;
        } else if (f16ptr0->selected_wpn_id == 231) {
            player_data[idx].mdm.wpn_sel = (char) AIM7F;
            player_data[idx].wpndat.fire_event_delta_time += 2.5f;
        } else if (f16ptr0->selected_wpn_id == 232) {
            player_data[idx].mdm.wpn_sel = (char) AIM7M;
            player_data[idx].wpndat.fire_event_delta_time += 2.5f;
        } else if (f16ptr0->selected_wpn_id == 215) {
            player_data[idx].mdm.wpn_sel = (char) AIM9J;
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        } else if (f16ptr0->selected_wpn_id == 216) {
            player_data[idx].mdm.wpn_sel = (char) AIM9M;
            player_data[idx].wpndat.fire_event_delta_time += 20.3f;
        /* Bombs, Rockets, Mines */
        } else if (f16ptr0->selected_wpn_id == 2) {
            player_data[idx].mdm.wpn_sel = (char) M36A;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 101) {
            player_data[idx].mdm.wpn_sel = (char) MK106;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 5) {
            player_data[idx].mdm.wpn_sel = (char) BDU33;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 16) {
            player_data[idx].mdm.wpn_sel = (char) BDU50;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id >= 30 && f16ptr0->selected_wpn_id <= 33) {
            player_data[idx].mdm.wpn_sel = (char) BSU49;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 20 || f16ptr0->selected_wpn_id == 21) {
            player_data[idx].mdm.wpn_sel = (char) MK82;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 22 || f16ptr0->selected_wpn_id == 23) {
            player_data[idx].mdm.wpn_sel = (char) MK82SE;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 24 || f16ptr0->selected_wpn_id == 25) {
            player_data[idx].mdm.wpn_sel = (char) M82BR;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id >= 34 && f16ptr0->selected_wpn_id <= 37) {
            player_data[idx].mdm.wpn_sel = (char) BDU50;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 26) {
            player_data[idx].mdm.wpn_sel = (char) MK84;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 27) {
            player_data[idx].mdm.wpn_sel = (char) M84BR;
				player_data[idx].wpndat.ag_sel = 1;
        } else if (f16ptr0->selected_wpn_id == 44 || f16ptr0->selected_wpn_id == 45) {
            player_data[idx].mdm.wpn_sel = (char) MK20;
				player_data[idx].wpndat.ag_sel = 1;
        /* AG Missiles */
        } else if (f16ptr0->selected_wpn_id == 121) {
            player_data[idx].mdm.wpn_sel = (char) MAVRCK;
            player_data[idx].wpndat.fire_event_delta_time += 625.3f;
        } else {
			  player_data[idx].mdm.wpn_sel = (char) 0;
		  }
    } else if (trigger_code == AIM9TRIG && 
        f16ptr0->fire_gnp_time != 0 &&
        player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
        player_data[idx].wpndat.weapon_release = True;
        player_data[idx].mdm.wpn_sel = (char) AIM9M;
        player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
//        ref_time = wpntime3(f16ptr0->msghd.gps_time);
//        player_data[idx].wpndat.fire_event_time = gnptime(player_data[idx].wpndat.fe_gnptime, f16ptr0->msghd.gps_time);
//        player_data[idx].wpndat.fire_event_delta_time = (float) player_data[idx].wpndat.fire_event_time - ref_time;

        /* Bomb discrete used for A-A testing */
    /* } else if (trigger_code == AIM120TRIG && 
        f16ptr0->fire_gnp_time != 0 &&
        player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
        player_data[idx].wpndat.weapon_release = True;
        player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
        player_data[idx].mdm.wpn_sel = (char) AIM120B;*/
        /* end test code */
    } else if (trigger_code == BOMBTRIG && 
        f16ptr0->fire_gnp_time != 0 &&
        player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
        player_data[idx].wpndat.weapon_release = true;
        player_data[idx].mdm.wpn_sel = (char) MK82;
        player_data[idx].bomdat.bom_index = 4;
        player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
 //       ref_time = wpntime3(f16ptr0->msghd.gps_time);
//        player_data[idx].wpndat.fire_event_time = gnptime(player_data[idx].wpndat.fe_gnptime, f16ptr0->msghd.gps_time);
//        player_data[idx].wpndat.fire_event_delta_time = (float) player_data[idx].wpndat.fire_event_time - ref_time;
    } else if (trigger_code == AIM7TRIG && 
        f16ptr0->fire_gnp_time != 0 &&
        player_data[idx].wpndat.fe_gnptime != f16ptr0->fire_gnp_time) {
        player_data[idx].wpndat.aim7_eject = true;
        player_data[idx].mdm.wpn_sel = (char) AIM7M;
        player_data[idx].wpndat.fe_gnptime = f16ptr0->fire_gnp_time;
    }

    player_data[idx].wpndat.weapon_mode = f16ptr0->rdr_mode_select;
    if (player_data[idx].wpndat.weapon_mode == 6) {
        player_data[idx].wpndat.aim7_dogfight = true;
        player_data[idx].wpndat.weapon_mode = 3;
    }
    if (player_data[idx].wpndat.weapon_mode == 3 ||
        player_data[idx].wpndat.weapon_mode == 2 ||
        player_data[idx].wpndat.aim7_dogfight) {
			_genutil->set_az_el(f16ptr0->seeker_az, &radar_az,
            &player_data[idx].mdm.seeker_az);
        _genutil->set_az_el(f16ptr0->seeker_el, &radar_el,
            &player_data[idx].mdm.seeker_el);

    } else {
        player_data[idx].mdm.seeker_az = 0;
        player_data[idx].mdm.seeker_el = 0;
    }



    player_data[idx].mdm.wpn_sel = (char) player_data[idx].mdm.wpn_sel;


    if (/*player_data[idx].wpndat.aim7_eject ||*/
        player_data[idx].wpndat.gun_trigger ||
        player_data[idx].wpndat.weapon_release)
        wpnfired = true;



    return wpnfired;

}

void ConvertDAT_IDDS::WriteRICSothrFile()
{
	bool m_fNotEndOfFile[MAXAC];
	bool m_fNotDone;
//	unsigned char tmp[100];
	message_18_pod m18[MAXAC];
	unsigned int m_currentHunsecs = 0;
	unsigned int m_currentFileHunsecs;
	streampos othrrec;
	int i;

	m_fNotDone = true;
	for (i = 0; i < MAXAC; i++) {
		m_fNotEndOfFile[i] = true;
	}


	for (i = 0; i < numpods; i++) {
		if (m_fNotEndOfFile[i]) {
			do {
				othrrec = infile_othr[i].tellg();
				infile_othr[i].read((char *) &m18[i].sync, sizeof (message_18_pod));
		
				if (infile_othr[i].fail()) {
					m_fNotEndOfFile[i] = false;
				}
		
				m_currentFileHunsecs = _genutil->GpsTimeOfWeek((unsigned char *) &m18[i].gps_time[0]);
				//this_time = cur_gps - start_time;
   			//if (m_currentFileHunsecs > m_currentHunsecs) {
				//	infile_othr[i].seekg(othrrec);
				//}

				dat18file.write((char *) &m18[i].sync, 100);
			} while (m_fNotEndOfFile[i]);
		}
	}		

}

void ConvertDAT_IDDS::TimeSearch()
{
	int cur_gps = 0;
	int last_gps = 0;
	int i;
	streampos dat_rec;
	message_17_pod dattmp;
	message_29_pod dat29tmp;
	bool not_done_here;
	unsigned short msghd;
	
	cur_time = nvStartOfMissionMinutes * 60;

	notdone = false;		 
	for (i = 0; i < numpods; i++) {
		if (not_end_of_datfile[i]) {
			notdone = true;
			not_done_here = true;
			do {
				dat_rec = infile[i].tellg();
				infile[i].read((char *) &msghd, 2);
				infile[i].read((char *) &msghd, 2);
				if ((msghd & 0x0ff0) == 0x0110) {
					infile[i].read((char *) &dattmp.gps_time[0], sizeof (message_17_pod) - 4);
				} else if ((msghd & 0x0ff0) == 0x01d0) {
					infile[i].read((char *) &msghd, 2);
					infile[i].read((char *) &dat29tmp.msghd.gps_time[0], sizeof (message_29_pod) - 6);
				}
				if (infile[i].fail()) {
					not_end_of_datfile[i] = false;
				}
		
				start_time = _genutil->GpsTime(msg4, &dattmp.gps_time[0]);
				cur_gps = msg4->hrs * 3600 + msg4->min * 60;
   			if (cur_gps > cur_time) {
					infile[i].seekg(dat_rec);
					not_done_here = false;
				}
			} while (not_done_here && not_end_of_datfile[i]);
		}
	}		
	cur_time = start_time - 10;

}

bool ConvertDAT_IDDS::ThreatLaunch(int idx, int thtsig)
{
	int j;
	int sim_slot;
	bool wpnfired;
	short wtype;

	sim_slot = -1;
	wpnfired = false;

	for (j = 0; j < MAXSIMS; j++) {
		if (sim_db[j].stat == 0) {
			sim_slot = j;
			wpnfired = true;
			break;
		}
	}
	if (sim_slot > -1) {
		wtype = ConvertDAT_IDDS::Polygone2ACMI(thtsig);
		sim_db[sim_slot].wpn = wtype + 180; //threat_player_data[idx].thtdm.tht_type + 180;
		sim_db[sim_slot].wpn_group = (char) SAM;
		sim_db[sim_slot].id = idx + 101;
		sim_db[sim_slot].stat = SIM_REQUEST;
		sim_db[sim_slot].tgt = threat_player_data[idx].thtdm.ftr_trk - 1;
	}
	ThtSimActv = wpnfired || ThtSimActv;
	return wpnfired;
}

short ConvertDAT_IDDS::Polygone2ACMI(int tsig)
{
	short ttype = 255;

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
			break;
		case FANSONGCE:
			// SA2-CE
			ttype = 2;
			break;
		case WILDCARD:
			break;
		case LOWBLOW:
			// SA-3
			ttype = 3;
			break;
		case PATHAND:
			// SA-4
			ttype = 5;
			break;
		case SQUAREPAIR:
			// SA-5
			ttype = 7;
			break;
		case STRAIGHTFLUSH:
			// SA-6
			ttype = 8;
			break;
		case LANDROLL:
			// SA-8
			ttype = 10;
			break;
		case FIRECAN:
			ttype = 32;
			break;
		case FLAPWHEEL:
			ttype = 33;
			break;
		case GUNDISH:
			ttype = 31;
			break;
		case DOGEAR:
			// SA-13
			ttype = 16;
			break;
		case HOTSHOT:
			ttype = 26;
			break;
		case PEELGROUP:
			// SA-N-1
			ttype = 4;
			break;
		case HEADLIGHT:
			// SA-N-3A
			ttype = 4;
			break;
		case POPGROUP:
			// SA-N-4
			ttype = 6;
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


// Correct for F16 wing twist
void ConvertDAT_IDDS::WingTwistCorrect(double w[], int idx)
{	
	int i;
	unsigned short selected_station = player_data[idx].wpndat.selected_station;
	float alt = _genutil->AltCalc(player_data[idx].mdm.pos[0], player_data[idx].mdm.pos[1], player_data[idx].mdm.pos[2]);
	float tas = player_data[idx].mdm.true_airspeed;
	float mach = (float) (player_data[idx].mdm.mach/100.0);
	double adr, yaw, pitch, roll;
	double q0, x1, x2, x3, ax, ay, az;
	double syaw, cyaw, sroll, croll, spitch, cpitch;
	double a[3][3], gg[3];

	/*If weapon station selected is 1, 2, 8 or 9, then correct for wing twist*/
	if (selected_station <= 2 || selected_station >= 8) {

		/* Wing twist correction only when mach is >= .7 and altitude is below 16000 */
		if (mach >= 0.7 && alt <= 16000) {
			/*AIR DENSITY RATIO*/
			adr = 1.0 - alt*2.7778E-5;
			if (alt < 5000) alt = 5000;
			q0 = adr*tas*tas;
			x1 = alt*q0;
			x2 = q0/(5.0e-7 * alt + (mach - 0.95)*(mach - 0.95));
			x3 = q0;
			
			if (selected_station == 2 || selected_station == 8) {
				yaw = (9.1939e-4 + q0*2.2342e-9 - mach*5.1949e-3 + alt*1.1574e-7) * PI;
				pitch = (-8.621e-4 + x1*1.6344e-13 - x2*4.5192e-11 - x3*5.7794e-9 - x1*x1*1.0151e-23 -
					x1*x2*3.4333e-21 + x1*x3*2.8356e-19 - x2*x2*6.4807e-20 + x2*x3*6.6264e-17 -
					x3*x3*5.5918e-15) * PI;
				roll = (1.6007e-2 - q0*1.708e-8 - mach*9.6811e-3 + alt*4.2957e-7) * PI;
			} else {
				yaw = (2.62e-5 - q0*2.5779e-9 - mach*6.9856e-4 + alt*8.6056e-9) * PI;
				pitch = (-3.43211e-3 + x1*1.5449e-13 - x2*9.295e-11 - x3*7.9089e-9 - x1*x1*2.8329e-23 -
					x1*x2*1.1256e-20 + x1*x3*1.1108e-18 + x2*x2*7.2928e-21 + x2*x3*1.2439e-16 -
					x3*x3*8.2794e-15) * PI;
				roll = (9.4586e-3 - q0*5.1071e-8 + mach*1.2032e-2 - alt*2.0799e-7) * PI;
			}

			if (yaw > 0.005235)
				yaw = .005235;
			else if (yaw < -0.005235)
				yaw = -0.005235;

			if (selected_station >= 5) {
				roll = -roll;
				yaw = -yaw;
			}

			syaw = sin(yaw);
			cyaw = cos(yaw);
			sroll = sin(roll);
			croll = cos(roll);
			spitch = sin(pitch);
			cpitch = cos(pitch);
			
			a[0][0] = cpitch*cyaw;
			a[0][1] = cpitch*syaw;
			a[0][2] = -spitch;
			a[1][0] = -syaw*croll + spitch*cyaw*sroll;
			a[1][1] = croll*cyaw + sroll*spitch*syaw;
			a[1][2] = sroll*cpitch;
			a[2][0] = syaw*sroll + spitch*cyaw*croll;
			a[2][1] = -sroll*cyaw + croll*spitch*syaw;
			a[2][2] = croll*cpitch;
			for (i = 0; i < 3; i++)
				gg[i] = a[0][i] *w[0] + a[1][i]*w[1] + a[2][i]*w[2];

			if (selected_station == 1) {
				ax = 0.99863*gg[0] - 0.052336*gg[1];
				ay = -gg[2];
				az = 0.0523363*gg[0] + .99863*gg[1];
			} else if (selected_station == 9) {
				ax = 0.99863*gg[0] + 0.052336*gg[1];
				ay = gg[2];
				az = 0.0523363*gg[0] - .99863*gg[1];
			} else {
				ax = 0.99863*gg[0] - 0.052336*gg[2];
				ay = gg[1];
				az = 0.0523363*gg[0] + .99863*gg[2];
			}
		} else {
			if (selected_station == 1) {
				ax = 0.99863*w[0] - 0.052336*w[1];
				ay = -w[2];
				az = 0.0523363*w[0] + .99863*w[1];
			} else if (selected_station == 9) {
				ax = 0.99863*w[0] + 0.052336*w[1];
				ay = w[2];
				az = 0.0523363*w[0] - .99863*w[1];
			} else {
				ax = 0.99863*w[0] - 0.052336*w[2];
				ay = w[1];
				az = 0.0523363*w[0] + .99863*w[2];
			}
		}
	} else {
		ax = .99863*w[0] + .052336*w[2];
		ay = w[1];
		az = -0.052336*w[0] + 0.99863*w[2];
	}

	w[0] = ax;
	w[1] = ay;
	w[2] = az;

}

void ConvertDAT_IDDS::set_pos(unsigned short temp, long *wd, float weight)
{
    unsigned short isign = (temp & 0x8000);

    temp = (temp & 0x7fff);
    if (isign != 0)
        temp -= 16384;
    *wd = (long) (temp * weight);
}


void ConvertDAT_IDDS::set_pos(unsigned short temp, float *wd, float weight)
{
    unsigned short isign = (temp & 0x8000);

    temp = (temp & 0x7fff);
    if (isign != 0)
        temp -= 16384;
    *wd = (temp * weight);
}

/*
 * NAME: wpntime3
 * AUTHOR: Steve Frye
 * DATE: 7/16/98
 * PURPOSE: convert pod gps time to milliseconds
 *
 * INPUTS: int tm[] - gps time from dlp 
 *
 * OUTPUTS: int wpntime3 - gps time in milliseconds
 *
 * GLOBALS: none
 *
 * LOCALS: none
 *
 * FUNCTIONS CALLED: none
 *
 *  REVISION HISTORY:
 *  000 - Steve Frye, 10/6/97, AARI program
 *          Module created
 *
 *
 */

unsigned long ConvertDAT_IDDS::wpntime3(unsigned short time_in[])
{
    unsigned long tm[2];
	unsigned long retval;

    tm[0] = ((unsigned long)time_in[0] * 0x10000) + time_in[1];
    tm[1] = ((unsigned long)time_in[2] * 0x10000) + time_in[3];
	retval = (unsigned long) (tm[1]/21474836.48);
	retval += (tm[0]*100);
    
    return (retval * 10);
}

/*
 *  NAME:  gnptime.c                    
 *  DATE: 5/23/00
 *  AUTHOR: Steve Frye
 *
 *  PURPOSE:
 *
 *     Decode the GNP time of a weapon shot from message 29
 *      and return time of event in milliseconds
 *
 *
 *
 *  REVISIONS:
 *      000 - Steve Frye, 5/23/00, URITS program
 *              Module created
 */

unsigned long ConvertDAT_IDDS::gnptime(unsigned short gnp_time_in, unsigned short msg_time_in[])
{
    unsigned long secs;
    unsigned int msecs;
    unsigned char fenibble;         /* Fire Event Nibble */
    unsigned char sownibble;        /* Second of the Week Nibble */

    fenibble = (unsigned char) (gnp_time_in >> 12);
    secs = msg_time_in[0] *0x10000 + msg_time_in[1];
    sownibble = (unsigned char) secs & 0x0f;

    if (fenibble != sownibble) {
        secs = secs & 0xfffffff0;
        secs += fenibble;
        if ((fenibble == 0) && (sownibble > 13)) {
            /* roll over */
            secs += 16;
        } else if ((sownibble == 0) && (fenibble == 15)) {
            /* roll over */
            secs -= 16;
        }
    }

    msecs = gnp_time_in & 0xfff;

    return (secs * 1000 + msecs);
}

bool ConvertDAT_IDDS::f5ss0(message_29_gen * msg, int idx)
{
	bool wpnfired = false;
	return wpnfired;
}
