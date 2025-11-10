/*
 * NAME
 *	wparms.h 
 *
 */
 
#ifndef _WPARMS_H
#define _WPARMS_H

#include "shmem.h"

#define MAXRNG_GUNS		5000
#define MINRNG7			500
#define MAXRNG7			176200
#define MINRNG9			10
#define MAXRNG9			150000
#define MINRNG120		1000
#define MAXRNG120		600000
#define MAXRNG_DEFAULT	200000
// Weapon class 
#define NOWPN	0
#define GUNS	1
#define AIM7	2
#define AIM9	3
#define AIM54	4
#define RED_IR	5
#define RED_RD	6
#define AGGUNS	7
#define ARMS	8
#define BOMB	9
#define SAMS	10
#define HARM	11
#define AAAS	12
#define WPN120	14
#define OTHER_WPN	255
// sim status
#define SLOT_EMPTY		0
#define SIM_REQUEST		1
#define DELAY_INPROG		2
#define INIT_SIM			3
#define SIM_INPROG		4
#define INTERIM_RESULTS	5
#define RESTART_SIM		6
#define FINAL_RESULTS	7
#define PREABORT			8
#define IN_FLIGHT_ABORT	9
#define DATA_READ			10
// Weapon group
#define RADAR	1
#define AAGUN	2
#define HEAT	3
#define ARM		4
#define AGGUN	5
#define SAM		6
#define AAA		7
#define LGB		8
#define LRRAD	9
#define BOMBS	10


/* miss reasons */
#define	KILL		0
#define LAG_HD		1	
#define	EX_LD_HD	2	
#define	MIN_RNG		3	
#define	MAX_RNG		4	
#define	MIN_VEL		5	
#define	MAX_GIMB	6	
#define	LOS_RATE	7	
#define	MSL_MANV	8	
#define	RDR_LCK		9	
#define	LNCH_VC		10	
#define	SEAM_LCK	11	
#define	TER_MASK	12	
#define	SUN			13	
#define	BRK_LOCK	14	
#define	REP_RDR		15	
#define	FUZE_ARM	16	
#define	MSL_DAMP	17	
#define	WRHD_RAD	18	
#define	GUN_RNG		19	
#define	FLT_TIME	20	
#define	LAG			21	
#define	WC_SEAM		23	
#define	IR_SIG_L	24	
#define	NO_AMMO		25	
#define	CLUTTER		26	
#define	DOP_RATE	27	
#define	WD_GATE		28	
#define	MSL_CLSR	29	
#define	DGFT_SW		30	
#define	PK_MISS		31
#define	FRNT_HEM	32
#define	IR_SIG_F	33
#define	HI_AOA		34
#define	BAD_INPT	35
#define	RDR_SIGL	36
#define	INSUF_LD	37
#define	FOV_EXC		38
#define AOT			39
#define SWCH_SET	40
#define LNCH_G		41
#define CNTL_BRT	42
#define RDR_STAT	43
#define TERM_ANG	44
#define HIT_GRD		45
#define GUN_AIM		46
#define MDL_N_G		47
#define ELV_GMBL	48
#define ROL_GMBL	49
#define FLARE		50
#define CHAFF		51
#define EXP_JAM		52
#define OB_JAM		53
#define MSSL_DSTR	54
#define SNSR_KILL	61
#define NO_TARGET	62
#define NO_SIM		63
#define LNCH_FAL	64
#define AIM7OUT		65
#define AIM9OUT		66
#define LNCHDEAD	67
#define TGT_DEAD	68
#define NO_COOL		69
#define A7GUIDE		70
#define NO_AC_IR	71
#define LOW_TONE	72
#define ARMOUT		73
#define NO_WPN		74
#define SAM_OUT		75
#define BAD_TRK		76
#define NO_AIM7		77
#define NO_AIM9		78
#define NO_ARM		79
#define NO_PHNX		80
#define PHNX_OUT	81
#define A9SAF		82
#define WPN_OUT		83
#define GUN_MISS	84
#define SIM_OVER	85
#define LGB_OUT		86
#define NO_LGB		87
#define NO_LAZE		88
#define MSL_MODE	89
#define A54_GUIDE	90
#define	MAXTGTS		91

#endif
