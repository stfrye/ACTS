/*******************************************************************************
*                                                                              *
*                     THIS FILE IS UNCLASSIFIED                                *
*                                                                              *
*                                                                              *
*  U   U  N   N  CCCCC  L       AAA   SSSSS  SSSSS  I  FFFFF  I  EEEEE  DDD    *
*  U   U  NN  N  C      L      A   A  S      S      I  F      I  E      D  D   *
*  U   U  N N N  C      L      AAAAA  SSSSS  SSSSS  I  FFF    I  EEE    D   D  *
*  U   U  N  NN  C      L      A   A      S      S  I  F      I  E      D  D   *
*  UUUUU  N   N  CCCCC  LLLLL  A   A  SSSSS  SSSSS  I  F      I  EEEEE  DDD    *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*******************************************************************************/
/*
 * NAME: write_IDDS.cpp
 * AUTHOR: Steve Frye
 * DATE: 12/18/02
 * PURPOSE: implementation of the write_IDDS class. This file contains the 
 *				functions used to fill the message buffer for transmission to the 
 *				display subsystem.
 *
 * INPUTS: 
 *	
 * OUTPUTS:
 *
 *
 * GLOBALS:
 *
 * LOCALS:	
 *
 *			
 *
 * FUNCTIONS CALLED:
 *	Library functions:
 *
 *	Program functions: none
 *
 * CALLING CONVENTIONS:
 *	Called when a message needs to be built for the display subsystem
 *
 *	REVISION HISTORY:
 *	000 - Steve Frye, 12/18/02, URITS Polygone program
 *			Module created
 *
 *	001 - Steve Frye, 8/25/03, URITS
 *				Modified error in tmp array size.
 */
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "write_IDDS.h"
#include "AfxSock.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

write_IDDS::write_IDDS()
{
	for (int i = 0; i < 12; i++) {
		audhd[i].channel_data = htons((short) (i + 1));
		audhd[i].bytes = 0;
	}
	// Initialize equipment status array
	for (i = 0; i < 300; i++)
		rtcsta[i] = 'F';
	rtcsta[46] = 'R';
	rtcsta[70] = 'R';

	lcp = 0;


}

write_IDDS::~write_IDDS()
{

}

int write_IDDS::WriteMessage1(char *epptr, int& bufptr)
{
	int i;
	short numwords = 18;

	ds_message1 msg1;
	ds_message_header dsmsghd;
	dsmsghd.msg_id = 1;
	dsmsghd.blocks = 1; //num_missions;
	dsmsghd.words = htons(numwords);
	memset(&msg1, 0, sizeof (msg1));
	strcpy(msg1.mission_date, msndat.mission_date);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	memcpy(epptr + 4, msg1.mission_date, 8);
	for (i = 0; i < 1; i++) {
		msg1.msn_dat[i].red_kill_clr = msndat.kill_red;
		msg1.msn_dat[i].blue_kill_clr = msndat.kill_blue;
		msg1.msn_dat[i].dds_id = 0x00ff;
		msg1.msn_dat[i].rfpk = 0;
		msg1.msn_dat[i].msn_id = i + 1;
		msg1.msn_dat[i].mode = msndat.mode = 1;
		msg1.msn_dat[i].pk = 85;
		strcpy(msg1.msn_dat[i].msnnam, msndat.msnnam);
		if (i == 1) {
			strcat(msg1.msn_dat[i].msnnam, "-2");
		} else if (i == 2) {
			strcat(msg1.msn_dat[i].msnnam, "-3");
		}
		strcpy(msg1.msn_dat[i].msntxt, msndat.msnctlr);
		msg1.msn_dat[i].unclass = msndat.unclass = 1;
		memcpy(epptr + 12 + (i*56), &msg1.msn_dat[i].red_kill_clr, 56);
	}
	
	bufptr += numwords*4;	
	unsigned int vert_parity = write_IDDS::VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);

}


int write_IDDS::WriteMessage3(char *epptr, int& bufptr, players player_data[])
{
	int i;
	int j;
	int numpods = msndat.number_of_ac;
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
		mdm.stat_bits = player_data[i].mdm.stat_bits;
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
	
	unsigned int vert_parity = write_IDDS::VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}

int write_IDDS::WriteMessage4(char *epptr, int& bufptr, ds_message4 *msg4, int *cur_time)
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
	*cur_time += 10;
	bufptr += numwords*4;	
	unsigned int vert_parity = write_IDDS::VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	memcpy(epptr + 4, &msg4->hrs, 4);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	
	return (numwords);

}

int write_IDDS::WriteMessage6(char *epptr, int& bufptr, int numpods, players player_data[])
{
	int i;
	int j;
	ds_message_header dsmsghd;
	short numwords = 2 + 18*(numpods);
	participant_data pdat;
	
	dsmsghd.msg_id = 6;
	dsmsghd.blocks = numpods;
	dsmsghd.words = htons(numwords);
	
	memcpy(epptr, &dsmsghd.msg_id, 4);
	for (i = 0; i < dsmsghd.blocks; i++) {
		memcpy(&pdat.misn_id, &player_data[i].partdat.misn_id, PARTICIPANT_DATA_SIZE);
		pdat.misn_id = 1;
		pdat.pod_id = htons(player_data[i].partdat.pod_id);
		pdat.aii_desig = player_data[i].partdat.aii_desig;
		pdat.logical_player = htons(player_data[i].partdat.logical_player);
		pdat.ias_limit = htons(player_data[i].partdat.ias_limit);
		pdat.descent_limit = htons(player_data[i].partdat.descent_limit);
		for (j = 0; j < 4; j++) {
			pdat.wpn_type[j] = htons(player_data[i].partdat.wpn_type[j]);
			pdat.wpn_load[j] = htons(player_data[i].partdat.wpn_load[j]);
		}
		memcpy(epptr + 4 + (i*PARTICIPANT_DATA_SIZE),
			 &pdat.misn_id, PARTICIPANT_DATA_SIZE);
	}		 	 
		
	bufptr += numwords*4;	
		
	unsigned int vert_parity = write_IDDS::VerticalParity(epptr, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);

}

int write_IDDS::WriteMessage8(char *epptr, int &bufptr)
{
	ds_message_header dsmsghd;
	ds_message8 msg8;
	int numwords = 2 + msndat.number_of_tht*12;
	char tmp[4 + MAXTHT*48];								// R001
	int i;

	dsmsghd.msg_id = 8;
	dsmsghd.blocks = (unsigned char) msndat.number_of_tht;
	dsmsghd.words = numwords;
	memcpy(tmp, &dsmsghd.msg_id, 4);
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	for (i = 0; i < msndat.number_of_tht; i++) {
		msg8.thrdat[i].t_type = ((char) msndat.thtdata[i].thttype);
		msg8.thrdat[i].trait = msndat.thtdata[i].trait;
		msg8.thrdat[i].numgun = msndat.thtdata[i].numgunners;
		msg8.thrdat[i].t_id = i + 1;
		msg8.thrdat[i].msn_id = msndat.thtdata[i].msn_id;
		msg8.thrdat[i].sitenum = msndat.thtdata[i].sitenum;
		strncpy(msg8.thrdat[i].callsign, msndat.thtdata[i].thtcallsign, 4);
		msg8.thrdat[i].ew_wpn_load = msndat.thtdata[i].wpnload;
		msg8.thrdat[i].soc_wpn_load = msndat.thtdata[i].wpnload;
		msg8.thrdat[i].tdel_sec_srch = 0;
		msg8.thrdat[i].ewr_addr = 0;
		msg8.thrdat[i].msn_code = msndat.thtdata[i].thtcolor;
		msg8.thrdat[i].tx_pos = (msndat.thtdata[i].xpos);
		msg8.thrdat[i].ty_pos = (msndat.thtdata[i].ypos);
		msg8.thrdat[i].tz_pos = (msndat.thtdata[i].zpos);
		memcpy(tmp + 4 + i*48, &msg8.thrdat[i].t_type, 48);
		msg8.thrdat[i].ew_wpn_load = htons(msndat.thtdata[i].wpnload);
		msg8.thrdat[i].soc_wpn_load = htons(msndat.thtdata[i].wpnload);
		msg8.thrdat[i].logical_threat = htons(msndat.thtdata[i].logtht);
		msg8.thrdat[i].tx_pos = htonl(msndat.thtdata[i].xpos);
		msg8.thrdat[i].ty_pos = htonl(msndat.thtdata[i].ypos);
		msg8.thrdat[i].tz_pos = htonl(msndat.thtdata[i].zpos);
		memcpy(epptr + 4 + i*48, &msg8.thrdat[i].t_type, 48);
	}
	bufptr += numwords*4;
	unsigned int vert_parity = write_IDDS::VerticalParity(tmp, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}

int write_IDDS::WriteMessage13(char *epptr, int& bufptr)
{
	int i, j;
	ds_message13 msg13;
	ds_message13 rec13;
	short numwords = 12;
	
	rec13.msghd.msg_id = msg13.msghd.msg_id = 13;
	rec13.msghd.blocks = msg13.msghd.blocks = 10;
	rec13.msghd.words = htons(numwords);
	msg13.msghd.words = numwords;
	for (i = lcp, j = 0; j < 10; i++, j++){
		rec13.cin[j] = htons((short) (i + 1));
		rec13.stat[j] = htons((short) rtcsta[i]);
		msg13.cin[j] = i + 1;
		msg13.stat[j] = rtcsta[i];
	}
	if ((lcp += 10) >= 300) {
      lcp = 0;
	}
	bufptr += numwords*4;	
   
	unsigned int vert_parity = write_IDDS::VerticalParity((char *) &msg13.msghd.msg_id, numwords - 1);
	memcpy(epptr, &rec13, 44);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}

int write_IDDS::WriteMessage16(char *epptr, int& bufptr, players player_data[])
{
	ds_message_header dsmsghd;
	ds_message16 msg16;
	int i;
	unsigned char * md;

	int numwords = 32;
	dsmsghd.msg_id = 16;
	dsmsghd.blocks = 1;
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);

	memset(&msg16, 0, sizeof (ds_message16));

	for (i = 0; i < MAXSIMS; i++) {
		if (bomsim_db[i].stat != 10) {
			msg16.tgt_id = (char) bomsim_db[i].tgt + 1;
			msg16.weapon_type = (unsigned char) bomsim_db[i].wpn;
			msg16.ftr_id = bomsim_db[i].id + 1;
			msg16.bombs = 1;
			msg16.bomb_fail = 0;
			msg16.clock = bomsim_db[i].bomangl/360 * 12;
			md = (unsigned char *) &bomsim_db[i].miss_distance;
			msg16.miss_dist[0] = 0;
			msg16.miss_dist[1] = *md;
			msg16.miss_dist[2] = *(md + 1);
			msg16.bmb_hit[0].x = bomsim_db[i].x;
			msg16.bmb_hit[0].y = bomsim_db[i].y;
			msg16.bmb_hit[0].z = (short) bomsim_db[i].z;
			bomsim_db[i].stat = 10;

		}
	}

	return (numwords);
}

int write_IDDS::WriteMessage24(char *epptr, int& bufptr)
{
	ds_message_header dsmsghd;
	ds_message24 msg24;
	int numwords = 2 + msndat.number_of_tgt*5;
	char tmp[4 + MAXTGT*5];
	int i;

	dsmsghd.msg_id = 24;
	dsmsghd.blocks = (unsigned char) msndat.number_of_tgt;
	dsmsghd.words = numwords;
	memcpy(tmp, &dsmsghd.msg_id, 4);
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);
	for (i = 0; i < msndat.number_of_tgt; i++) {
		msg24.tgtdat[i].tgt_id = i + 1;
		msg24.tgtdat[i].tgt_msn = 4;
		msg24.tgtdat[i].tgt_type = ((short) msndat.tgtdata[i].tgttype);
		msg24.tgtdat[i].tgt_x = (msndat.tgtdata[i].xpos);
		msg24.tgtdat[i].tgt_y = (msndat.tgtdata[i].ypos);
		msg24.tgtdat[i].tgt_z = (msndat.tgtdata[i].zpos);
		memcpy(tmp + 4 + i*20, &msg24.tgtdat[i].tgt_id, 20);
		msg24.tgtdat[i].tgt_type = htons((short) msndat.tgtdata[i].tgttype);
		msg24.tgtdat[i].tgt_x = htonl(msndat.tgtdata[i].xpos);
		msg24.tgtdat[i].tgt_y = htonl(msndat.tgtdata[i].ypos);
		msg24.tgtdat[i].tgt_z = htonl(msndat.tgtdata[i].zpos);
		memcpy(epptr + 4 + i*20, &msg24.tgtdat[i].tgt_id, 20);
	}
	bufptr += numwords*4;
	unsigned int vert_parity = write_IDDS::VerticalParity(tmp, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}


int write_IDDS::WriteEom(char *epptr, int& bufptr)
{
	ds_message_header dsmsghd;
	
	dsmsghd.msg_id = 255;
	dsmsghd.blocks = 255;
	dsmsghd.words = 0xffff;
	memcpy(epptr, &dsmsghd.msg_id, 4);
	bufptr += 4;	
   
	return 1;
}

int write_IDDS::WriteAudio(char *epptr, int& bufptr)
{
	memcpy(epptr, audhd, 48);
	bufptr += 48;
	return 12;
}

unsigned int write_IDDS::VerticalParity(char * msg, int numwords)
{
	int i;
	unsigned int vpw = 0;
	unsigned int *buf = (unsigned int *) msg;
	
	for (i = 0; i < numwords; i++) {
		vpw = vpw ^ buf[i];
	}
	
	return vpw;
}



void write_IDDS::WriteRecordHeader(char *ptr, ds_message4 *msg4)
{
	record_header rechd;
	
	rechd.event_header_byte = 0;	
	rechd.engage_header_byte = 0;	
	rechd.msn_dta_header_byte = 0;	
	rechd.msn_id_header_byte = 0;	
	rechd.comm_header_byte = 0;	
	rechd.tape_blck_header_byte = 0;	
	rechd.usr_evnt_header_byte2 = 0;	
	rechd.usr_evnt_header_byte1 = 0;	
	rechd.hour_header_byte = msg4->hrs;	
	rechd.min_header_byte = msg4->min;	
	rechd.sec_header_byte = msg4->sec;	
	rechd.hsec_header_byte = msg4->hunsec;	
	memcpy(ptr, &rechd, 12);
	
}    // End write_IDDS::WriteRecordHeader()




int write_IDDS::WriteMessage15(char *epptr, int& bufptr, players player_data[], wpnsim_database sim_db[])
{
	int i;
	int j = 0;
	int xtra = 0;
	int numwords = 0;
	ds_message_header dsmsghd;
	ds_message15 msg15;
	ds_message15_subformats ds15_sf[MAXSIMS];
	char *ptr;
	bool datrdy;
	teq_data_missile_fire * tfire;
	teq_data_missile_result * tresult;

	datrdy = false;
		
	memset(&msg15, 0, sizeof (msg15));
	for (i = 0; i < MAXSIMS; i++) {
		if (sim_db[i].stat != SLOT_EMPTY) {
			datrdy = true;
			if (sim_db[i].wpn_group == LGB) {
				/* LGB processing */
			} else {
				msg15.wdat[j].wpn_type = (unsigned char) sim_db[i].wpn;
				msg15.wdat[j].launcher_id = (unsigned char) sim_db[i].id;
				msg15.wdat[j].tgt_id = (unsigned char) sim_db[i].tgt + 1;
				msg15.wdat[j].sim_id = i + 1;
				if (sim_db[i].newsim) {
					msg15.wdat[j].xpos = htonf(&sim_db[i].x, &msg15.wdat[j].xpos);
					msg15.wdat[j].ypos = htonf(&sim_db[i].y, &msg15.wdat[j].ypos);
					msg15.wdat[j].zpos = htonf(&sim_db[i].z, &msg15.wdat[j].zpos);
					msg15.wdat[j].miss1 = (unsigned char) sim_db[i].reason1;
					msg15.wdat[j].miss2 = (unsigned char) sim_db[i].reason2;
					msg15.wdat[j].miss3 = (unsigned char) sim_db[i].reason3;
					
				} else {
					if (sim_db[i].wpn_group == AAGUN || 
						sim_db[i].wpn_group == AGGUN ||
						sim_db[i].wpn_group == AAA) {
							
					} else {
						msg15.wdat[j].xpos = htonf(&sim_db[i].x, &msg15.wdat[j].xpos);
						msg15.wdat[j].ypos = htonf(&sim_db[i].y, &msg15.wdat[j].ypos);
						msg15.wdat[j].zpos = htonf(&sim_db[i].z, &msg15.wdat[j].zpos);
						if (sim_db[i].stat == FINAL_RESULTS) {
							msg15.wdat[j].miss1 = (unsigned char) sim_db[i].reason1;
							msg15.wdat[j].miss2 = (unsigned char) sim_db[i].reason2;
							msg15.wdat[j].miss3 = (unsigned char) sim_db[i].reason3;
							msg15.wdat[j].sim_stat = 2;
							if (sim_db[i].reason1 == 0) msg15.wdat[j].sim_stat = 1;	
							msg15.wdat[j].pk = htons((short) sim_db[i].tactical_pk); 
						} else {
							msg15.wdat[j].sim_stat = 0;
						}
							
						msg15.wdat[j].sf_id = 0;
						msg15.wdat[j].sf_word_length = 0;
								
						if (sim_db[i].wpn_group == AAGUN ||
							sim_db[i].wpn_group == AAA) {
							//xtra++;
							//msg15.wdat[j].sf_id = 4;
							//msg15.wdat[j].sf_word_length = 1;
							if (sim_db[i].stat == FINAL_RESULTS) {
								/* pack gun hits in subformat 4 */
							}

						/*} else if (sim_db[i].wpn_group == ARM) {
							if (sim_db[i].wpn == HARM) {
								xtra += 2;
								msg15.wdat[j].sf_id = 3;
								msg15.wdat[j].sf_word_length = 2;
							}*/
								
						} else if (sim_db[i].wpn_group == AGGUN) {
							/* pack Air to ground gun results in subformat 1 */
						} else if (sim_db[i].wpn_group == SAM) {
							/* Pack SAM results in subformat 5 */
							//msg15.wdat[j].sf_id = 5;
							//msg15.wdat[j].sf_word_length = 1;
							//xtra += 1;
									
						} else if (sim_db[i].wpn_group == LRRAD) {
							/* Pack Long range results in subformat 2 */
						
						}		
					}
				}
			}
			j++;
			if (sim_db[i].stat == FINAL_RESULTS && !sim_db[i].newsim) {
				teq_head_data cup;
				cup.mode = 1;
				cup.msn_num = 1;
				cup.time.hrs = m_pParent->msg4->hrs;
				cup.time.min = m_pParent->msg4->min;
				cup.time.sec = m_pParent->msg4->sec;
				cup.time.hunsec = m_pParent->msg4->hunsec;
	
				teq_data event;
				event.event = m_pParent->_ds_teq->Missile_Result;
				tresult = (teq_data_missile_result *) &event.d;
				tresult->mr_launcher_id = sim_db[i].id;
				tresult->mr_target = sim_db[i].tgt + 1;
				tresult->mr_sim_id = i + 1;
				tresult->mr_weapon_type = sim_db[i].wpn;
				tresult->mr_pk = (unsigned short) sim_db[i].tactical_pk;
				tresult->mr_phoenix_active = 0;
				tresult->mr_missile_gun = 0;
				tresult->mr_miss[0] = (unsigned char) sim_db[i].reason1;
				tresult->mr_miss[1] = (unsigned char) sim_db[i].reason2;
				tresult->mr_miss[2] = (unsigned char) sim_db[i].reason3;
				tresult->mr_phoenix_tof = 0;
				tresult->mr_ac_group = 0;
				tresult->mr_type = 0;
				tresult->mr_spare = 0;
				tresult->mr_target_group = 0;
				tresult->mr_gun_hits = 0;
				m_pParent->_ds_teq->Add_Event(&cup, &event);
				//m_pParent->rptbuf.ept[m_pParent->ept_index++] = m_pParent->ept_base + m_pParent->rpt_index;
				sim_db[i].stat = DATA_READ; // May need to work here to not do sims ??? SLOT_EMPTY;
				sim_db[i].missile_id = 0;
				sim_db[i].id = 0;
				sim_db[i].tgt = 0;
				sim_db[i].wpn = 0;
				sim_db[i].tactical_pk = 0;
				sim_db[i].reason1 = 0;
				sim_db[i].reason2 = 0;
			}	
			if (sim_db[i].newsim) {
				sim_db[i].newsim = false;
				if (sim_db[i].stat == PREABORT) {
					sim_db[i].stat = FINAL_RESULTS;
				}
				teq_head_data cup;
				cup.mode = 1;
				cup.msn_num = 1;
				cup.time.hrs = m_pParent->msg4->hrs;
				cup.time.min = m_pParent->msg4->min;
				cup.time.sec = m_pParent->msg4->sec;
				cup.time.hunsec = m_pParent->msg4->hunsec;
	
				teq_data event;
				event.event = m_pParent->_ds_teq->Missile_Fire;
				tfire = (teq_data_missile_fire *) &event.d;
				tfire->mf_launcher_id = sim_db[i].id;
				tfire->mf_sim_id = i + 1;
				tfire->mf_target = sim_db[i].tgt + 1;
				tfire->mf_weapon_type = sim_db[i].wpn;
				m_pParent->_ds_teq->Add_Event(&cup, &event);
				//m_pParent->rptbuf.ept[m_pParent->ept_index++] = m_pParent->ept_base + m_pParent->rpt_index;
			}
		}
	}
		
	if (datrdy) {
		dsmsghd.msg_id = 15;
		dsmsghd.blocks = j;
		numwords = 2 + (6*dsmsghd.blocks + xtra);
		dsmsghd.words = htons(numwords);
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
		
		bufptr += numwords*4;	
		unsigned int vert_parity = write_IDDS::VerticalParity(epptr, numwords - 1);
		vert_parity = htonl(vert_parity);
		memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	} else {
		numwords = 0;
	}
	
	return numwords;
}

int write_IDDS::WriteMessage20(char *epptr, int& bufptr, threat_players threat_player_data[])
{
	ds_message_header dsmsghd;
	ds_message20 msg20;
	int numwords = 2 + msndat.number_of_tht*10;
	char tmp[4 + MAXTHT*40];
	int i;
	unsigned long *pdata;
	unsigned long *mdata;


	dsmsghd.msg_id = 20;
	dsmsghd.blocks = (unsigned char) msndat.number_of_tht;
	dsmsghd.words = numwords;
	memcpy(tmp, &dsmsghd.msg_id, 4);
	dsmsghd.words = htons(numwords);
	memcpy(epptr, &dsmsghd.msg_id, 4);

	for (i = 0; i < msndat.number_of_tht; i++) {
		msg20.tdat[i].t_id = i + 101;
		msg20.tdat[i].ftr_trk = threat_player_data[i].thtdm.ftr_trk;
		msg20.tdat[i].t_status = threat_player_data[i].thtdm.t_status;
		msg20.tdat[i].in_out = threat_player_data[i].thtdm.in_out;
		msg20.tdat[i].no_sim = 0;//threat_player_data[i].thtdm.no_sim;
		msg20.tdat[i].electro_op = 0;//threat_player_data[i].thtdm.electro_op;
		msg20.tdat[i].mode = 2;//threat_player_data[i].thtdm.mode;
		msg20.tdat[i].launch_override = 0;//threat_player_data[i].thtdm.launch_override;
		msg20.tdat[i].bs = 0;//threat_player_data[i].thtdm.bs;
		msg20.tdat[i].rdr_fail_stat = 0;//threat_player_data[i].thtdm.rdr_fail_stat;
		msg20.tdat[i].rdr_fail_code = 0;//threat_player_data[i].thtdm.rdr_fail_code;
		msg20.tdat[i].az = threat_player_data[i].thtdm.az;
		msg20.tdat[i].el = threat_player_data[i].thtdm.el;
		msg20.tdat[i].rng = threat_player_data[i].thtdm.rng;
		msg20.tdat[i].jam_start_ang = threat_player_data[i].thtdm.jam_start_ang;
		msg20.tdat[i].jam_stop_ang = threat_player_data[i].thtdm.jam_stop_ang;
		msg20.tdat[i].wpn_cnt = threat_player_data[i].thtdm.wpn_cnt;
		msg20.tdat[i].rad_stat = threat_player_data[i].thtdm.rad_stat;
		msg20.tdat[i].ewr_trk = threat_player_data[i].thtdm.ewr_trk;
		msg20.tdat[i].wpn_stat = 0;//threat_player_data[i].thtdm.wpn_stat;
		memcpy(tmp + 4 + i*40, &msg20.tdat[i].t_id, 40);
		mdata = (unsigned long *) &msg20.tdat[i].az;
		pdata = (unsigned long *) &threat_player_data[i].thtdm.az;
		*mdata = htonl(*pdata);
		mdata = (unsigned long *) &msg20.tdat[i].el;
		pdata = (unsigned long *) &threat_player_data[i].thtdm.el;
		*mdata = htonl(*pdata);
		msg20.tdat[i].rng = htonl(threat_player_data[i].thtdm.rng);
		msg20.tdat[i].jam_start_ang = htons(threat_player_data[i].thtdm.jam_start_ang);
		msg20.tdat[i].jam_stop_ang = htons(threat_player_data[i].thtdm.jam_stop_ang);
		msg20.tdat[i].wpn_cnt = htons(threat_player_data[i].thtdm.wpn_cnt);
		memcpy(epptr + 4 + i*40, &msg20.tdat[i].t_id, 40);
	}
	bufptr += numwords*4;
	unsigned int vert_parity = write_IDDS::VerticalParity(tmp, numwords - 1);
	vert_parity = htonl(vert_parity);
	memcpy((epptr - 4 + numwords * 4) , &vert_parity, 4);
	return (numwords);
}

float write_IDDS::htonf(float *in, float *out)
{
	unsigned long * indata;
	unsigned long * outdata;
	indata = (unsigned long *) in;
	outdata = (unsigned long *) out;
	*outdata = htonl(*indata);
	return *out;
}

void write_IDDS::SetParent(ConvertDAT_IDDS *pParent)
{
	m_pParent = pParent;
}

/*******************************************************************************
*                                                                              *
*                     THIS FILE IS UNCLASSIFIED                                *
*                                                                              *
*                                                                              *
*  U   U  N   N  CCCCC  L       AAA   SSSSS  SSSSS  I  FFFFF  I  EEEEE  DDD    *
*  U   U  NN  N  C      L      A   A  S      S      I  F      I  E      D  D   *
*  U   U  N N N  C      L      AAAAA  SSSSS  SSSSS  I  FFF    I  EEE    D   D  *
*  U   U  N  NN  C      L      A   A      S      S  I  F      I  E      D  D   *
*  UUUUU  N   N  CCCCC  LLLLL  A   A  SSSSS  SSSSS  I  F      I  EEEEE  DDD    *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*******************************************************************************/
