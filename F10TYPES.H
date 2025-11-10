/*
 * NAME: f10types.h
 * AUTHOR: Steve Frye
 * DATE: 11/13/00
 * PURPOSE: header file containing type defines for AAU Format 10 messages
 *
 *	REVISION HISTORY:
 *	000 - Steve Frye, 11/13/00, AAU
 *			Module created
 *
 *
 */

#ifndef _F10TYPES_H
#define _F10TYPES_H

typedef struct P4G_f10 {
	unsigned short sync;
	unsigned short stuff		:6;
	unsigned short iperr		:2;
	unsigned short dl10			:4;
	unsigned short four_bits	:4;
	unsigned short pod_id;
	unsigned short config			:4;
	unsigned short static_pressure	:12;
	unsigned short spare			:4;
	unsigned short impact_pressure	:12;
	unsigned short subformat		:4;
	unsigned short aoa_pressure		:12;
	unsigned short wpndtasel		:4;
	unsigned short aoss_pressure	:12;
	unsigned short pos[6];
	unsigned short vel[3];
	short acc[3];
	short ang_rate[3];
	short roll;
	short pitch;
	short heading;
	unsigned short ms_of_week[2];
	unsigned char filter_status;
	unsigned char sats;
	unsigned short fedt;
	unsigned short reserved;	
} P4G_f10;
/* 60 bytes */

typedef struct P4G_f10_c0s0w0 {
	P4G_f10 cmn;						/* 60 bytes */
	unsigned short wpnbits[9];
	short spare[35];
	unsigned short checksum;
} P4G_f10_c0s0w0; /* 150 bytes */

typedef struct P4G_f10_c5s0w0 {
	P4G_f10 cmn;						/* 60 bytes */
	unsigned short range;
	unsigned short range_rate;
	unsigned short radar_az;
	unsigned short radar_el;
	unsigned short seeker_pos[3];	
	unsigned short word37;
	unsigned short word38;
	unsigned short word39;
	unsigned short word40;
	unsigned short word41;
	unsigned short word42;
	unsigned short word43;
	unsigned short word44;
	unsigned short word45;
	unsigned short word46;
	unsigned short word47;
	unsigned short word48;
	unsigned short word49;
	unsigned short baro_alt;
	unsigned short lat[2];
	unsigned short lon[2];
	unsigned short f15_pitch;
	unsigned short f15_roll;
	unsigned short f15_heading;
	unsigned short vy;
	unsigned short vx;
	unsigned short vz;
	unsigned short ay;
	unsigned short ax;
	unsigned short az;
	unsigned short tas;
	unsigned short taoa;
	unsigned short mach;
	unsigned char chaff;
	unsigned char flare;
	short spare[7];
	unsigned short checksum;
} P4G_f10_c5s0w0; /* 152 bytes */
/* F-15 MSIP */

typedef struct P4G_f10_c6s0w0 {
	P4G_f10 cmn;
	unsigned char aim9_tone;
	unsigned char aim9_rho;
	unsigned short spare		:6;
	unsigned short aim9_phi		:9;
	unsigned short ssign		:1;
	unsigned short word32;
	unsigned short word33;
	unsigned short word34;
	unsigned short word35;
	unsigned short range;
	unsigned short az;
	unsigned short el;
	unsigned short aim7_pitch;
	unsigned short aim7_yaw;
	unsigned short aim7_ral;
	unsigned short spare2[33];
	unsigned short checksum;
} P4G_f10_c6s0w0;
/* F-16 152 bytes */

typedef struct P4G_f10_c6s17w0 {
	P4G_f10 cmn;
	unsigned short word30;
	unsigned short platform_az;
	unsigned short true_hdg;
	unsigned short word33;
	unsigned short radar_alt;
	unsigned short word35;
	unsigned short range;
	unsigned short az;
	unsigned short el;
	unsigned short word39;				/* 80 bytes */
	unsigned short tgtpod_los_az;
	unsigned short tgtpod_los_el;
	unsigned short selwpn_los_az;
	unsigned short selwpn_los_el;
	unsigned short word44;				/* 90 bytes */
	unsigned char wpn_id;
	unsigned char rack_id;
	unsigned short word46;
	unsigned short word47;
	unsigned short word48;
	unsigned short word49;
	unsigned short event_time;
	unsigned short event_alt;
	unsigned short word52;
	unsigned short word53;
	unsigned short word54;				/* 110 */
	unsigned short word55;
	unsigned short tas;
	unsigned short spare[5];
	unsigned short aim7_pitch;
	unsigned short aim7_yaw;
	unsigned short aim7_ral;			/* 130 */
	unsigned short spare2[10];
	unsigned short checksum;
} P4G_f10_c6s17w0;
/* F-16  152 bytes */

typedef struct P4G_f10_c12s0w0 {
	unsigned short msghd;
	unsigned short stuff		:6;
	unsigned short iperr		:2;
	unsigned short dl10			:4;
	unsigned short four_bits	:4;
	unsigned short pod_id;
	unsigned short reserved[9];
	unsigned short conf12		:4;
	unsigned short spare_bits	:2;
	unsigned short time_tag		:10;
	short spare[19];
	unsigned short checksum;
} P4G_f10_c12s0w0; /*  bytes */
/*  */

typedef struct P4G_f10_generic {
	P4G_f10 cmn;
	unsigned short word30;
	unsigned short word31;
	unsigned short word32;
	unsigned short word33;
	unsigned short word34;
	unsigned short word35;
	unsigned short word36;
	unsigned short word37;
	unsigned short word38;
	unsigned short word39;				/* 80 bytes */
	unsigned short word40;
	unsigned short word41;
	unsigned short word42;
	unsigned short word43;
	unsigned short word44;				/* 90 bytes */
	unsigned short wprd45;
	unsigned short word46;
	unsigned short word47;
	unsigned short word48;
	unsigned short word49;
	unsigned short word50;
	unsigned short word51;
	unsigned short word52;
	unsigned short word53;
	unsigned short word54;				/* 110 */
	unsigned short word55;
	unsigned short word56;
	unsigned short spare[18];
	unsigned short checksum;
} P4G_f10_generic;
/* Generic  152 bytes */


#endif
