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

#ifndef _POLYGONE_TYPES_H
#define _POLYGONE_TYPES_H

/* 
Header:
Line offset    Field ID    Notes
0    Date    Number of days since 30 Dec 1899
1    Start time    Number of tenths of seconds from midnight
2    End time    Number of tenths of seconds from midnight
*/

typedef struct {
	long daynum;
	long starttime;
	long endtime;
} pg_header;

/*

Threat ID:
Line offset    Field ID    Notes
0    Record identifier
1    Threat ID
2    Height AMSL
3    X
4    Y
5    Threat type text
6    Latitude
7    Longitude
8    Threat Units
9    Threat symbol
10    Threat Name    4
*/

typedef struct {
	long record_id;
	long tht_id;
	long hpos;
	long xpos;
	long ypos;
	char thttype[8];
	char lat[16];
	char lon[16];
	char thtunits[4];
	char thtsymbol[8];
	char thtname[16];
} pg_threat_id;

/*

Aircraft position:
Line offset    Field ID    Notes
0    Record identifier
1    Time Tag    Number of tenths of seconds from midnight
2    CallSign
3    MODE 3A
4    Track number
5    X
6    Y
7    Flight level
*/

typedef struct {
	long record_id;
	long time;
	char callsign[4];
	long mode;
	long tracknum;
	long xpos;
	long ypos;
	long flight_level;
} pg_ac_position;

/*

Threat Event:
Line offset    Field ID    Notes
0    Record identifier
1    Time Tag
2    Threat ID
3    MODE 3A
4    Track number
5    X
6    Y
7    Flight level
8    Threat signal
9    Threat status    0=idle 1=acquire 2=track 3=fire
10    Threat text    Free format text description of event
11    Bearing
12    Elevation
13    Range
*/

typedef struct {
	long acmitht_id;
	long time;
	long thtid;
	long mode3a;
	long tracknum;
	long xpos;
	long ypos;
	long flight_level;
	long thtsig;
	long thtstat;
	char threat_text[64];
	float az;
	float el;
	long range;
	bool isOn;
	bool isJam;
	bool isLaunch;
	bool isBreakLock;
} pg_threat_event;

#define BACKNET			100
#define BARLOCK			101
#define FLATFACE			102
#define SQUATEYE			112
#define LONGTRACK			103
#define TOPSAIL			104
#define THINSKIN			105
#define SIDENET			106
#define ODDPAIR			116
#define NRZ2				107
#define TINSHIELD			108
#define FLATJACK			109
#define FANSONGB			200
#define FANSONGCE			201
#define WILDCARD			202
#define LOWBLOW			203
#define PATHAND			204
#define SQUAREPAIR		205
#define STRAIGHTFLUSH	206
#define LANDROLL			207
#define FIRECAN			208
#define FLAPWHEEL			209
#define GUNDISH			210
#define DOGEAR				211
#define HOTSHOT			212
#define PEELGROUP			300
#define HEADLIGHT			301
#define POPGROUP			302
#define DRUMTILT			303
#define MUFFCOB			304
#define SUNVISOR			305
#define BASSTILT			306
#define HAWKSCREECH		307
#define OWLSCREECH		308
#define SPINSCAN			400
#define SCANODD			401
#define SCANCAN			402
#define BIGNOSE			403
#define SKIPSPIN			404
#define JAYBIRD			405
#define FOXFIRE			406
#define TWINSCAN			407
#define HIGHLARK			408
#define VOLEA3				500
#define MARCONI802		501
#define HAWK				505
#define UAR1021			520
#define FLYCATCHER1		521
#define FLEDERMAUS		522
#define SPQ9				540
#define SPG35				541
#define DRBC32				542
#define SPG0100			543
#define Type992			544
#define DRAC38CCYRANO	560
#define DRAC39AAGAVE		561
#define ARI5982BLUEFOX	562
#define FOXHUNTER			563
#define APG66				564


#endif