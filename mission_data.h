///////////////////////////////////////////////////////////////////////////
//
// NAME: mission_data.h
// AUTHOR: Steve Frye
// DATE: 10/01/98
// PURPOSE: Header file 
//
//
//	REVISION HISTORY:
//	000 - Steve Frye, 10/01/98, AARI program
//			Module created
//
///////////////////////////////////////////////////////////////////////////

#ifndef MISSION_DATA_H
#define MISSION_DATA_H

#define NUMBER_OF_WORDS	49152

struct record_header {
	unsigned char event_header_byte;
	unsigned char engage_header_byte;
	unsigned char msn_dta_header_byte;
	unsigned char msn_id_header_byte;
	unsigned char comm_header_byte;
	unsigned char tape_blck_header_byte;
	unsigned char usr_evnt_header_byte2;
	unsigned char usr_evnt_header_byte1;
	unsigned char hour_header_byte;
	unsigned char min_header_byte;
	unsigned char sec_header_byte;
	unsigned char hsec_header_byte;
};

struct mission_data_header {
	unsigned char event_data;
	unsigned char spare;
	unsigned short words;
};

struct message_data_header {
	unsigned char label;
	unsigned char blocks;
	unsigned short words;
};

struct ds_ccs_data_header {
	unsigned short sync;
	unsigned short words;
};

typedef struct audio_data_header {
	unsigned short channel_data;
	unsigned short bytes;
} audio_data_header;

typedef struct audio_data {
	audio_data_header audhd;
	unsigned char data[8000];
} audio_data;

#endif

