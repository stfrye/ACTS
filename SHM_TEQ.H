//////////////////////////////////////////////////////////////
//
// NAME: shm_teq.h
// AUTHOR: Steve Frye
// DATE: 10/9/98
// PURPOSE: Header file
//
//
//	REVISION HISTORY:
//	000 - Steve Frye, 10/9/98, AARI program
//			Module created
//
//////////////////////////////////////////////////////////////
#ifndef _SHM_TEQ_H
#define _SHM_TEQ_H

const int max_teq_size = 144000;
const int teq_shm_rec_size = max_teq_size + 24;

struct time_rec_hundreds {
	unsigned char hrs;
	unsigned char min;
	unsigned char sec;
	unsigned char hunsec;
};
		
struct teq_head_data {
	unsigned char mode		:4;
	unsigned char msn_num	:4;
	time_rec_hundreds time;
};
		
struct teq_data {
	unsigned char d[38];
	unsigned char event;
	unsigned char spare;
};
		
struct teq_shm_rec {
	int number_of_records;
	int current_byte;
	int previous_rec_len;
	int current_event;
	int search_pointer;
	bool overflow;
	char queue[max_teq_size];
};

struct teq_data_missile_fire {
	unsigned short mf_launcher_id;
	unsigned short mf_target;
	unsigned short mf_sim_id;
	unsigned short mf_weapon_type;
};
struct teq_data_missile_result {
	unsigned short mr_launcher_id;
	unsigned short mr_target;
	unsigned short mr_sim_id;
	unsigned short mr_weapon_type;
	unsigned short mr_pk;
	unsigned char mr_phoenix_active;
	unsigned char mr_missile_gun;
	unsigned char mr_miss[3];
	unsigned char mr_phoenix_tof;
	unsigned char mr_ac_group;
	unsigned char mr_type;
	unsigned char mr_spare;
	unsigned char mr_target_group;
	unsigned short mr_gun_hits;
};
struct teq_data_threat_stat_chg {
	unsigned short ts_threat_num;
	unsigned short ts_tracking_ac;
	unsigned short ts_threat_stat;
	unsigned short spare;
};

struct teq_data_threat_mode_chg {
	unsigned short tm_threat_id;
	unsigned short tm_new_mode;
};

#endif
