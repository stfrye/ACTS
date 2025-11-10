// ConvertACMI_IDDS.cpp: implementation of the ConvertACMI_IDDS class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "ConvertACMI_IDDS.h"
#include "Eceflib.h"
#include "GenUtil.h"
#include "AfxSock.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ConvertACMI_IDDS::ConvertACMI_IDDS()
{
	_ds_teq = new ds_teq;
	_write_idds = new write_IDDS;
	msg4 = new ds_message4;
}

ConvertACMI_IDDS::~ConvertACMI_IDDS()
{
	delete _ds_teq;
	delete _write_idds;
	delete msg4;
}

void ConvertACMI_IDDS::ProcessData(int numfiles, char outfilename[])
{
	rpt_buffer rptbuf;
	rpt_buffer rptbuf2;
	mission_data_header msnhd; 
	int bufptr;
	int rpt_bytes;
	int i;
	short numwords;
	int msnhd_bufptr;
	streampos pos1;
	GenUtil *_genutil = new GenUtil;

	memset(&rptbuf, 0, sizeof(rptbuf));
	memset(&rptbuf2, 0, sizeof(rptbuf2));
	// Open data files
	if (ConvertACMI_IDDS::OpenFiles(outfilename)) {
		ConvertACMI_IDDS::InitData();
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
		rptbuf.rpt_data[rpt_index].offset = ConvertACMI_IDDS::CreateMissionData(rptbuf);
		char *record_buffer = new char[1460 + 952*numpods];
		notdone = true;
		do {
			bufptr = 12;
			rpt_bytes = 12;
			for (i = 0; i < 10; i++) {
				numwords = 0;
				msnhd_bufptr = bufptr;
				bufptr += 4;
				numwords += ConvertACMI_IDDS::WriteMessage4(&record_buffer[bufptr], bufptr);
				ConvertACMI_IDDS::DatFileProc();
				numwords += ConvertACMI_IDDS::WriteMessage3(&record_buffer[bufptr], bufptr);
				//if (wpn_data)
				//	numwords += ConvertACMI_IDDS::WriteMessage15(&record_buffer[bufptr], bufptr);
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
			if (rpt_bytes >= 1460 + 952*numpods) {
				printf("rpt_bytes = %d\n", rpt_bytes);
			}	
		
		} while (notdone);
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
		
		// Free memory
		delete[] record_buffer;
		//ConvertACMI_IDDS::DeleteBuffers();
	}

	delete _genutil;
	
	// Close data files
	for (i = 0; i < numpods; i++)
		infile[i].close();
	rptfile.close();
	msnfile.close();
	_ds_teq->Close_File();

}

void ConvertACMI_IDDS::InitData()
{
	Eceflib * _eceflib = new Eceflib;
	int i;

	
	lat_rad = (msndat.range_ctr_lat /180)*PI;
	lon_rad = (msndat.range_ctr_long /180)*PI;
	range_floor = msndat.range_ctr_alt;
	alt_met = (int)(range_floor * FEET_TO_METERS);
	_eceflib->ecef_ltp_matrix(lat_rad, lon_rad, elm);
	_eceflib->geo_ecef_convert(lat_rad, lon_rad, range_floor, origin_ecef);
	origin_ecef[0] = origin_ecef[0] * METERS_TO_FEET;
	origin_ecef[1] = origin_ecef[1] * METERS_TO_FEET;
	origin_ecef[2] = origin_ecef[2] * METERS_TO_FEET;
	bool found_time = false;
	delete _eceflib;
	//wpn_shmem.simset.hfloor = range_floor;
	//wpn_shmem.simset.tnhlng = tan(lon_rad/2);
	//wpn_shmem.simset.tnhlat = tan(lat_rad/2);

	
	for (i = 0; i < MAXSIMS; i++) {
		sim_db[i].stat = 10;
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
	}
	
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
		player_data[i].mdm.wpn_sel = 23;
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
		player_data[i].partdat.spare1 = 0x00010102;
		player_data[i].partdat.spare2 = 0x00000019;
		not_end_of_datfile[i] = true;
	}
	
	//num_missions = 1 + msn2 + msn3;
	
	ept_base = 0x4000;
	ept_index = 0;
	rpt_index = 0;
	ept_offset = 1;
	

	//sim_active = False;
	file_idx = 0;
	do {
		for (i = 0; i < numpods; i++) {
			infile[i].read((char *) &dat[i], sizeof (acmi_record));
			if (infile[i].fail()) {
				not_end_of_datfile[i] = false;
			} else {
				file_idx = ConvertACMI_IDDS::rec_compare(dat[file_idx], dat[i], file_idx, i);
			}
		}
		start_time = ConvertACMI_IDDS::GpsTime(msg4, &dat[file_idx].secs);
		if (start_time > 360000 && start_time < 60480000) {
			found_time = True;
		}
	} while (! found_time);	
	cur_time = start_time - 10;
	
		

}


bool ConvertACMI_IDDS::OpenFiles(char filename[])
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

	return no_file_err;

}

int ConvertACMI_IDDS::CreateMissionData(rpt_buffer& rptbuf)
{
	int bufptr = 16;
	int numwords;
	int rpt_bytes = 0;
	int msnhd_bufptr;
	record_header rechd;
	mission_data_header msnhd; 
	streampos pos1;


	char *record_buffer = new char[1460 + 952*numpods];

	memset(record_buffer, 0, 1460 + 952*numpods);
	
	numwords = 0;
	numwords += ConvertACMI_IDDS::WriteMessage4(&record_buffer[bufptr], bufptr);
	//numwords += ConvertACMI_IDDS::WriteMessage3(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteMessage1(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteMessage6(&record_buffer[bufptr], bufptr, numpods, player_data);
	//numwords += ConvertACMI_IDDS::WriteMessage13(&record_buffer[bufptr], bufptr);
	numwords += _write_idds->WriteEom(&record_buffer[bufptr], bufptr);
	msnhd.words = htons(numwords);
	numwords += _write_idds->WriteAudio(&record_buffer[bufptr], bufptr);
	//bufptr += 48;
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
		numwords += ConvertACMI_IDDS::WriteMessage4(&record_buffer[bufptr], bufptr);
		ConvertACMI_IDDS::DatFileProc();
		if (i == 2) {
			numwords += _write_idds->WriteMessage1(&record_buffer[bufptr], bufptr);
			numwords += _write_idds->WriteMessage6(&record_buffer[bufptr], bufptr, numpods, player_data);
		} else {
			numwords += ConvertACMI_IDDS::WriteMessage3(&record_buffer[bufptr], bufptr);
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


int ConvertACMI_IDDS::WriteMessage3(char *epptr, int& bufptr)
{
	int i;
	int j;
	ds_message_header dsmsghd;
	ds_maneuver_data_msg mdm;
	short numwords = 2 + (22*numpods);
	unsigned long *pdata;
	unsigned long *mdata;
	
	dsmsghd.msg_id = 3;
	dsmsghd.blocks = numpods;
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);

	for (i = 0; i < dsmsghd.blocks; i++) {
		memcpy(&mdm.spare1, &player_data[i].mdm.spare1, 88);
		/*if (i > 0)
			txtfile << "           : ";
		else {
			sprintf(textline, "%02d:%02d:%02d.%02d", msg4->hrs, msg4->min, msg4->sec, msg4->hunsec);
			txtfile << textline;
		}
		sprintf(textline, "AC%d %12.2f  %12.2f  %12.2f  %6.2f  %6.2f  %6.2f", i,
			player_data[i].mdm.pos[0],player_data[i].mdm.pos[1],player_data[i].mdm.pos[2],
			player_data[i].mdm.heading,player_data[i].mdm.pitch,player_data[i].mdm.roll);
		txtfile << textline << endl;*/

		/*if (ADDS_format) {
			GenUtil.ConvertIEEE_to_ADDS(&mdm.pos[0]);
			GenUtil.ConvertIEEE_to_ADDS(&mdm.pos[1]);
			GenUtil.ConvertIEEE_to_ADDS(&mdm.pos[2]);
			GenUtil.ConvertIEEE_to_ADDS(&mdm.heading);
			GenUtil.ConvertIEEE_to_ADDS(&mdm.pitch);
			GenUtil.ConvertIEEE_to_ADDS(&mdm.roll);
		}*/
		mdm.stat_bits = 0;//player_data[i].mdm.stat_bits;
		mdm.wpn_bits = player_data[i].mdm.wpn_bits;
		mdm.haz_bits = player_data[i].mdm.haz_bits;
		mdm.tone = player_data[i].mdm.tone;
		mdm.acmi_int = player_data[i].mdm.acmi_int;
		mdm.itrace = player_data[i].mdm.itrace;
		mdm.acnum = player_data[i].mdm.acnum;
		for (j = 0; j < 3; j++) {
			mdata = (unsigned long *) &mdm.pos[j];
			pdata = (unsigned long *) &player_data[i].mdm.pos[j];
			*mdata = htonl(*pdata);
		}
		mdata = (unsigned long *) &mdm.heading;
		pdata = (unsigned long *) &player_data[i].mdm.heading;
		*mdata = htonl(*pdata);
		mdata = (unsigned long *) &mdm.pitch;
		pdata = (unsigned long *) &player_data[i].mdm.pitch;
		*mdata = htonl(*pdata);
		mdata = (unsigned long *) &mdm.roll;
		pdata = (unsigned long *) &player_data[i].mdm.roll;
		*mdata = htonl(*pdata);
		mdm.aoa = htons(player_data[i].mdm.aoa);
		mdm.aos = htons(player_data[i].mdm.aos);
		mdm.dive_angle = htons(player_data[i].mdm.dive_angle);
		mdm.yaw = htons(player_data[i].mdm.yaw);
		mdm.acc = htons(player_data[i].mdm.acc);
		mdm.mach = htons(player_data[i].mdm.mach);
		mdm.true_airspeed = htons(player_data[i].mdm.true_airspeed);
		mdm.indicated_airspeed = htons(player_data[i].mdm.indicated_airspeed);
		mdm.rate_of_climb = htons(player_data[i].mdm.rate_of_climb);
		mdm.x_vel = htons(player_data[i].mdm.x_vel);
		mdm.y_vel = htons(player_data[i].mdm.y_vel);
		mdm.z_vel = htons(player_data[i].mdm.z_vel);
		for (j = 0; j < 4; j++) 
			mdm.inv[j] = htons(player_data[i].mdm.inv[j]);
		mdm.radar_az = htons(player_data[i].mdm.radar_az);
		mdm.radar_el = htons(player_data[i].mdm.radar_el);
		mdm.seeker_az = htons(player_data[i].mdm.seeker_az);
		mdm.seeker_el = htons(player_data[i].mdm.seeker_el);
		mdm.prf_tone = htons(player_data[i].mdm.prf_tone);
		mdm.dir_find_el = htons(player_data[i].mdm.dir_find_el);
		mdm.dir_find_az = htons(player_data[i].mdm.dir_find_az);
		mdm.optimum_dive_angle = htons(player_data[i].mdm.optimum_dive_angle);
		mdm.ac_tgt = player_data[i].mdm.ac_tgt;
		mdm.wpn_sel = player_data[i].mdm.wpn_sel;
		mdm.radar_mode = player_data[i].mdm.radar_mode;
		memcpy(epptr + 4 + (i*88), &mdm.spare1, 88);
	}

	bufptr += numwords*4;	
	
	unsigned int vert_parity = _write_idds->VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}

int ConvertACMI_IDDS::WriteMessage4(char *epptr, int& bufptr)
{

	ds_message_header dsmsghd;
	short numwords = 3;
	
	dsmsghd.msg_id = 4;
	dsmsghd.blocks = 1;
	dsmsghd.words = numwords;
	if ((msg4->hunsec += 10) > 99) {
		msg4->hunsec -= 100;
		if ((msg4->sec += 1) > 59) {
			msg4->sec = 0;
			if ((msg4->min += 1) > 59) {
				msg4->min = 0;
				if ((msg4->hrs += 1) > 23) msg4->hrs = 0;
			}
		}
	}
	cur_time += 10;
	bufptr += numwords*4;	
	unsigned int vert_parity = _write_idds->VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	memcpy(epptr + 4, &msg4->hrs, 4);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	
	return (numwords);

}


int ConvertACMI_IDDS::WriteMessage15(char *epptr, int& bufptr)
{
	int i;
	int j = 0;
	int xtra = 0;
	int bytes = 0;
	ds_message_header dsmsghd;
	ds_message15 msg15;
	ds_message15_subformats ds15_sf[MAXSIMS];
	char *ptr;
		
	for (i = 0; i < MAXSIMS; i++) {
		if (sim_db[i].stat != 10) {
			if (i > 5) printf("i > 5\n");
			if (sim_db[i].wpn_group == LGB) {
				/* LGB processing */
			} else {
				msg15.wdat[j].wpn_type = (unsigned char) sim_db[i].wpn;
				msg15.wdat[j].launcher_id = (unsigned char) sim_db[i].id;
				msg15.wdat[j].tgt_id = (unsigned char) sim_db[i].tgt;
				msg15.wdat[j].sim_id = (unsigned char) (i + 1);
				if (sim_db[i].stat == 2) {
					msg15.wdat[j].xpos = 0;
					msg15.wdat[j].ypos = 0;
					msg15.wdat[j].zpos = 0;
					msg15.wdat[j].miss1 = (unsigned char) sim_db[i].reason1;
					msg15.wdat[j].miss2 = (unsigned char) sim_db[i].reason2;
					msg15.wdat[j].miss3 = (unsigned char) sim_db[i].reason3;
					
				} else {
					if (sim_db[i].wpn_group == AAGUN || 
						sim_db[i].wpn_group == AGGUN ||
						sim_db[i].wpn_group == AAA) {
							
					} else {
						msg15.wdat[j].xpos = sim_db[i].x;
						msg15.wdat[j].ypos = sim_db[i].y;
						msg15.wdat[j].zpos = sim_db[i].z;
						if (sim_db[i].stat == 1 ||
							sim_db[i].stat == 2) {
							msg15.wdat[j].miss1 = (unsigned char) sim_db[i].reason1;
							msg15.wdat[j].miss2 = (unsigned char) sim_db[i].reason2;
							msg15.wdat[j].miss3 = (unsigned char) sim_db[i].reason3;
							msg15.wdat[j].sim_stat = 2;
							if (sim_db[i].reason1 == 0) msg15.wdat[j].sim_stat = 1;	
							msg15.wdat[j].pk = (short) sim_db[i].tactical_pk; 
						} else {
							msg15.wdat[j].sim_stat = 0;
						}
							
						msg15.wdat[j].sf_id = 0;
						msg15.wdat[j].sf_word_length = 0;
								
						if (sim_db[i].wpn_group == AAGUN ||
							sim_db[i].wpn_group == AAA) {
							xtra++;
							msg15.wdat[j].sf_id = 4;
							msg15.wdat[j].sf_word_length = 1;
							if (sim_db[i].stat == FINAL_RESULTS) {
								/* pack gun hits in subformat 4 */
							}

						} else if (sim_db[i].wpn_group == ARM) {
							if (sim_db[i].wpn == HARM) {
								xtra += 2;
								msg15.wdat[j].sf_id = 3;
								msg15.wdat[j].sf_word_length = 2;
							}
								
						} else if (sim_db[i].wpn_group == AGGUN) {
							/* pack Air to ground gun results in subformat 1 */
						} else if (sim_db[i].wpn_group == SAM) {
							/* Pack SAM results in subformat 5 */
									
						} else if (sim_db[i].wpn_group == LRRAD) {
							/* Pack Long range results in subformat 2 */
						
						}		
					}
				}
			}
			j++;
			if (sim_db[i].stat == 1 ||
				sim_db[i].stat == 2) {
				sim_db[i].stat = 10;
				sim_db[i].missile_id = 0;
				sim_db[i].id = 0;
				sim_db[i].tgt = 0;
				sim_db[i].wpn = 0;
				sim_db[i].tactical_pk = 0;
				sim_db[i].reason1 = 0;
				sim_db[i].reason2 = 0;
			}	
		}
	}
		
	dsmsghd.msg_id = 15;
	dsmsghd.blocks = j;
	dsmsghd.words = 2 + (6*dsmsghd.blocks + xtra);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	ptr = epptr + 4;

	for (i = 0; i < dsmsghd.blocks; i++) {
		memcpy(ptr, &msg15.wdat[i].wpn_type, 24);
		ptr += 24;
		if (msg15.wdat[i].sf_id != 0) {
			if (msg15.wdat[i].sf_id == 1) {
				for (j = 0; j < msg15.wdat[i].sf_word_length; j++) {
					memcpy(ptr, &ds15_sf[i].sf1[j].target_id, 4);
					ptr += 4;
				}	
				
			} else if (msg15.wdat[i].sf_id == 2) {
				memcpy(ptr, &ds15_sf[i].sf2.missile_mode, 12);
				ptr += 12;
				
			} else if (msg15.wdat[i].sf_id == 3) {
				memcpy(ptr, &ds15_sf[i].sf3.pri_tgt, 8);
				ptr += 8;
				
			} else if (msg15.wdat[i].sf_id == 4) {
				memcpy(ptr, &ds15_sf[i].sf4.accum_hits, 4);
				ptr += 4;
				
			} else if (msg15.wdat[i].sf_id == 5) {
				memcpy(ptr, &ds15_sf[i].sf5.ttg, 4);
				ptr += 4;
				
			}
		}
	}
		
	bytes = (dsmsghd.words);
	bufptr += bytes*4;	
	
	return bytes;
}

void ConvertACMI_IDDS::DatFileProc()
{
	int cur_gps = 0;
	int i;
	short tas;
	ds_message4 gt;
	int j;
	bool new_data[MAXAC];
	streampos dat_rec;
	GenUtil * _gpsconv = new GenUtil;
	
	notdone = false;		 
	for (i = 0; i < numpods; i++) {
		new_data[i] = false;
		if (not_end_of_datfile[i]) {
			notdone = true;
			dat_rec = infile[i].tellg();
			infile[i].read((char *) &dat[i], sizeof (acmi_record));
		
			if (infile[i].fail()) {
				not_end_of_datfile[i] = false;
			}
		
			cur_gps = ConvertACMI_IDDS::GpsTime(&gt, &dat[i].secs);
			//this_time = cur_gps - start_time;
   			if (cur_gps > cur_time) {
				infile[i].seekg(dat_rec);
			} else {
				new_data[i] = true;
			}
		}
	}		

	for (i = 0; i < numpods; i++) {
		player_data[i].mdm.acnum = i + 1;
		player_data[i].mdm.stat_bits = 0;
		player_data[i].mdm.wpn_bits = 0;
		player_data[i].mdm.haz_bits = 0;
		player_data[i].mdm.acmi_int = 0;
		player_data[i].mdm.radar_az = 0;
		player_data[i].mdm.radar_el = 0;
		player_data[i].mdm.seeker_az = 0;
		player_data[i].mdm.seeker_el = 0;
		player_data[i].mdm.wpn_sel = 0;
		player_data[i].mdm.radar_mode = 0;
		player_data[i].mdm.lgb_desig = 0;
		for (j = 0; j < 4; j++){
			player_data[i].mdm.inv[j] = player_data[i].partdat.wpn_load[j];
		}
		
		if (!player_data[i].live) player_data[i].mdm.wpn_bits = 0x10;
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
				ConvertACMI_IDDS::trk_aid(i);
				bad_time[i]++;
				player_data[i].mdm.itrace = 19;
			}	
		} else {
			bad_time[i] = 0;
			player_data[i].mdm.itrace = 0;
			_gpsconv->GpsXyzFeet(&player_data[i].mdm.pos[0], &dat[i].x_pos, origin_ecef, &elm[0][0]);
			player_data[i].mdm.heading = (float) dat[i].heading;
			if (player_data[i].mdm.heading < 0)
				player_data[i].mdm.heading = 360 + player_data[i].mdm.heading;
			player_data[i].mdm.pitch = dat[i].pitch;
			player_data[i].mdm.roll = dat[i].roll;
			_gpsconv->GpsVelFeet(&player_data[i].mdm.x_vel, &dat[i].x_vel, &elm[0][0]);
			tas = _gpsconv->GpsTas(&player_data[i].mdm.x_vel);
			player_data[i].mdm.true_airspeed = tas * 3600 / 6015;
			_gpsconv->GpsVelFeet(&player_data[i].x_acc, &dat[i].x_acc, &elm[0][0]);
			player_data[i].heading_rate = (short) dat[i].p_attitude_rate;
			player_data[i].roll_rate = (short) dat[i].q_attitude_rate;
			player_data[i].pitch_rate = (short) dat[i].r_attitude_rate;
			//player_data[i].time_stamp_hsec = dsgpstime2(dat[i].gps_time);
			ConvertACMI_IDDS::trk(i);
			
		}
	}
	delete _gpsconv;
}

int ConvertACMI_IDDS::GpsTime(ds_message4 *gt, unsigned int tm[])
{
	int tmp = 0;

	gt->hrs = (tm[0]/3600) % 24;
	tmp = tm[0] % 3600;
	gt->min = tmp/60;
	gt->sec = tmp % 60;
	gt->hunsec = tm[1];
	return (tm[0]*100 + gt->hunsec);
	
}    // End ConvertACMI_Idds::GpsTime()

int ConvertACMI_IDDS::rec_compare(acmi_record& msg_acmi_new, acmi_record& msg_acmi_cur, int idx, int curidx)
{
	int newidx = idx;
	if ((msg_acmi_cur.secs*100 +  msg_acmi_cur.hunsecs)
		> ( msg_acmi_new.secs*100 +  msg_acmi_new.hunsecs)) {
		newidx = curidx;	
	}

	return newidx;
}


void ConvertACMI_IDDS::trk(int acnum)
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

	double temp = -(player_data[acnum].ac_dcos[2][0]*((double)player_data[acnum].x_acc) +
		player_data[acnum].ac_dcos[2][1]*((double)player_data[acnum].y_acc) +
		player_data[acnum].ac_dcos[2][2]*(((double)player_data[acnum].z_acc) + 32.068));

	gee = (float) (4.0f*((float)player_data[acnum].mdm.acc)/5.0f -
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
		qc = (pow((m*m/5.0f + 1.0f), 3.5f) - 1.0) * ps;
	} else {
		qc = ps*(1.2*m*m*pow(7.2*m*m/(7.0*m*m - 1.0), 2.5) - 1.0);
	}
	ias = (float) (1479.1026* sqrt(pow((qc/ps + 1), 2/7) - 1));
	if ((qp = qc/ps) > 2.4) {
		ias = (float) ((.0380645 * qp + .94275) * ias);
	} else if (qp > 1.15) {
		ias = (float) (ias * (.009 * qp*qp - .0051 * qp + .9949));
	}	
	player_data[acnum].mdm.indicated_airspeed = (short) ias;					/* 002 */
	player_data[acnum].mdm.mach = (short) m*100;								/* 002 */

}


void ConvertACMI_IDDS::trk_aid(int acnum)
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

	ConvertACMI_IDDS::trk(acnum);
	
}

