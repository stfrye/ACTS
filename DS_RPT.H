/*
 * NAME
 *	ds_rpt.h 
 *
 */


#ifndef _DS_RPT_H
#define _DS_RPT_H

#define MAX_RPT_SIZE	10800
#define MAX_EPT_SIZE	2000

const int Max_Rpt_File = 32 + MAX_RPT_SIZE*8 + MAX_EPT_SIZE*2;

struct buffer_rec {
	int record_length;
	int offset;
};

struct rpt_buffer {
	int current_rpt;
	int current_ept;
	char date[8];
	char name[16];
	short ept[MAX_EPT_SIZE];
	buffer_rec rpt_data[MAX_RPT_SIZE];
};

struct static_data {
	char static_data_line[100];
};


#endif
