// faacsims.cpp: implementation of the faacsims class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "faacsims.h"
#include "faac_gen.h"
#include "data_file.h"
#include "faac_bas.h"
/* Constants defined here.             */
#include "dbmsl.h"
/* Include interface structures, based on FORTRAN COMMONS. */
#include "mslin.h"
#include "mslout.h"
#include "simcon.h"

#define SV_MAIN
#include "sv.h"
#define SV2_MAIN
#include "sv2.h"
#define SV2_EQUIVALENCE_MAIN
#include "sv2_equi.h"
#include "msldata.h"
#include "mslequ.h"
#include <math.h>

MSLDATA_T msldata;
MSLDATA_T * msldata_ptr;
DATA_T * ptrData;
SIM_NAME_T sim_name_exp;
SIM_DATA_T sim_data_exp;
MSLEQU_T mslequ;
MSLEQU_T *mslequ_ptr;
FG_EXP_T fg_exp;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

faacsims::faacsims()
{

}

faacsims::~faacsims()
{

}

void faacsims::pwsmsl()
{
/*****************************************************************************
 *                        FAAC PROPRIETARY SOFTWARE
 *
 * Use of this software is subject to the restrictions in the Non-Disclosure
 * Agreement between Metric Corporation and FAAC Incorporated dated
 * 30 June 1998.
 *
 *     Copyright (C) 1998, FAAC Incorporated. All Rights Reserved.
 *----------------------------------------------------------------------------
 * LIBRARY NAME:
 *   FAAC UNCLASSIFIED AIR-TO-AIR LIBRARY
 *
 * MODULE NAME:
 *   pwsmsl.c
 *
 * PURPOSE:
 *   Pwsmsl is the generic (non-missile-peculiar) 
 *   subroutine for simulation of missile trajectories
 *   by the faacfast method. It is set up to be used 
 *   reentrantly.
 *
 * NOTES:
 *   To use this code you at least need to do the following:
 *     a) In your main C module add the following code:
 *
 *        #define  MSLIN_MAIN
 *        #include "mslin.h"
 *        #define  MSLOUT_MAIN
 *        #include "mslout.h"
 *        #define  SIMCON_MAIN
 *        #include "simcon.h"
 *
 *          This will give you access to 3 structures
 *            a) mslin
 *            b) mslout
 *            c) simcon
 *
 *          These structures should be filled with appropiate
 *          information before pwsmsl() is called.
 *
 *
 *     b) call pwsmsl() with data structures set to appropiate
 *        values. See Missile Interface Definition document
 *        for more details.
 *
 *-------------------------------------------------------------------
 *
 * ORIGINATING AUTHOR:
 *   Dan Manders
 *   FAAC Incorporated
 *   1229 Oak Valley Drive
 *   Ann Arbor, MI 48108
 *   April 7, 1998
 *
 **********************************************************************/
/******************************************************************** */
/* */
/*     FILE VERSION:  05       MODIFICATION: 02 */
/*     DATE OF LAST CHANGE: 03/28/95 */
/* */
/*     THIS MODULE CAME UNDER CONFIGURATION MANAGEMENT ON 2/6/85 */
/* */
/*     CHANGES MADE (IN REVERSE CHRONOLOGICAL ORDER): */
/* */
/*     SCR  BY   DATE       CHANGE SUMMARY */
/*     353  SAT  03/28/95   CHANGE TO IRSIGC, PWSMSL, REMOVED SUNBLD */
/*     240  DLS  06/01/92  */
/*     228  DLS  02/12/91 */
/*     188  MSB  09/15/89 */
/*     183  WSP  06/06/88 */
/*     174  RDS  03/02/88 */
/*     172  DAS  02/05/88 */
/*     148  DAS  08/15/87 */
/* */
/******************************************************************** */
/*                                                                    */
/*                                                                    */
/******************************************************************** */
/*                                                                    */
/*     ORGANIZATION OF PWSMSL:                                        */
/*                                                                    */
/*            1.0  INITIALIZATION AND RE-ENTRY                        */
/*            2.0  TRAJECTORY LOOP                                    */
/*            3.0  END OF ITERATION                                   */
/*            4.0  POST FLIGHT                                        */
/*            5.0  END OF RUN                                         */
/*            6.0  RETURN                                             */
/*                                                                    */
/******************************************************************** */
/*                                                                    */
/*   DICTIONARY                                                       */
/*                                                                    */
/*  NAME   TYPE  COMMON  I O    UNITS      DEFINITION */
/* */
/* ACCMT   REAL  MSLIN   X -   FT/SEC**2  TARGET ACCL VECTOR IN ENU COORDS, */
/*                                        (ARRAY DIMENSION OF 3) */
/* ATNF1   REAL   SV2    - X   FT/SEC**2  1ST COMP OF TARG ACCL IN NED COORDS, */
/*                                        (IS DIFFERENTIAL ACCL IN PSTMNN) */
/* ATNFI   REAL   SV2    - X   FT/SEC**2  IMAG COMP OF TARG ACCL, NED COORDS, */
/*                                        (IS DIFFERENTIAL ACCL IN PSTMNN) */
/* ATNFR   REAL   SV2    - X   FT/SEC**2  REAL COMP OF TARG ACCL, NED COORDS, */
/*                                        (IS DIFFERENTIAL ACCL IN PSTMNN) */
/* FTIME   REAL   SV2    X -      SEC     MISSILE FLIGHT TIME */
/* GENIDM  REAL  MSLOUT  - X      -       GENERIC SUBROUTINE IDENTIFICATION */
/* I       INT      -    - -      -       INTEGER INDEX VARIABLE */
/* ICOUNT  INT      -    - -      -       MODE 3 LOOP COUNTER */
/* IERROR  INT   MSLOUT  - X      -       ERROR CODES (DEBUG) */
/* IFAIL   INT   MSLOUT  X X      -       MISSILE FAILURE CODE (0=NO FAILURE) */
/* IIBASE  INT      -    - -      -       BASE OFFSET INTO INTEGER SAVE ARRAY */
/*                                        FOR CURRENT MISSILE */
/* ILBASE  INT      -    - -      -       BASE OFFSET INTO LOGICAL SAVE ARRAY */
/*                                        FOR CURRENT MISSILE */
/* IRBASE  INT      -    - -      -       BASE OFFSET INTO REAL SAVE ARRAY */
/*                                        FOR CURRENT MISSILE */
/* IREENT  INT     SV    - -      -       INTEGER REENTRANCY ARRAY, HOLDS ALL */
/*                                        SAVE VARIABLES FOR UP TO MXISLT */
/*                                         MISSILES */
/* ISAVE   INT    SV2    - -      -       INTEGER SAVE ARRAY, INTEGERS TO BE */
/*                                        SAVED ARE EQUIVALENCED TO THIS ARRAY */
/* ISLOT   INT   SIMCON  X -      -       MISSILE TOKEN FOR REENTRANCY ARRAY */
/* ITEMPA  INT      -    - -      -       INTEGER TEMPORARY WORKING VARIABLE */
/* ITYPE   INT   SIMCON  X -      -       CODE FOR WEAPON TYPE (MSL VALUES */
/*                                        ARE IN  THE RANGE 101-199) */
/* LDRCOS  LOG   MSLOUT  - X      -       TRUE, IF DIRECTION COSINE MATRICES */
/*                                        ARE TO BE UPDATED BY EXECUTIVE */
/* LEWSIM  LOG    SV2    X -      -       TRUE, IF MISSILE SIMULATION IS */
/*                                        REQUESTED BY THE EW SOFTWARE */
/* LEWWDN  LOG   MSLOUT  - X      -       TRUE, IF SAM OR ARM SIMULATION HAS */
/*                                        TERMINATED */
/* LINIT   LOG    SV2    X -      -       TRUE INDICATES INITIAL CALL; INIT */
/*                                        SECTION MUST BE EXECUTED */
/* LMODE3  LOG   SIMCON  X -      -       TRUE INDICATES FAST-TIME OR MODE 3 */
/*                                        SIMULATION REQUESTED */
/* LPOSTF  LOG    SV2    X -      -       TRUE INDICATES POST FLIGHT */
/*                                        COMPUTATIONS ARE TO BE MADE */
/* LREENT  LOG     SV    - -      -       LOGICAL REENTRANCY ARRAY, HOLDS ALL */
/*                                        SAVE VARIABLES FOR UP TO MXISLT */
/*                                        MISSILES */
/* LSAVE   LOG    SV2    - -      -       LOGICAL SAVE ARRAY, LOGICALS TO BE */
/*                                        SAVED ARE EQUIVALENCED TO THIS ARRAY */
/* LWDONE  LOG   MSLOUT  - X      -       TRUE, IF MISSILE FLIGHT HAS */
/*                                        TERMINATED */
/* LXTERM  LOG   SIMCON  X -      -       TRUE INDICATES EXTERNAL TERMINATION */
/*                                        REQUEST */
/* MSLTYP  INT      -    - -      -       LOCAL MISSILE TYPE FLAG */
/* MXIERR  INT      -    X -      -       MISSILE ERROR CODE SLOTS */
/* MXISLT  INT      -    X -      -       MISSILE SLOTS FOR REENTRANCY */
/* MXISVI  INT      -    X -      -       MISSILE INTEGER SAVE VARIABLES */
/* MXISVL  INT      -    X -      -       MISSILE LOGICAL SAVE VARIABLES */
/* MXISVR  INT      -    X -      -       MISSILE REAL SAVE VARIABLES */
/* NISAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR INTEGER */
/*                                        SAVE VARIABLES */
/* NLOOPS  INT   SIMCON  X -      -       NUMBER OF LOOPS TO BE EXECUTED */
/* NLSAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR LOGICAL */
/*                                        SAVE VARIABLES */
/* NRSAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR REAL */
/*                                        SAVE VARIABLES */
/* OMETSQ  REAL   SV2    - X (RAD/SEC)**2 SQUARE OF ANGULAR RATE OF VELOCITY */
/* PK      REAL  MSLOUT  X -      -       PROBABILITY OF KILL */
/* PKCHK   REAL  MSLIN   X -      -       PROBABILITY OF KILL THRESHOLD */
/* REENT   REAL    SV    - -      -       REAL REENTRANCY ARRAY, HOLDS ALL */
/*                                        SAVE VARIABLES FOR UP TO MXISLT */
/*                                        MISSILES */
/* RSAVE   REAL   SV2    - -      -       REAL SAVE ARRAY, REALS TO BE SAVED */
/*                                        ARE EQUIVALENCED TO THIS ARRAY */
/* TEMPB   REAL     -    - -      -       TEMPORARY WORKING VARIABLE */
/* TEMPC   REAL     -    - -      -       TEMPORARY WORKING VARIABLE */
/* TOF     REAL  MSLOUT  - X      SEC     MISSILE TIME OF FLIGHT */
/* VELMT   REAL  MSLIN   X -     FT/SEC   TARGET VELOCITY VECTOR IN ENU COORDS */
/* VTF1    REAL   SV2    - X     FT/SEC   1ST COMP OF TARGET VELOCITY IN */
/*                                        FIXED COORDS */
/* VTFI    REAL   SV2    - X     FT/SEC   IMAG COMP OF TARGET VELOCITY IN */
/*                                        FIXED COORDS */
/* VTFR    REAL   SV2    - X     FT/SEC   REAL COMP OF TARGET VELOCITY IN */
/*                                        FIXED COORDS */
/*                                                                    */
/******************************************************************** */
/*                                                                    */


/* ----------------------------------------------------------- */
/* -- LOCAL FUNCTION PROTOTYPES                             -- */
/* ----------------------------------------------------------- */

	 INT_32_T  islot, itempa;
	 INT_16_T  i, irbase, iibase, ilbase, msltyp, icount;
	 FLOAT_32_T tempb, tempc;

	 MSLIN_T   * mslin_ptr;
	 MSLOUT_T  * mslout_ptr;
	 SIMCON_T  * simcon_ptr;
	 /* Assign data pointers.  Storage for these structures   */
	 /* should be allocated elsewhere.                        */

	 mslin_ptr    = &MSLIN;
	 mslout_ptr   = &MSLOUT;
	 simcon_ptr   = &SIMCON;
	 icount = 0;

	 /* sv storage space allocated from header, */
	 /* because SV_MAIN was defined here.       */

	 sv_ptr       = &sv;

	 /* sv2 storage space allocated from header, */
	 /* because SV2_MAIN was defined here.       */

	 sv2_base_ptr = &sv2;

	 /* sv2_equivalence storage space allocated from header, */
	 /* because SV2_EQUIVALENCE_MAIN was defined here.       */

	 sv2_ptr      = &sv2_equivalence;

	 /*----------------------------------------------------------------*/
	 /* ASSIGN SV2 POINTERS                                            */
	 /*----------------------------------------------------------------*/

	 sv2_ptr->atnf1 = &sv2_base_ptr->rsave[0];
	 sv2_ptr->atnfi = &sv2_base_ptr->rsave[1];
	 sv2_ptr->atnfr = &sv2_base_ptr->rsave[2];
	 sv2_ptr->dlrf1 = &sv2_base_ptr->rsave[3];
	 sv2_ptr->dlrfi = &sv2_base_ptr->rsave[4];
	 sv2_ptr->dlrfr = &sv2_base_ptr->rsave[5];
	 sv2_ptr->dlvf1 = &sv2_base_ptr->rsave[6];
	 sv2_ptr->dlvfr = &sv2_base_ptr->rsave[7];
	 sv2_ptr->dlvfi = &sv2_base_ptr->rsave[8];
	 sv2_ptr->dt = &sv2_base_ptr->rsave[9];
	 sv2_ptr->dtfrac = &sv2_base_ptr->rsave[10];
	 sv2_ptr->dth = &sv2_base_ptr->rsave[11];
	 sv2_ptr->dvm = &sv2_base_ptr->rsave[12];
	 sv2_ptr->ftime = &sv2_base_ptr->rsave[13];
	 sv2_ptr->gravw = &sv2_base_ptr->rsave[14];
	 sv2_ptr->h = &sv2_base_ptr->rsave[15];
	 sv2_ptr->ometsq = &sv2_base_ptr->rsave[16];
	 sv2_ptr->r = &sv2_base_ptr->rsave[17];
	 sv2_ptr->rd = &sv2_base_ptr->rsave[18];
	 sv2_ptr->t = &sv2_base_ptr->rsave[19];
	 sv2_ptr->tmtogo = &sv2_base_ptr->rsave[20];
	 sv2_ptr->tout = &sv2_base_ptr->rsave[21];
	 sv2_ptr->tout2 = &sv2_base_ptr->rsave[22];
	 sv2_ptr->tvmi = &sv2_base_ptr->rsave[23];
	 sv2_ptr->tvmr = &sv2_base_ptr->rsave[24];
	 sv2_ptr->v = &sv2_base_ptr->rsave[25];
	 sv2_ptr->vd = &sv2_base_ptr->rsave[26];
	 sv2_ptr->vf1 = &sv2_base_ptr->rsave[27];
	 sv2_ptr->vfi = &sv2_base_ptr->rsave[28];
	 sv2_ptr->vfr = &sv2_base_ptr->rsave[29];
	 sv2_ptr->vtf1 = &sv2_base_ptr->rsave[30];
	 sv2_ptr->vtfr = &sv2_base_ptr->rsave[31];
	 sv2_ptr->vtfi = &sv2_base_ptr->rsave[32];
	 sv2_ptr->w = &sv2_base_ptr->rsave[33];
	 sv2_ptr->wd = &sv2_base_ptr->rsave[34];
	 sv2_ptr->ddt = &sv2_base_ptr->rsave[35];
	 sv2_ptr->ddt2 = &sv2_base_ptr->rsave[36];
	 sv2_ptr->ddt4 = &sv2_base_ptr->rsave[37];
	 sv2_ptr->nisave = &sv2_base_ptr->isave[0];
	 sv2_ptr->nlsave = &sv2_base_ptr->isave[1];
	 sv2_ptr->nrsave = &sv2_base_ptr->isave[2];
	 sv2_ptr->ildlg = &sv2_base_ptr->isave[3];
	 sv2_ptr->iter = &sv2_base_ptr->isave[4];
	 sv2_ptr->lclose = &sv2_base_ptr->lsave[0];
	 sv2_ptr->lguide = &sv2_base_ptr->lsave[1];
	 sv2_ptr->linit = &sv2_base_ptr->lsave[2];
	 sv2_ptr->lpostf = &sv2_base_ptr->lsave[3];
	 sv2_ptr->lthrst = &sv2_base_ptr->lsave[4];
	 sv2_ptr->lewsim = &sv2_base_ptr->lsave[5];
	 sv2_ptr->ldtmax = &sv2_base_ptr->lsave[6];

	 /**************************************************************** */
	 /* */
	 /* */
	 /*                        *************** */
	 /*                        * PWSMSL  1.0 * */
	 /*                        *************** */
	 /* */
	 /*                  INITIALIZATION AND RE-ENTRY */
	 /* */
	 /*     1.1 SIMULATION SETUP. */
	 /* */
	 /*         SET ID VARIABLE. */
	 /* */
	 /**************************************************************** */

	 mslout_ptr->genidm = 10502.0;

	 /* */
	 /*    1.1.1 IF ISLOT IS < ZERO, EXECUTE MASTER RESET AND RETURN. */
	 /* */
	 /**************************************************************** */

	 if (simcon_ptr->islot <= 0) {

		  for ( i=0 ; i<MXISLT ; i++ ) {
				itempa = MXISVL * (i);
				/* changed from itempa+3-1 */
				sv_ptr->lreent[itempa+3-1] = TRUE;
				mslout_ptr->lwdone[i] = TRUE;
				mslout_ptr->lewwdn[i] = FALSE;
				mslout_ptr->ldrcos[i] = TRUE;
		  }

		  for ( i=0 ; i<MXISLT ; i++ ) {
				ldbinit[i] = FALSE;
		  }

/*DSM !! */
		  /* Read data parameters for unmodifiable Fortran simulation. */
		  /* itype = 101                                               */
/*        rddbum01(); */
/*        ldbinit[0] = TRUE; */

		  /* Read data parameters for SimBuilder Data file             */
		  /* itype = 200                                               */
		  data_file	*dfile = new data_file;
		  dfile->load_parms();
		  delete dfile;
		  ldbinit[99] = TRUE;
/*DSM !! */

		  goto CONTINUE_6000;
	 }

	 /* */
	 /*     1.1.2 IF islot IS OUT OF BOUNDS, SET ERROR CODE AND RETURN. */
	 /* */
	 /**************************************************************** */

	if (simcon_ptr->islot >= MXISLT) {        /* Changed for 0 based arrays SGF*/
		  mslout_ptr->ierror[MXIERR - 1] = 3;     /* Changed for 0 based arrays SGF*/
		  goto CONTINUE_6000;
	 }

	 islot = simcon_ptr->islot - 1;

	 /* */
	 /*     1.1.3 SET UP BASE OFFSET INTO EACH OF THE SAVE ARRAYS. */
	 /*           IF simcon_ptr>itype IS OUT OF BOUNDS, SET ERROR CODE AND RETURN. */
	 /*           IF simcon_ptr>lxterm IS TRUE, SET ERROR CODE AND TERMINATE SIMULATION. */
	 /* */
	 /**************************************************************** */

	 irbase = (INT_16_T) (MXISVR * (simcon_ptr->islot-1));
	 iibase = (INT_16_T) (MXISVI * (simcon_ptr->islot-1));
	 ilbase = (INT_16_T) (MXISVL * (simcon_ptr->islot-1));

/*DSM !! */
	 if (simcon_ptr->itype>=201 || simcon_ptr->itype<=100) {
/*DSM !! */
/*    if (simcon_ptr->itype>=200 || simcon_ptr->itype<=100) { */
		  mslout_ptr->ierror[islot] = 2;
		  goto CONTINUE_5200;
	 }

	 if (simcon_ptr->lxterm) {
		  mslout_ptr->ierror[islot] = 5;
		  goto CONTINUE_5200;
	 }

	 /* */
	 /*     1.1.4 NO ERROR UP TO THIS POINT, SET ERROR CODE TO ZERO AND */
	 /*           SET msltyp. */
	 /* */
	 /**************************************************************** */

	 mslout_ptr->ierror[islot] = 0;
	 msltyp = (INT_16_T) (simcon_ptr->itype - 100);

	 /* */
	 /*     1.2 TARGET SETUP AND BRANCHING. */
	 /* */
	 /*     1.2.1 FOR MODE 5, INITIALIZE OR UPDATE TARGET VELOCITY. */
	 /*           BRANCH TO PROPER PART OF SUBROUTINE: */
	 /*                            1300 = INITIALIZATION */
	 /*                            2000 = TRAJECTORY LOOP */
	 /*                            4000 = POST FLIGHT */
	 /*           IF NOT INITIALIZATION, RESTORE SAVED VARIABLES FROM */
	 /*           SAVE ARRAYS. */
	 /* */
	 /**************************************************************** */

	 if (simcon_ptr->lmode3)
		  goto CONTINUE_1220;                                 /* MODE3 */

	 if (sv_ptr->lreent[ilbase+3-1])
		  goto CONTINUE_1300;

CONTINUE_1210:

	 itempa = sv_ptr->ireent[iibase+3-1];

	 for ( i=0 ; i<itempa ; i++ ) {
		  sv2_base_ptr->rsave[i] = sv_ptr->reent[irbase+i];
	 }

	 itempa = sv_ptr->ireent[iibase+1-1];

	 for ( i=0 ; i<itempa ; i++ ) {
		  sv2_base_ptr->isave[i] = sv_ptr->ireent[iibase+i];
	 }

	 itempa = sv_ptr->ireent[iibase+2-1];

	 for ( i=0 ; i<itempa ; i++ ) {
		  sv2_base_ptr->lsave[i] = sv_ptr->lreent[ilbase+i];
	 }

	 if (!simcon_ptr->lmode3) {
		  *sv2_ptr->vtf1 = mslin_ptr->velmt[islot][1];
		  *sv2_ptr->vtfr = mslin_ptr->velmt[islot][0];
		  *sv2_ptr->vtfi = mslin_ptr->velmt[islot][2];
	 }

	 if (*sv2_ptr->lpostf)
		  goto CONTINUE_4000;

	 goto CONTINUE_2000;

	 /* */
	 /*     1.2.2 FOR MODE 3, INITIALIZE icount. */
	 /*           IF NUMBER OF LOOPS TO BE EXECUTED IS LESS THAN ZERO, */
	 /*           RESET TO ONE AND SET ERROR CODE. */
	 /*           BRANCH TO PROPER PART OF SUBROUTINE. */
	 /*                            1225 = INITIALIZATION */
	 /*                            2000 = TRAJECTORY LOOP */
	 /*                            4000 = POST FLIGHT */
	 /* */
	 /**************************************************************** */

CONTINUE_1220:

	 icount = 1;                                   /* MODE3 */
	 if (simcon_ptr->nloops<=0) {                  /* MODE3 */
		  mslout_ptr->ierror[islot] = 4;            /* MODE3 */
		  simcon_ptr->nloops = 1;                   /* MODE3 */
	 }                                             /* MODE3 */

	 if (!sv_ptr->lreent[ilbase+3-1])
		  goto CONTINUE_1210;                       /* MODE3 */

	 /*                                                        */
	 /* INITIALIZE MODE 3 TARGET VELOCITY, TARGET ACCELERATION */
	 /* NORMAL TO THE VELOCITY VECTOR AND TURNING RATE OF      */
	 /* VELOCITY VECTOR SQUARED                                */
	 /*                                                        */

	 *sv2_ptr->vtf1 = mslin_ptr->velmt[islot][1];   /* MODE3 */
	 *sv2_ptr->vtfr = mslin_ptr->velmt[islot][0];   /* MODE3 */
	 *sv2_ptr->vtfi = mslin_ptr->velmt[islot][2];   /* MODE3 */

	 tempb = *sv2_ptr->vtf1**sv2_ptr->vtf1 +        /* MODE3 */
				*sv2_ptr->vtfr**sv2_ptr->vtfr +
				*sv2_ptr->vtfi**sv2_ptr->vtfi;

	 *sv2_ptr->atnf1 = 0.0;                         /* MODE3 */
	 *sv2_ptr->atnfr = 0.0;                         /* MODE3 */
	 *sv2_ptr->atnfi = 0.0;                         /* MODE3 */

	 *sv2_ptr->ometsq = 0.0;                        /* MODE3 */

	 if (tempb >= 0.0001) {                         /* MODE3 */

		  tempc = ( *sv2_ptr->vtf1*mslin_ptr->accmt[islot][1] +  /* MODE3 */
						*sv2_ptr->vtfr*mslin_ptr->accmt[islot][0] +
						*sv2_ptr->vtfi*mslin_ptr->accmt[islot][2] ) / tempb;

		  *sv2_ptr->atnf1 = mslin_ptr->accmt[islot][1] -
								  tempc**sv2_ptr->vtf1;    /* MODE3 */

		  *sv2_ptr->atnfr = mslin_ptr->accmt[islot][0] -
								  tempc**sv2_ptr->vtfr;    /* MODE3 */

		  *sv2_ptr->atnfi = mslin_ptr->accmt[islot][2] -
								  tempc**sv2_ptr->vtfi;    /* MODE3 */

		  *sv2_ptr->ometsq = (*sv2_ptr->atnf1**sv2_ptr->atnf1 +  /* MODE3 */
									 *sv2_ptr->atnfr**sv2_ptr->atnfr +
									 *sv2_ptr->atnfi**sv2_ptr->atnfi) / tempb;
	 }

	 /* */
	 /*     1.3 CALL MISSILE PECULIAR INITIALIZATION SUBROUTINE. */
	 /* */
	 /**************************************************************** */

CONTINUE_1300:

	 *sv2_ptr->vtf1 = mslin_ptr->velmt[islot][1];
	 *sv2_ptr->vtfr = mslin_ptr->velmt[islot][0];
	 *sv2_ptr->vtfi = mslin_ptr->velmt[islot][2];

	 switch (msltyp) {
/*
	 case 1:
		  {
				intum01();
				break;
		  }
	 case 2:
		  {
				intm02();
				break;
		  }
	 case 3:
		  {
				intm03();
				break;
		  }
	 case 4:
		  {
				intm04();
				break;
		  }
	 case 5:
		  {
				intm05();
				break;
		  }
	 case 6:
		  {
				intm06();
				break;
		  }
	 case 7:
		  {
				intm07();
				break;
		  }
	 case 8:
		  {
				intm08();
				break;
		  }
	 case 9:
		  {
				intm09();
				break;
		  }
	 case 10:
		  {
				intm10();
				break;
		  }
	 case 11:
		  {
				intm11();
				break;
		  }
	 case 12:
		  {
				intm12();
				break;
		  }
	 case 13:
		  {
				intm13();
				break;
		  }
	 case 14:
		  {
				intm14();
				break;
		  }
	 case 15:
		  {
				intm15();
				break;
		  }
	 case 16:
		  {
				intm16();
				break;
		  }
	 case 17:
		  {
				intm17();
				break;
		  }
	 case 18:
		  {
				intm18();
				break;
		  }
	 case 19:
		  {
				intm19();
				break;
		  }
	 case 20:
		  {
				intm20();
				break;
		  }
	 case 21:
		  {
				intm21();
				break;
		  }
	 case 22:
		  {
				intm22();
				break;
		  }
	 case 23:
		  {
				intm23();
				break;
		  }
	 case 24:
		  {
				intm24();
				break;
		  }
	 case 25:
		  {
				intm25();
				break;
		  }
	 case 26:
		  {
				intm26();
				break;
		  }
	 case 27:
		  {
				intm27();
				break;
		  }
	 case 28:
		  {
				intm28();
				break;
		  }
	 case 29:
		  {
				intm29();
				break;
		  }
	 case 30:
		  {
				intm30();
				break;
		  }
	 case 31:
		  {
				intm31();
				break;
		  }
	 case 32:
		  {
				intm32();
				break;
		  }
	 case 33:
		  {
				intm33();
				break;
		  }
	 case 34:
		  {
				intm34();
				break;
		  }
	 case 35:
		  {
				intm35();
				break;
		  }
	 case 36:
		  {
				intm36();
				break;
		  }
	 case 37:
		  {
				intm37();
				break;
		  }
	 case 38:
		  {
				intm38();
				break;
		  }
	 case 39:
		  {
				intm39();
				break;
		  }
	 case 40:
		  {
				intm40();
				break;
		  }
	 case 41:
		  {
				intm41();
				break;
		  }
	 case 42:
		  {
				intm42();
				break;
		  }
	 case 43:
		  {
				intm43();
				break;
		  }
	 case 44:
		  {
				intm44();
				break;
		  }
	 case 45:
		  {
				intm45();
				break;
		  }
	 case 46:
		  {
				intm46();
				break;
		  }
	 case 47:
		  {
				intm47();
				break;
		  }
	 case 48:
		  {
				intm48();
				break;
		  }
	 case 49:
		  {
				intm49();
				break;
		  }
	 case 50:
		  {
				intm50();
				break;
		  }
	 case 51:
		  {
				intm51();
				break;
		  }
	 case 52:
		  {
				intm52();
				break;
		  }
	 case 53:
		  {
				intm53();
				break;
		  }
	 case 54:
		  {
				intm54();
				break;
		  }
	 case 55:
		  {
				intm55();
				break;
		  }
	 case 56:
		  {
				intm56();
				break;
		  }
	 case 57:
		  {
				intm57();
				break;
		  }
	 case 58:
		  {
				intm58();
				break;
		  }
	 case 59:
		  {
				intm59();
				break;
		  }
	 case 60:
		  {
				intm60();
				break;
		  }
	 case 61:
		  {
				intm61();
				break;
		  }
	 case 62:
		  {
				intm62();
				break;
		  }
	 case 63:
		  {
				intm63();
				break;
		  }
	 case 64:
		  {
				intm64();
				break;
		  }
	 case 65:
		  {
				intm65();
				break;
		  }
	 case 66:
		  {
				intm66();
				break;
		  }
	 case 67:
		  {
				intm67();
				break;
		  }
	 case 68:
		  {
				intm68();
				break;
		  }
	 case 69:
		  {
				intm69();
				break;
		  }
	 case 70:
		  {
				intm70();
				break;
		  }
	 case 71:
		  {
				intm71();
				break;
		  }
	 case 72:
		  {
				intm72();
				break;
		  }
	 case 73:
		  {
				intm73();
				break;
		  }
	 case 74:
		  {
				intm74();
				break;
		  }
	 case 75:
		  {
				intm75();
				break;
		  }
	 case 76:
		  {
				intm76();
				break;
		  }
	 case 77:
		  {
				intm77();
				break;
		  }
	 case 78:
		  {
				intm78();
				break;
		  }
	 case 79:
		  {
				intm79();
				break;
		  }
	 case 80:
		  {
				intm80();
				break;
		  }
	 case 81:
		  {
				intm81();
				break;
		  }
	 case 82:
		  {
				intm82();
				break;
		  }
	 case 83:
		  {
				intm83();
				break;
		  }
	 case 84:
		  {
				intm84();
				break;
		  }
	 case 85:
		  {
				intm85();
				break;
		  }
	 case 86:
		  {
				intm86();
				break;
		  }
	 case 87:
		  {
				intm87();
				break;
		  }
	 case 88:
		  {
				intm88();
				break;
		  }
	 case 89:
		  {
				intm89();
				break;
		  }
	 case 90:
		  {
				intm90();
				break;
		  }
	 case 91:
		  {
				intm91();
				break;
		  }
	 case 92:
		  {
				intm92();
				break;
		  }
	 case 93:
		  {
				intm93();
				break;
		  }
	 case 94:
		  {
				intm94();
				break;
		  }
	 case 95:
		  {
				intm95();
				break;
		  }
	 case 96:
		  {
				intm96();
				break;
		  }
	 case 97:
		  {
				intm97();
				break;
		  }
	 case 98:
		  {
				intm98();
				break;
		  }
	 case 99:
		  {
				intm99();
				break;
		  }
*/
	 case 100:
		  {
			  faacsims::int_generic();

				break;
		  }
	 default:
		  {
				mslout_ptr->ierror[islot] = 2;
				goto CONTINUE_5200;
		  }
	 }

	 if (mslout_ptr->ierror[islot] != 0)
		  goto CONTINUE_5200;

	 if (mslout_ptr->ifail[islot] != 0)
		  goto CONTINUE_5100;

	 /* */
	 /*     1.4 CONCLUDE SECTION 1. */
	 /* */
	 /*         BRANCH TO SECTION 3 TO - */
	 /*                MODE 5 - SAVE REENTRANT VARIABLES AND RETURN TO */
	 /*                         CALLING PROGRAM */
	 /*                MODE 3 - INCREMENT icount AND CHECK FOR POSSIBLE */
	 /*                         RETURN */
	 /* */
	 /**************************************************************** */

	 goto CONTINUE_3100;

	 /* */
	 /* */
	 /*                        *************** */
	 /*                        * PWSMSL  2.0 * */
	 /*                        *************** */
	 /* */
	 /*                        TRAJECTORY LOOP */
	 /* */
	 /**************************************************************** */

CONTINUE_2000:

	 /* */
	 /*     2.1 CALL MISSILE PECULIAR SUBROUTINE TO INCREMENT MISSILE */
	 /*         TRAJECTORY. */
	 /* */
	 /**************************************************************** */

	 switch (msltyp) {
/*
	 case 1:
		  {
				dynum01();
				break;
		  }
	 case 2:
		  {
				dynm02();
				break;
		  }
	 case 3:
		  {
				dynm03();
				break;
		  }
	 case 4:
		  {
				dynm04();
				break;
		  }
	 case 5:
		  {
				dynm05();
				break;
		  }
	 case 6:
		  {
				dynm06();
				break;
		  }
	 case 7:
		  {
				dynm07();
				break;
		  }
	 case 8:
		  {
				dynm08();
				break;
		  }
	 case 9:
		  {
				dynm09();
				break;
		  }
	 case 10:
		  {
				dynm10();
				break;
		  }
	 case 11:
		  {
				dynm11();
				break;
		  }
	 case 12:
		  {
				dynm12();
				break;
		  }
	 case 13:
		  {
				dynm13();
				break;
		  }
	 case 14:
		  {
				dynm14();
				break;
		  }
	 case 15:
		  {
				dynm15();
				break;
		  }
	 case 16:
		  {
				dynm16();
				break;
		  }
	 case 17:
		  {
				dynm17();
				break;
		  }
	 case 18:
		  {
				dynm18();
				break;
		  }
	 case 19:
		  {
				dynm19();
				break;
		  }
	 case 20:
		  {
				dynm20();
				break;
		  }
	 case 21:
		  {
				dynm21();
				break;
		  }
	 case 22:
		  {
				dynm22();
				break;
		  }
	 case 23:
		  {
				dynm23();
				break;
		  }
	 case 24:
		  {
				dynm24();
				break;
		  }
	 case 25:
		  {
				dynm25();
				break;
		  }
	 case 26:
		  {
				dynm26();
				break;
		  }
	 case 27:
		  {
				dynm27();
				break;
		  }
	 case 28:
		  {
				dynm28();
				break;
		  }
	 case 29:
		  {
				dynm29();
				break;
		  }
	 case 30:
		  {
				dynm30();
				break;
		  }
	 case 31:
		  {
				dynm31();
				break;
		  }
	 case 32:
		  {
				dynm32();
				break;
		  }
	 case 33:
		  {
				dynm33();
				break;
		  }
	 case 34:
		  {
				dynm34();
				break;
		  }
	 case 35:
		  {
				dynm35();
				break;
		  }
	 case 36:
		  {
				dynm36();
				break;
		  }
	 case 37:
		  {
				dynm37();
				break;
		  }
	 case 38:
		  {
				dynm38();
				break;
		  }
	 case 39:
		  {
				dynm39();
				break;
		  }
	 case 40:
		  {
				dynm40();
				break;
		  }
	 case 41:
		  {
				dynm41();
				break;
		  }
	 case 42:
		  {
				dynm42();
				break;
		  }
	 case 43:
		  {
				dynm43();
				break;
		  }
	 case 44:
		  {
				dynm44();
				break;
		  }
	 case 45:
		  {
				dynm45();
				break;
		  }
	 case 46:
		  {
				dynm46();
				break;
		  }
	 case 47:
		  {
				dynm47();
				break;
		  }
	 case 48:
		  {
				dynm48();
				break;
		  }
	 case 49:
		  {
				dynm49();
				break;
		  }
	 case 50:
		  {
				dynm50();
				break;
		  }
	 case 51:
		  {
				dynm51();
				break;
		  }
	 case 52:
		  {
				dynm52();
				break;
		  }
	 case 53:
		  {
				dynm53();
				break;
		  }
	 case 54:
		  {
				dynm54();
				break;
		  }
	 case 55:
		  {
				dynm55();
				break;
		  }
	 case 56:
		  {
				dynm56();
				break;
		  }
	 case 57:
		  {
				dynm57();
				break;
		  }
	 case 58:
		  {
				dynm58();
				break;
		  }
	 case 59:
		  {
				dynm59();
				break;
		  }
	 case 60:
		  {
				dynm60();
				break;
		  }
	 case 61:
		  {
				dynm61();
				break;
		  }
	 case 62:
		  {
				dynm62();
				break;
		  }
	 case 63:
		  {
				dynm63();
				break;
		  }
	 case 64:
		  {
				dynm64();
				break;
		  }
	 case 65:
		  {
				dynm65();
				break;
		  }
	 case 66:
		  {
				dynm66();
				break;
		  }
	 case 67:
		  {
				dynm67();
				break;
		  }
	 case 68:
		  {
				dynm68();
				break;
		  }
	 case 69:
		  {
				dynm69();
				break;
		  }
	 case 70:
		  {
				dynm70();
				break;
		  }
	 case 71:
		  {
				dynm71();
				break;
		  }
	 case 72:
		  {
				dynm72();
				break;
		  }
	 case 73:
		  {
				dynm73();
				break;
		  }
	 case 74:
		  {
				dynm74();
				break;
		  }
	 case 75:
		  {
				dynm75();
				break;
		  }
	 case 76:
		  {
				dynm76();
				break;
		  }
	 case 77:
		  {
				dynm77();
				break;
		  }
	 case 78:
		  {
				dynm78();
				break;
		  }
	 case 79:
		  {
				dynm79();
				break;
		  }
	 case 80:
		  {
				dynm80();
				break;
		  }
	 case 81:
		  {
				dynm81();
				break;
		  }
	 case 82:
		  {
				dynm82();
				break;
		  }
	 case 83:
		  {
				dynm83();
				break;
		  }
	 case 84:
		  {
				dynm84();
				break;
		  }
	 case 85:
		  {
				dynm85();
				break;
		  }
	 case 86:
		  {
				dynm86();
				break;
		  }
	 case 87:
		  {
				dynm87();
				break;
		  }
	 case 88:
		  {
				dynm88();
				break;
		  }
	 case 89:
		  {
				dynm89();
				break;
		  }
	 case 90:
		  {
				dynm90();
				break;
		  }
	 case 91:
		  {
				dynm91();
				break;
		  }
	 case 92:
		  {
				dynm92();
				break;
		  }
	 case 93:
		  {
				dynm93();
				break;
		  }
	 case 94:
		  {
				dynm94();
				break;
		  }
	 case 95:
		  {
				dynm95();
				break;
		  }
	 case 96:
		  {
				dynm96();
				break;
		  }
	 case 97:
		  {
				dynm97();
				break;
		  }
	 case 98:
		  {
				dynm98();
				break;
		  }
	 case 99:
		  {
				dynm99();
				break;
		  }
*/
	 case 100:
		  {

				dyn_generic();
				break;
		  }
	 default:
		  {
				mslout_ptr->ierror[islot] = 2;
				goto CONTINUE_5200;
		  }
	 }

	 if ( mslout_ptr->ierror[islot] != 0)
		  goto CONTINUE_5200;

	 if (mslout_ptr->ifail[islot] != 0)
		  goto CONTINUE_5100;

	 /* */
	 /* */
	 /*                        *************** */
	 /*                        * PWSMSL  3.0 * */
	 /*                        *************** */
	 /* */
	 /*                       END OF ITERATION */
	 /*                      (NOT END OF FLIGHT) */
	 /* */
	 /*     3.1 IF MODE 3, CHECK NO. OF ITERATIONS AGAINST simcon_ptr->nloops. */
	 /*         IF NO. OF ITERATIONS IS GE simcon_ptr->nloops, RETURN TO EXECUTIVE. */
	 /*         OTHERWISE, CONTINUE SIMULATION BY BRANCHING TO PROPER */
	 /*         SECTION. */
	 /* */
	 /**************************************************************** */

CONTINUE_3100:

	 if (simcon_ptr->lmode3) {                          /* MODE3 */
		  if (icount < simcon_ptr->nloops) {             /* MODE3 */

				if (*sv2_ptr->lpostf)
					 goto CONTINUE_4000;                    /* MODE3 */

				icount = icount+1;                         /* MODE3 */

				goto CONTINUE_2000;                        /* MODE3 */
		  }
	 }

	 /* */
	 /*     3.2 SAVE VARIABLES SO THEY CAN BE RESTORED FOR REENTRANCY, */
	 /*         AND RETURN TO EXECUTIVE. */
	 /* */
	 /**************************************************************** */

	 for ( i=0 ; i<*sv2_ptr->nrsave ; i++ ) {
		  sv_ptr->reent[irbase + i] = sv2_base_ptr->rsave[i];
	 }

	 for ( i=0 ; i<*sv2_ptr->nisave ; i++ ) {
		  sv_ptr->ireent[iibase + i] = sv2_base_ptr->isave[i];
	 }

	 for ( i=0 ; i<*sv2_ptr->nlsave ; i++ ) {
		  sv_ptr->lreent[ilbase + i] = sv2_base_ptr->lsave[i];
	 }

	 goto CONTINUE_6000;

	 /* */
	 /* */
	 /*                        *************** */
	 /*                        * PWSMSL  4.0 * */
	 /*                        *************** */
	 /* */
	 /*                          POST FLIGHT */
	 /* */
	 /*     4.1 CHECK simcon_ptr>itype FOR PROPER INPUT VALUE AND */
	 /*         CALL MISSILE PECULIAR SUBROUTINE TO COMPUTE */
	 /*         PK VALUE. */
	 /* */
	 /**************************************************************** */

CONTINUE_4000:

	 switch (msltyp) {
/*
	 case 1:
		  {
				pstum01();
				break;
		  }
	 case 2:
		  {
				pstm02();
				break;
		  }
	 case 3:
		  {
				pstm03();
				break;
		  }
	 case 4:
		  {
				pstm04();
				break;
		  }
	 case 5:
		  {
				pstm05();
				break;
		  }
	 case 6:
		  {
				pstm06();
				break;
		  }
	 case 7:
		  {
				pstm07();
				break;
		  }
	 case 8:
		  {
				pstm08();
				break;
		  }
	 case 9:
		  {
				pstm09();
				break;
		  }
	 case 10:
		  {
				pstm10();
				break;
		  }
	 case 11:
		  {
				pstm11();
				break;
		  }
	 case 12:
		  {
				pstm12();
				break;
		  }
	 case 13:
		  {
				pstm13();
				break;
		  }
	 case 14:
		  {
				pstm14();
				break;
		  }
	 case 15:
		  {
				pstm15();
				break;
		  }
	 case 16:
		  {
				pstm16();
				break;
		  }
	 case 17:
		  {
				pstm17();
				break;
		  }
	 case 18:
		  {
				pstm18();
				break;
		  }
	 case 19:
		  {
				pstm19();
				break;
		  }
	 case 20:
		  {
				pstm20();
				break;
		  }
	 case 21:
		  {
				pstm21();
				break;
		  }
	 case 22:
		  {
				pstm22();
				break;
		  }
	 case 23:
		  {
				pstm23();
				break;
		  }
	 case 24:
		  {
				pstm24();
				break;
		  }
	 case 25:
		  {
				pstm25();
				break;
		  }
	 case 26:
		  {
				pstm26();
				break;
		  }
	 case 27:
		  {
				pstm27();
				break;
		  }
	 case 28:
		  {
				pstm28();
				break;
		  }
	 case 29:
		  {
				pstm29();
				break;
		  }
	 case 30:
		  {
				pstm30();
				break;
		  }
	 case 31:
		  {
				pstm31();
				break;
		  }
	 case 32:
		  {
				pstm32();
				break;
		  }
	 case 33:
		  {
				pstm33();
				break;
		  }
	 case 34:
		  {
				pstm34();
				break;
		  }
	 case 35:
		  {
				pstm35();
				break;
		  }
	 case 36:
		  {
				pstm36();
				break;
		  }
	 case 37:
		  {
				pstm37();
				break;
		  }
	 case 38:
		  {
				pstm38();
				break;
		  }
	 case 39:
		  {
				pstm39();
				break;
		  }
	 case 40:
		  {
				pstm40();
				break;
		  }
	 case 41:
		  {
				pstm41();
				break;
		  }
	 case 42:
		  {
				pstm42();
				break;
		  }
	 case 43:
		  {
				pstm43();
				break;
		  }
	 case 44:
		  {
				pstm44();
				break;
		  }
	 case 45:
		  {
				pstm45();
				break;
		  }
	 case 46:
		  {
				pstm46();
				break;
		  }
	 case 47:
		  {
				pstm47();
				break;
		  }
	 case 48:
		  {
				pstm48();
				break;
		  }
	 case 49:
		  {
				pstm49();
				break;
		  }
	 case 50:
		  {
				pstm50();
				break;
		  }
	 case 51:
		  {
				pstm51();
				break;
		  }
	 case 52:
		  {
				pstm52();
				break;
		  }
	 case 53:
		  {
				pstm53();
				break;
		  }
	 case 54:
		  {
				pstm54();
				break;
		  }
	 case 55:
		  {
				pstm55();
				break;
		  }
	 case 56:
		  {
				pstm56();
				break;
		  }
	 case 57:
		  {
				pstm57();
				break;
		  }
	 case 58:
		  {
				pstm58();
				break;
		  }
	 case 59:
		  {
				pstm59();
				break;
		  }
	 case 60:
		  {
				pstm60();
				break;
		  }
	 case 61:
		  {
				pstm61();
				break;
		  }
	 case 62:
		  {
				pstm62();
				break;
		  }
	 case 63:
		  {
				pstm63();
				break;
		  }
	 case 64:
		  {
				pstm64();
				break;
		  }
	 case 65:
		  {
				pstm65();
				break;
		  }
	 case 66:
		  {
				pstm66();
				break;
		  }
	 case 67:
		  {
				pstm67();
				break;
		  }
	 case 68:
		  {
				pstm68();
				break;
		  }
	 case 69:
		  {
				pstm69();
				break;
		  }
	 case 70:
		  {
				pstm70();
				break;
		  }
	 case 71:
		  {
				pstm71();
				break;
		  }
	 case 72:
		  {
				pstm72();
				break;
		  }
	 case 73:
		  {
				pstm73();
				break;
		  }
	 case 74:
		  {
				pstm74();
				break;
		  }
	 case 75:
		  {
				pstm75();
				break;
		  }
	 case 76:
		  {
				pstm76();
				break;
		  }
	 case 77:
		  {
				pstm77();
				break;
		  }
	 case 78:
		  {
				pstm78();
				break;
		  }
	 case 79:
		  {
				pstm79();
				break;
		  }
	 case 80:
		  {
				pstm80();
				break;
		  }
	 case 81:
		  {
				pstm81();
				break;
		  }
	 case 82:
		  {
				pstm82();
				break;
		  }
	 case 83:
		  {
				pstm83();
				break;
		  }
	 case 84:
		  {
				pstm84();
				break;
		  }
	 case 85:
		  {
				pstm85();
				break;
		  }
	 case 86:
		  {
				pstm86();
				break;
		  }
	 case 87:
		  {
				pstm87();
				break;
		  }
	 case 88:
		  {
				pstm88();
				break;
		  }
	 case 89:
		  {
				pstm89();
				break;
		  }
	 case 90:
		  {
				pstm90();
				break;
		  }
	 case 91:
		  {
				pstm91();
				break;
		  }
	 case 92:
		  {
				pstm92();
				break;
		  }
	 case 93:
		  {
				pstm93();
				break;
		  }
	 case 94:
		  {
				pstm94();
				break;
		  }
	 case 95:
		  {
				pstm95();
				break;
		  }
	 case 96:
		  {
				pstm96();
				break;
		  }
	 case 97:
		  {
				pstm97();
				break;
		  }
	 case 98:
		  {
				pstm98();
				break;
		  }
	 case 99:
		  {
				pstm99();
				break;
		  }
*/
	 case 100:
		  {
				pst_generic();
				break;
		  }
	 default:
		  {
				mslout_ptr->ierror[islot] = 2;
				goto CONTINUE_5200;
		  }
	 }

	 /* */
	 /*     4.2 CHECK FOR PK LESS THAN REQUIRED VALUE. */
	 /* */
	 /**************************************************************** */

	 if (mslout_ptr->pk[islot] < mslin_ptr->pkchk[islot])
		  mslout_ptr->ifail[islot] = 31;

	 /* */
	 /* */
	 /*                      ************** */
	 /*                      * PWSMSL 5.0 * */
	 /*                      ************** */
	 /* */
	 /*                      END OF RUN */
	 /* */
	 /*     5.1 ENTRY POINT FOR FAILURE OR POST FLIGHT TERMINATION. */
	 /* */
	 /**************************************************************** */

CONTINUE_5100:

	 mslout_ptr->tof[islot] = *sv2_ptr->ftime;

	 /* */
	 /*     5.2 ENTRY POINT FOR simcon_ptr>lxterm TERMINATION. */
	 /*         REINITIALIZE FLAGS: */
	 /*                 lwdone FOR NON-EW SIMULATIONS */
	 /*                 lewwdn FOR EW SIMULATIONS */
	 /*                 lreent(ilbase+3) = LINIT = INTIALIZATION FLAG */
	 /*                 ldrcos TO INDICATE DCML AND DCMT NEEDED UPON */
	 /*                    INITIALIZATION */
	 /* */
	 /**************************************************************** */

CONTINUE_5200:

	 if ( !*sv2_ptr->lewsim ) {

		  mslout_ptr->lwdone[islot] = TRUE;

	 } else {

		  mslout_ptr->lewwdn[islot] = TRUE;

	 }

	 sv_ptr->lreent[ilbase + 3 - 1] = TRUE;
	 mslout_ptr->ldrcos[islot] = TRUE;

	 /*                                                                */
	 /*                                                                */
	 /*                        ***************                         */
	 /*                        * PWSMSL  6.0 *                         */
	 /*                        ***************                         */
	 /*                                                                */
	 /*                   RETURN TO CALLING PROGRAM                    */
	 /*                                                                */
	 /**************************************************************** */

CONTINUE_6000:
	 return;


	 /*                                                                */
	 /*     mslout_ptr->ifail ERROR CODES                                          */
	 /*_______________________________________________________________ */
	 /*                                                                */
	 /*     0  SUCCESSFUL FLIGHT */
	 /*     1  EXCESSIVE LAG HEADING */
	 /*     2  EXCESSIVE LEAD HEADING */
	 /*     3  INSIDE MINIMUM RANGE */
	 /*     4  OUTSIDE MAXIMUM RANGE */
	 /*     5  INSUFFICIENT MISSILE VELOCITY */
	 /*     6  GIMBAL LIMIT EXCEEDED */
	 /*     7  SEEKER LOST LOCK - EXCESSIVE LOS RATE */
	 /*     8  EXCEEDED MISSILE MANUEVER CAPABILITY */
	 /*     9  INTERCEPTOR RADAR NOT LOCKED AT LAUNCH */
	 /*    10  INSUFFICIENT CLOSING VELOCITY AT LAUNCH */
	 /*    11  SEAM TONE ABSENT (TRAINING SIDEWINDER) */
	 /*    12  SENSOR MASKED BY TERRAIN */
	 /*    13  MISSILE ACQUIRED SUN */
	 /*    14  LAUNCHER RADAR BROKE LOCK */
	 /*        LAUNCHER RADAR OUTSIDE GIMBAL LIMITS */
	 /*    15  REPLICA SENSOR DEFEATED */
	 /*    16  INTERCEPT TIME LESS THAN SAFE ARMING */
	 /*    17  INADEQUATE MISSILE SETTLING TIME */
	 /*    18  EXCEEDED ALLOWABLE MISS DISTANCE */
	 /*    20  EXCEEDED MAXIMUM FLIGHT TIME */
	 /*    23  SEAM ANGLE OR TONE NOT AVAILABLE/INCORRECT */
	 /*    24  IR SIGNAL STRENGTH ADVERSELY AFFECTED SEEKER PER- */
	 /*        FORMANCE AT LAUNCH */
	 /*    26  POSSIBLE CLUTTER */
	 /*    27  RATE OF CHANGE OF MISSILE CLOSING VELOCITY */
	 /*        TOO LARGE FOR MISSILE TO TRACK DOPPLER */
	 /*    28  WIDE DOPPLER GATE SELECTED (RADAR MISSILES) */
	 /*    29  INSUFFICIENT CLOSING RATE */
	 /*    30  DOGFIGHT MODE IMPROPERLY SET */
	 /*    31  WEAPON PK < PKCHK */
	 /*    32  NO IR TARGET CAPABILITY IN FRONT HEMISPHERE */
	 /*    33  IR SIGNAL STRENGTH ADVERSELY AFFECTED SEEKER PER- */
	 /*        FORMANCE DURING FLIGHT */
	 /*    34  HIGH LAUNCHER ANGLE OF ATTACK/SIDESLIP ADVERSELY */
	 /*        AFFECTED MISSILE PERFORMANCE */
	 /*    35  INCORRECT OR OUT OF RANGE INPUT */
	 /*    36  OUTSIDE MISSILE SEEKER RANGE */
	 /*    37  INSUFFICIENT LEAD HEADING */
	 /*    38  SEEKER FOV EXCEEDED */
	 /*    39  EXCESSIVE ANGLE OFF TAIL */
	 /*    41  EXCEED LAUNCHER G LIMIT */
	 /*    42  CONTROL BURNT OUT */
	 /*    43  RADAR STATUS (RADAR TURNED OFF DURING FLIGHT) */
	 /*    44  MINIMUM ANGLE WITH HORIZON ATTAINED */
	 /*    45  MISSILE INTERCEPTED GROUND */
	 /*    47  MISSILE MODEL INVALID */
	 /*    48  SENSOR ELEVATION GIMBAL LOCK */
	 /*    49  ROLL GYRO GIMBAL LOCK */
	 /* 50-60  RESERVED FOR FUTURE USE */
	 /*    61  SENSOR KILLED BEFORE WEAPON INTERCEPT */
	 /*    62  NO TARGET, NOT GENERATED IN WEAPON CPU */
	 /*    63  SIMULATION NOT AVAILABLE */
	 /*    64  MISSILE FAILED TO LEAVE RAIL */
	 /*    65  OUT OF AIM7 MISSILES */
	 /*    66  OUT OF AIM9 MISSILES */
	 /*    67  TARGET AIRCRAFT HAS ALREADY BEEN SCORED DEAD */
	 /*        WHEN FIGHTER SHOOTS */
	 /*    68  TARGET IS SCORED DEAD AFTER FIGHTER SHOOTS */
	 /*        BUT BEFORE MISSILE INTERCEPTS */
	 /*    69  AIM9 SHOT IS ATTEMPTED WHEN SYSTEM DETECTS */
	 /*        NO COOLANT HAS BEEN PRESENT */
	 /*    70  AIM7 MISSILE TERMINATED WHEN TARGET CEASES TO BE */
	 /*        ILLUMINATED BECAUSE FIGHTER IS SUBSEQUENTLY SCORED */
	 /*        DEAD OR CHANGES ILLUMINATION MODE */
	 /*    71  SUFFICIENT TONE PRESENT; BUT NO TARGET AIRCRAFT DETECTED */
	 /*    72  TONE BELOW THRESHOLD WHEN TARGET AIRCRAFT AVAILABLE */

	 /**************************************************************** */
	 /*                                                                */
	 /*     IERROR CODES                                               */
	 /*_______________________________________________________________ */
	 /*                                                                */
	 /*     0  NO ERROR                                                */
	 /*     1  ATTEMPT TO RUN NON-LOADED MISSILE TYPE                  */
	 /*     2  ATTEMPT TO RUN NON-EXISTENT MISSILE TYPE                */
	 /*     3  ATTEMPT TO RUN ILLEGAL SLOT NUMBER                      */
	 /*     4  WARNING : simcon_ptr->nloops<=0. -- RESET TO 1                    */
	 /*     5  EXTERNAL TERMINATION                                    */
	 /*                                                                */
	 /**************************************************************** */

	 /* END OF MODULE PWSMSL      CLASSIFICATION: UNCLASSIFIED */
}


void faacsims::pst_generic()
{

    /*----------------------------------------------------------------*/
    /* 2) VARIABLE DECLARATIONS                                       */
    /*----------------------------------------------------------------*/

    FLOAT_32_T  error, rpk1, pkv, pkd, xv;
    INT_32_T    islot;
    MSLIN_T   * mslin_ptr;
    MSLOUT_T  * mslout_ptr;
    SIMCON_T  * simcon_ptr;

    pkd = 0.0;

    mslin_ptr   = &MSLIN;
    mslout_ptr  = &MSLOUT;
    simcon_ptr  = &SIMCON;

    /* FAAC_GENERIC() allocates space for msldata */
    msldata_ptr = &msldata;

    /* Pwsmsl() allocates space for sv2_equivalence */
    sv2_ptr     = &sv2_equivalence;

    /* Modify islot for 'c' arrays. */

    islot = simcon_ptr->islot - 1;

    /*------------------------------------------------------------ */
    /*                                                             */
    /*             ----------------------------------------        */
    /*              PST_GENERIC 1.0 - PROCESS FAILED MISSILES      */
    /*             ----------------------------------------        */
    /*                                                             */
    /************************************************************* */
    /*                                                             */

    if ( mslout_ptr->ifail[islot] != 0 ) {

        mslout_ptr->posmn[islot] =
            mslin_ptr->posmt[islot][1] - *sv2_ptr->dlrf1;
        mslout_ptr->posme[islot] =
            mslin_ptr->posmt[islot][0] - *sv2_ptr->dlrfr;
        mslout_ptr->posmu[islot] = 
            mslin_ptr->posmt[islot][2] - *sv2_ptr->dlrfi;

        /*                                                               */
        /*          ---------------------------------------------------- */
        /*           PST_GENERIC 2.0 - UPDATE FINAL MISSILE FLIGHT TIME  */
        /*          ---------------------------------------------------- */
        /*                                                               */
        /************************************************************    */
        /*                                                               */

    } else {

        /*                                                */
        /* COMPUTE FINAL TIME OF FLIGHT AND CHECK AGAINST */
        /* MINIMUM VALUE                                  */
        /*                                                */

        *sv2_ptr->ftime = *sv2_ptr->ftime + *sv2_ptr->tmtogo;

        /* SimBuilder Scoring enable */

        if (ptrData->scoring.enabled) {

            if (*sv2_ptr->ftime <= ptrData->scoring.min_arm_time) {
                mslout_ptr->ifail[islot] = 16;
                mslout_ptr->ifail2[islot] = 3;
            }
        }

        /*                                                                 */
        /* --------------------------------------------------------------  */
        /*  PST_GENERIC 3.0 - COMPUTE MISS DISTANCE/CHECK AGAINST MAXIMUM  */
        /*                VALUE COMPUTE PK USING A SIMPLIFIED MODEL.       */
        /* --------------------------------------------------------------- */
        /*                                                                 */

        /*     3.1 COMPUTE MISS DISTANCE                               */
        /*                                                             */
        /************************************************************* */
        /*                                                             */

        *sv2_ptr->dlrf1 = *sv2_ptr->dlrf1 +
            (*sv2_ptr->vtf1-*sv2_ptr->vf1)**sv2_ptr->tmtogo;

        *sv2_ptr->dlrfr = *sv2_ptr->dlrfr +
            (*sv2_ptr->vtfr-*sv2_ptr->vfr)**sv2_ptr->tmtogo;

        *sv2_ptr->dlrfi = *sv2_ptr->dlrfi +
            (*sv2_ptr->vtfi-*sv2_ptr->vfi)**sv2_ptr->tmtogo;

        mslout_ptr->dmiss[islot] =
            (float) sqrt(*sv2_ptr->dlrf1**sv2_ptr->dlrf1 +
                 *sv2_ptr->dlrfr**sv2_ptr->dlrfr +
                 *sv2_ptr->dlrfi**sv2_ptr->dlrfi);

        /*                                                          */
        /* 3.1.1  COMPUTE MISS DISTANCE DEPENDENT PORTION OF PK     */
        /*                                                          */
        /*  rpk1 IS A PORTION OF THE MAX MISS DIST THAT WILL ALWAYS */
        /*  RESULT IN A PK OF 1.O. BEYOND rpk1, THE PK DECAYS USING */
        /*  THE CARLTON DAMAGE FUNCTION.                            */
        /*                                                          */

        /* SimBuilder Scoring enable */

        if (ptrData->scoring.enabled) {

            if (mslout_ptr->dmiss[islot] <= ptrData->scoring.max_miss_dist) {
                rpk1 = 0.1f*ptrData->scoring.max_miss_dist;
                if (mslout_ptr->dmiss[islot] > rpk1) {
                    error = mslout_ptr->dmiss[islot] - rpk1;
                } else {
                    error = 0.0;
                }
                pkd = (float) (exp(- (4.0*error*error)/
                    (ptrData->scoring.max_miss_dist*ptrData->scoring.max_miss_dist)));
            } else {
                mslout_ptr->ifail[islot] = 18;
                mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            }
        }

        /*                                                 */
        /* 3.1.2  UPDATE VELOCITY AND THEN                 */
        /*        COMPUTE VELOCITY DEPENDENT PORTION OF PK */
        /*        USES pkv OF 1 IF VELOCITY > 3*MIN VEL    */
        /*        USES pkv OF 0.5 IF VELOCITY < MIN VEL    */
        /*        OTHERWISE LINEARLY SCALES pkv            */
        /*                                                 */

        *sv2_ptr->v = *sv2_ptr->v + *sv2_ptr->vd**sv2_ptr->tmtogo;
        xv = (*sv2_ptr->v**sv2_ptr->v) /
            (msldata_ptr->velmin*msldata_ptr->velmin);

        if (xv > 9.0) {
            pkv = 1.0;
        } else if (xv < 1.0) {
            pkv = 0.5;
        } else {
            pkv = 0.0625f*xv + 0.4375f;
        }

        /* */
        /*        3.1.3  COMPUTE TOTAL PK */
        /* */

        /* SimBuilder Scoring enable */

        if (ptrData->scoring.enabled) {
            mslout_ptr->pk[islot] = pkd * pkv;
        } else {
            mslout_ptr->pk[islot] = 1.0;
        }
    }

    /*                                                */
    /* -------------------------------------------    */
    /*  PST_GENERIC 4.0 - COMPUTE EXTERNAL VARIABLES  */
    /* -------------------------------------------    */
    /*                                                */
    /*********************************************    */
    /*                                                */

    mslout_ptr->tof[islot] = *sv2_ptr->ftime;
    mslout_ptr->wepspd[islot] = *sv2_ptr->v;
    mslout_ptr->timtgo[islot] = 0.0;
    mslout_ptr->lwdone[islot] = TRUE;

    /* END OF MODULE PST_GENERIC */
}


void faacsims::int_generic()
{
    /*----------------------------------------------------------------*/
    /* I) 1. VARIABLE DECLARATIONS                                    */
    /*----------------------------------------------------------------*/

    FLOAT_32_T  cos15, coslam, dfl, ht, tempa, tempb;
    FLOAT_32_T  tempc, tfli, tflr, vl1, vli, vlr,  workci;
    FLOAT_32_T  workcr, vtlr, vtli;
    FLOAT_32_T  temp_a, cos_horiz_asp;
    FLOAT_32_T  temp_dlrf1, temp_vtf1;
    INT_32_T    islot;
    INT_16_T    i;
    CHAR_T      sim_name[40];
    MSLIN_T   * mslin_ptr;
    MSLOUT_T  * mslout_ptr;
    SIMCON_T  * simcon_ptr;

    /*----------------------------------------------------------------*/
    /* I) 2. POINTER ASSIGNMENTS                                      */
    /*----------------------------------------------------------------*/

    /* 2.1  Assign pointers for data structures visable to user. */

    mslin_ptr  = &MSLIN;
    mslout_ptr = &MSLOUT;
    simcon_ptr = &SIMCON;

    /* 2.2  Assign pointers for other data structures. */

    /* Pwsmsl() allocates space for sv2 */
    sv2_base_ptr = &sv2;

    /* Pwsmsl() allocates space for sv2_equivalence */
    sv2_ptr      = &sv2_equivalence;

    /* FAAC_generic allocates space for msldata. */
    msldata_ptr  = &msldata;

    /*----------------------------------------------------------------*/
    /* I) 3. VARIABLE INITIALIZATIONS                                 */
    /*----------------------------------------------------------------*/

    /* 3.1  Set data parameters for the missile requested. */

    /* Modify islot for 'c' arrays. */
    islot = simcon_ptr->islot - 1;

    /* ASSIGN SimBuilder DATA PARAMETERS                              */

    /* Create a 'C' style string from the FORTRAN based one. */
    for ( i=0 ; i<simcon_ptr->strlength ; i++ ) {
        sim_name[i] = simcon_ptr->wpnname[i];
    }
    sim_name[i] = '\0';

    /* Set data parameters from saved arrays. */
    if (SB_GENERIC_ERROR == set_data_pointers(sim_name, &ptrData)) {

        /* An invalid simulation name was incountered probably encountered, */
        /* stop this flyout before something undesirable happens.           */
        mslout_ptr->ifail[islot] = 47;
        mslout_ptr->ifail2[islot] = 63;
        mslout_ptr->tof[islot] = 0.0;
        mslout_ptr->wepspd[islot] = 0.0;
        mslout_ptr->dmiss[islot] = 0.0;
        return;
    }

    /* 3.2  Assign mslequ pointers */

    /* FAAC_generic allocates space for mslequ. */
    mslequ_ptr  = &mslequ;

    mslequ_ptr->qsgrav = &sv2_base_ptr->rsave[38];
    mslequ_ptr->ca0p = &sv2_base_ptr->rsave[39];
    mslequ_ptr->acvrsv = &sv2_base_ptr->rsave[40];
    mslequ_ptr->acvisv = &sv2_base_ptr->rsave[41];
    mslequ_ptr->blamc = &sv2_base_ptr->rsave[42];

    mslequ_ptr->llimit = &sv2_base_ptr->lsave[7];
    mslequ_ptr->lamcmp = &sv2_base_ptr->lsave[8];
    mslequ_ptr->lendgm = &sv2_base_ptr->lsave[9];
    mslequ_ptr->thrust_stage1_initialized = &sv2_base_ptr->lsave[10];
    mslequ_ptr->thrust_stage2_initialized = &sv2_base_ptr->lsave[11];
    mslequ_ptr->thrust_stage3_initialized = &sv2_base_ptr->lsave[12];
    mslequ_ptr->thrust_stage4_initialized = &sv2_base_ptr->lsave[13];
    mslequ_ptr->thrust_stage5_initialized = &sv2_base_ptr->lsave[14];
    mslequ_ptr->time_motor_burnout = &sv2_base_ptr->rsave[43];
    mslequ_ptr->thrust_slope = &sv2_base_ptr->rsave[44];
    mslequ_ptr->thrust_intercept = &sv2_base_ptr->rsave[45];

    mslequ_ptr->loft_bias_factor = &sv2_base_ptr->rsave[46];

    mslequ_ptr->seeker_phase = &sv2_base_ptr->isave[5];
    mslequ_ptr->guidance_phase = &sv2_base_ptr->isave[6];
    mslequ_ptr->kalt = &sv2_base_ptr->isave[7];

    mslequ_ptr->svrfvr = &sv2_base_ptr->rsave[47];
    mslequ_ptr->svrfvi = &sv2_base_ptr->rsave[48];
    mslequ_ptr->svrfmr = &sv2_base_ptr->rsave[49];
    mslequ_ptr->svrfmi = &sv2_base_ptr->rsave[50];
    mslequ_ptr->svrmsr = &sv2_base_ptr->rsave[51];
    mslequ_ptr->svrmsi = &sv2_base_ptr->rsave[52];

    mslequ_ptr->vc = &sv2_base_ptr->rsave[53];
    mslequ_ptr->atf1 = &sv2_base_ptr->rsave[54];
    mslequ_ptr->atfr = &sv2_base_ptr->rsave[55];
    mslequ_ptr->atfi = &sv2_base_ptr->rsave[56];
    mslequ_ptr->am1 = &sv2_base_ptr->rsave[57];

    mslequ_ptr->af1 = &sv2_base_ptr->rsave[58];
    mslequ_ptr->afr = &sv2_base_ptr->rsave[59];
    mslequ_ptr->afi = &sv2_base_ptr->rsave[60];

    mslequ_ptr->msl_pos_n = &sv2_base_ptr->rsave[61];
    mslequ_ptr->msl_pos_e = &sv2_base_ptr->rsave[62];
    mslequ_ptr->msl_pos_u = &sv2_base_ptr->rsave[63];

    cos15 = 0.9659258f;

    /* 3.3  Initialization variables */

    *sv2_ptr->ftime = 0.0;
    mslout_ptr->dmiss[islot] = 9999.0;
    mslout_ptr->distme[islot] = 9999.0;
    mslout_ptr->distmn[islot] = 9999.0;
    mslout_ptr->distmu[islot] = 9999.0;
    mslout_ptr->pk[islot] = 2.0;
    *sv2_ptr->tmtogo = 9999.0;
    mslout_ptr->tof[islot] = 0.0;
    mslout_ptr->ifail[islot] = 0;
    mslout_ptr->ifail2[islot] = 0;
    mslout_ptr->ifail3[islot] = 0;
    *sv2_ptr->lclose = FALSE;
    *sv2_ptr->lpostf = FALSE;
    *sv2_ptr->linit = FALSE;
    mslout_ptr->lwdone[islot] = FALSE;

    /* 3.4  Geometry initialization */

    mslout_ptr->posmn[islot] = mslin_ptr->posml[islot][1];
    mslout_ptr->posme[islot] = mslin_ptr->posml[islot][0];
    mslout_ptr->posmu[islot] = mslin_ptr->posml[islot][2];

    *mslequ_ptr->msl_pos_n = mslin_ptr->posml[islot][1];
    *mslequ_ptr->msl_pos_e = mslin_ptr->posml[islot][0];
    *mslequ_ptr->msl_pos_u = mslin_ptr->posml[islot][2];
 
    *sv2_ptr->dlrf1 = mslin_ptr->posmt[islot][1] -
                      mslin_ptr->posml[islot][1];
    *sv2_ptr->dlrfr = mslin_ptr->posmt[islot][0] -
                      mslin_ptr->posml[islot][0];

    ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);
    *sv2_ptr->h = alt_calc(mslin_ptr->posml[islot][0], mslin_ptr->posml[islot][1], mslin_ptr->posml[islot][2]);

    *sv2_ptr->dlrfi = ht - *sv2_ptr->h;

    *sv2_ptr->r = (float) sqrt(*sv2_ptr->dlrf1**sv2_ptr->dlrf1 +
                      *sv2_ptr->dlrfr**sv2_ptr->dlrfr +
                      *sv2_ptr->dlrfi**sv2_ptr->dlrfi);

    *sv2_ptr->vf1 = mslin_ptr->velml[islot][1];
    *sv2_ptr->vfr = mslin_ptr->velml[islot][0];
    *sv2_ptr->vfi = mslin_ptr->velml[islot][2];
    *sv2_ptr->v = (float) sqrt(*sv2_ptr->vf1**sv2_ptr->vf1 +
                      *sv2_ptr->vfr**sv2_ptr->vfr +
                      *sv2_ptr->vfi**sv2_ptr->vfi);

    *sv2_ptr->vtf1 = mslin_ptr->velmt[islot][1];
    *sv2_ptr->vtfr = mslin_ptr->velmt[islot][0];
    *sv2_ptr->vtfi = mslin_ptr->velmt[islot][2];
    *sv2_ptr->dlvf1 = *sv2_ptr->vtf1-*sv2_ptr->vf1;
    *sv2_ptr->dlvfr = *sv2_ptr->vtfr-*sv2_ptr->vfr;
    *sv2_ptr->dlvfi = *sv2_ptr->vtfi-*sv2_ptr->vfi;
    *sv2_ptr->rd = (*sv2_ptr->dlvf1**sv2_ptr->dlrf1 +
                    *sv2_ptr->dlvfr**sv2_ptr->dlrfr +
                    *sv2_ptr->dlvfi**sv2_ptr->dlrfi) /
                    (*sv2_ptr->r);

    /* 3.5  Compute tilt from Fixed to Line of Sight */

    tempa = *sv2_ptr->r + *sv2_ptr->dlrf1;

    if (tempa <= (*sv2_ptr->r * SMALL1)) {

        if ( (*sv2_ptr->dlrfr != 0.0) || (*sv2_ptr->dlrfi != 0.0) ) {

            tempa = (float) ((*sv2_ptr->dlrfr**sv2_ptr->dlrfr +
                     *sv2_ptr->dlrfi**sv2_ptr->dlrfi)*0.5 /
                     (*sv2_ptr->r));

        } else {

            tflr = TLT180;
            tfli = TLT180;
            dfl  = DSC180;
            goto CONTINUE_1200;
        }
    }

    tflr = *sv2_ptr->dlrfr/tempa;
    tfli = *sv2_ptr->dlrfi/tempa;
    dfl  = tempa/(*sv2_ptr->r);

CONTINUE_1200:

    /* 3.6  Transform target velocity from Fixed to Line of Sight */

    tempb = dfl*(*sv2_ptr->vtf1 +
                 *sv2_ptr->vtfr*tflr +
                 *sv2_ptr->vtfi*tfli);

    vtlr  = *sv2_ptr->vtfr - tempb*tflr;
    vtli  = *sv2_ptr->vtfi - tempb*tfli;

    /* 3.7  Initialization of missile peculiar parameters */

    /* Compute initial value of altitude interval index. */
    *mslequ_ptr->kalt = msldata_ptr->nmaltbrk - 1;

    while (*sv2_ptr->h < msldata_ptr->brkalt[*mslequ_ptr->kalt]) {

        *mslequ_ptr->kalt = *mslequ_ptr->kalt - 1;

        if (*mslequ_ptr->kalt < 0) {
            *mslequ_ptr->kalt = 0;
            break;
        }
    }

    *mslequ_ptr->acvrsv = 0.0;
    *mslequ_ptr->acvisv = 0.0;
    *mslequ_ptr->blamc  = 0.0;
    *sv2_ptr->gravw  = (float) (G/ptrData->physical.full_weight);
    *mslequ_ptr->lamcmp = TRUE;
    *sv2_ptr->lguide = FALSE;
    *mslequ_ptr->llimit = FALSE;
    *sv2_ptr->lthrst = TRUE;
    *mslequ_ptr->lendgm = FALSE;

    /* These next numbers can be determined from mslequ.h*/
    *sv2_ptr->nisave = 8;
    *sv2_ptr->nrsave = 64;
    *sv2_ptr->nlsave = 15;

    *sv2_ptr->dt     = 0.1f;
    *sv2_ptr->dth    = (float) (*sv2_ptr->dt / 2.0);
    *sv2_ptr->dtfrac = 0.5;
    *sv2_ptr->tout   = 0.2f;
    *sv2_ptr->tout2  = (float) (*sv2_ptr->tout * 2.0);

    /* 3.8  Initialize thrust */

    *mslequ_ptr->thrust_stage1_initialized = FALSE;
    *mslequ_ptr->thrust_stage2_initialized = FALSE;
    *mslequ_ptr->thrust_stage3_initialized = FALSE;
    *mslequ_ptr->thrust_stage4_initialized = FALSE;
    *mslequ_ptr->thrust_stage5_initialized = FALSE;

    /* Initialize seeker variables. */

    *mslequ_ptr->seeker_phase = PHASE_1;

    /* Initialize guidance variables. */

    *mslequ_ptr->guidance_phase = PHASE_1;

    /* Initialize Loft Bias variables. */
    /* Compute factor used in computing elevation bias for AIM120. */

    temp_dlrf1 = *sv2_ptr->dlrf1;
    temp_vtf1  = *sv2_ptr->vtf1;

    if (fabs(temp_dlrf1) < SMALL2) {
        if (temp_dlrf1 < 0) {
            temp_dlrf1 = (float) -SMALL2;
        } else {
            temp_dlrf1 = (float) SMALL2;
        }
    }

    if (fabs(temp_vtf1) < SMALL2) {
        if (temp_vtf1 < 0) {
            temp_vtf1 = -SMALL2;
        } else {
            temp_vtf1 = SMALL2;
        }
    }

    temp_a = (float) sqrt((temp_dlrf1*temp_dlrf1+*sv2_ptr->dlrfr**sv2_ptr->dlrfr)*
                  (temp_vtf1*temp_vtf1+*sv2_ptr->vtfr**sv2_ptr->vtfr));
    cos_horiz_asp = (temp_dlrf1*temp_vtf1 + *sv2_ptr->dlrfr**sv2_ptr->vtfr) / temp_a;
    *mslequ_ptr->loft_bias_factor = 7.5f + 2.5f*cos_horiz_asp;

    /* COMPUTE AVERAGE OF LAUNCHER AND TARGET ALTITIDES AND USE  */
    /* TO DETERMINE THRUST CORRECTION FACTOR VIA FUNCTION PRSRAT */

    /* Calculate time of motor burns out. */
    *mslequ_ptr->time_motor_burnout =
        ptrData->thrust.stage1.start_time + ptrData->thrust.stage1.duration;

    if (ptrData->thrust.stage2.enabled)
        *mslequ_ptr->time_motor_burnout += ptrData->thrust.stage2.duration;

    if (ptrData->thrust.stage3.enabled)
        *mslequ_ptr->time_motor_burnout += ptrData->thrust.stage3.duration;

    if (ptrData->thrust.stage4.enabled)
        *mslequ_ptr->time_motor_burnout += ptrData->thrust.stage4.duration;

    if (ptrData->thrust.stage5.enabled)
        *mslequ_ptr->time_motor_burnout += ptrData->thrust.stage5.duration;

    tempb = ( *sv2_ptr->h + ht ) * 0.5f;

    /* Set initial thrust level based on value of ignition delay. */
    if (ptrData->thrust.stage1.start_time > 0.001) {

        /* Have an ignition delay, initial thrust is 0.0 */
        *sv2_ptr->t = 0.0;

        /* Have an ignition delay, initial weight rate is 0.0 */
        *sv2_ptr->wd = 0.0;

        *mslequ_ptr->thrust_slope = 0.0;
        *mslequ_ptr->thrust_intercept = 0.0;

    } else {

        FLOAT_32_T thrust_start, thrust_end;

        /* No ignition delay. */
        *mslequ_ptr->thrust_stage1_initialized = TRUE;

        if (ptrData->thrust.stage1.duration > 0.0) {

            /* Calculate thrust correction for first thrust level. */
            thrust_start = ptrData->thrust.stage1.beg_thrust +
                ( msldata_ptr->aexit * PSL *
                ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

            thrust_end = ptrData->thrust.stage1.end_thrust +
                ( msldata_ptr->aexit * PSL *
                ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

            *mslequ_ptr->thrust_slope =
                (thrust_end - thrust_start) /
                ptrData->thrust.stage1.duration;

            *mslequ_ptr->thrust_intercept = thrust_start
                - *mslequ_ptr->thrust_slope*ptrData->thrust.stage1.start_time;
        } else {
            *mslequ_ptr->thrust_slope = 0.0;
            *mslequ_ptr->thrust_intercept = 0.0;
        }

        *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
            + *mslequ_ptr->thrust_intercept;

        /* Weight rate is negative of fuel rate. */
        *sv2_ptr->wd = - ptrData->thrust.stage1.fuel_rate;
    }

    /* ESTIMATE AXIAL ACCELERATION */
    *sv2_ptr->w = ptrData->physical.full_weight;

    msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G
                            / (*sv2_ptr->w);

    *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw
                    - msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v)
                    / (1.0f+*sv2_ptr->h*1.0E-4f);

    /* 3.0   INITIALIZE LEAD-LAG error FLAG: *sv2_ptr->ildlg     */
    /*            *sv2_ptr->ildlg = 1     EXCESSIVE LAG HDG      */
    /*                    2     EXCESSIVE LEAD HDG               */
    /*                    3     INSIDE MIN RANGE                 */
    /*                    4     OUTSIDE MAX RANGE                */
    /*                   37     INSUFFICIENT LEAD HDG            */
    /*                                                           */
    /* 3.1   TRANSFORM MISSILE VELOCITY FROM F TO L COORDINATES. */
    /*                                                           */

    tempb = dfl*(*sv2_ptr->vf1 + *sv2_ptr->vfr*tflr +
                 *sv2_ptr->vfi*tfli);

    vl1 = tempb - *sv2_ptr->vf1;
    vlr = *sv2_ptr->vfr - tempb*tflr;
    vli = *sv2_ptr->vfi - tempb*tfli;

    /* 3.2   CHECK FOR HEADING ERROR.                               */
    /*                                                              */
    /*  USE DOT PRODUCT OF MISSILE VELOCITY VECTOR AND OPTIMUM      */
    /*  VELOCITY VECTOR TO CHECK IF ANGLE BETWEEN THEM IS MORE THAN */
    /*  15 DEG.  IF SO, HEADING error EXISTS.  IF NOT, SET          */
    /*  *sv2_ptr->ildlg TO 3.                                       */

    tempa = vtlr*vtlr + vtli*vtli;
    tempb = *sv2_ptr->v + msldata_ptr->avgspdup;
    tempc = tempb*tempb;
    if (tempc >= tempa) {
        tempc = (float) sqrt(tempc-tempa);
        tempc = tempc*vl1 + vtlr*vlr + vtli*vli;
        if (tempc >= cos15*(*sv2_ptr->v)*tempb) {
            *sv2_ptr->ildlg = 3;
            goto CONTINUE_4000;
        }
    }

    /* 3.3 HEADING error EXISTS -- DETERMINE WHETHER THE ERROR       */
    /*     IS LEAD OR LAG.                                           */
    /*                                                               */
    /*     workcr = DOT PRODUCT OF ZVL AND ZVTL                      */
    /*     workci = CROSS PRODUCT OF ZVTL AND ZVL                    */
    /*                                                               */
    /* THUS, workcr IS THE PIECE OF ZVL ALONG ZVTL * ZVTL MAGNITUDE  */
    /* AND workci IS THE PIECE OF ZVL NORMAL TO ZVTL * ZVTL MAG.     */
    /* IF THE SIGN OF workcr IS NEGATIVE, ZVL IS ON LAG SIDE OF LOS. */

    *sv2_ptr->ildlg = 1;
    workcr = vlr*vtlr + vli*vtli;
    workci = vli*vtlr - vlr*vtli;

    if (workcr >= 0.0) {

        /* CHECK IF LAUNCH A/C IS MORE THAN 45 DEGREES OUT OF PLANE.  */
        /* workci/workcr IS THE TANGENT OF ANGLE BETWEEN ZVL AND ZVTL.*/
        /* IF IT IS GREATER THAN ONE, LAG HEADING EXISTS.             */

        if (fabs(workci) <= workcr) {

            /* EXCESSIVE LEAD HEADING EXISTS UNLESS PIECE OF ZVL    */
            /* ALONG ZVTL IS LESS THAN THE MAGNITUDE OF ZVTL, THEN  */
            /* ZVL IS ON LAG SIDE OF OPTIMUM HEADING;               */
            /* I.E. INSUFFICIENT LEAD HEADING.                      */

            *sv2_ptr->ildlg = 2;
            if (workcr < tempa)
                *sv2_ptr->ildlg = 37;
        }

    }

    /* 4.0   PERFORM LAUNCH GIMBAL ANGLE CHECK */

CONTINUE_4000:

    if (ptrData->seeker.launch_gimbal_type == 1) {

        coslam = vl1 / (*sv2_ptr->v);

        if (coslam < ptrData->seeker.cos_launch_gimbal_solid_angle) {

            mslout_ptr->ifail[islot] = 6;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            mslout_ptr->tof[islot] = *sv2_ptr->ftime;
            mslout_ptr->wepspd[islot] = *sv2_ptr->v;
            mslout_ptr->dmiss[islot] = *sv2_ptr->r;


        } else {

            /* 5.0 INITIALIZE MISSILE RANGE TO TARGET, MISSILE SPEED, */
            /* MISSILE FLIGHT TIME, AND MISSILE ACCELERATION.         */

            mslout_ptr->dmiss[islot] = *sv2_ptr->r;
            mslout_ptr->wepspd[islot] = *sv2_ptr->v;
            mslout_ptr->tof[islot] = *sv2_ptr->ftime;
            mslout_ptr->timtgo[islot] = *sv2_ptr->tmtogo;
        }

    } else {

        /* Rectangular launch gimbal angle limit selected. */
        FLOAT_32_T az_gimbal, el_gimbal;

        /* Calculate launch azimuth and elevation gimbal angles. */
        /* az el gimbal order assumed.                           */
        az_gimbal = (float) atan2(vlr,vl1);
        el_gimbal = (float) asin(vli/vl1);

        if ((fabs(az_gimbal) > ptrData->seeker.launch_gimbal_az_angle) ||
            (fabs(el_gimbal) > ptrData->seeker.launch_gimbal_el_angle) ) {

            mslout_ptr->ifail[islot] = 6;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            mslout_ptr->tof[islot] = *sv2_ptr->ftime;
            mslout_ptr->wepspd[islot] = *sv2_ptr->v;
            mslout_ptr->dmiss[islot] = *sv2_ptr->r;

        } else {

            /* 5.0 INITIALIZE MISSILE RANGE TO TARGET, MISSILE SPEED, */
            /* MISSILE FLIGHT TIME, AND MISSILE ACCELERATION.         */

            mslout_ptr->dmiss[islot] = *sv2_ptr->r;
            mslout_ptr->wepspd[islot] = *sv2_ptr->v;
            mslout_ptr->tof[islot] = *sv2_ptr->ftime;
            mslout_ptr->timtgo[islot] = *sv2_ptr->tmtogo;
        }
    }

    /* 7.0  INITIALIZE TILT FROM V TO M */

    *sv2_ptr->tvmr = 0.0;
    *sv2_ptr->tvmi = 0.0;
    *sv2_ptr->dvm = 2.0;

    *mslequ_ptr->svrfvr = 0.0;
    *mslequ_ptr->svrfvi = 0.0;
    *mslequ_ptr->svrfmr = 0.0;
    *mslequ_ptr->svrfmi = 0.0;
    *mslequ_ptr->svrmsr = 0.0;
    *mslequ_ptr->svrmsi = 0.0;

    *mslequ_ptr->vc = 0.0;
    *mslequ_ptr->atf1 = 0.0;
    *mslequ_ptr->atfr = 0.0;
    *mslequ_ptr->atfi = 0.0;
    *mslequ_ptr->am1 = 0.0;

    *mslequ_ptr->af1 = 0.0;
    *mslequ_ptr->afr = 0.0;
    *mslequ_ptr->afi = 0.0;

} /* END OF MODULE INT_GENERIC */

void faacsims::dyn_generic()
{
    /*----------------------------------------------------------------*/
    /* D) 1. VARIABLE DECLARATIONS                                    */
    /*----------------------------------------------------------------*/

    /*FLOAT_32_T acf1, acfi, acfr, acl1, acli, aclr, acsq, biasli, biaslr;*/
    FLOAT_32_T ca0, cnmax, coslam, dfl; /*, cdcn2, cosa*/
    FLOAT_32_T dlvlsq, dmach, qs, rrd; /*dlvfsq, */

    FLOAT_32_T tempa; /*rzero, */
    /*FLOAT_32_T vbias;*/
    FLOAT_32_T tempb, tfli, tflr, tgtspd, vl1; /*, tempc, vbase*/
    FLOAT_32_T vli, vlr, vs;
    FLOAT_32_T wmach, workai, workar, vtlr, vtli;

    FLOAT_32_T tfvr, tfvi, dfv;
    FLOAT_32_T unv1, unvi, unvr;
    FLOAT_32_T rfvi, rfvr;
    FLOAT_32_T unf1, unfi, unfr;
    FLOAT_32_T dalt;
    FLOAT_32_T cdh, caa2, cnalpr;
    FLOAT_32_T ami, amr, alpp, alpsq, alpy;
    FLOAT_32_T gm1, gmi, gmr;
    FLOAT_32_T ptf1, ptfi, ptfr;

    INT_16_T    km;
    INT_16_T    i;

    CHAR_T      sim_name[40];
    INT_32_T    islot;
    MSLIN_T   * mslin_ptr;
    MSLOUT_T  * mslout_ptr;
    SIMCON_T  * simcon_ptr;


    mslin_ptr   = &MSLIN;
    mslout_ptr  = &MSLOUT;
    simcon_ptr  = &SIMCON;

    /* FAAC_GENERIC() allocates space for msldata */
    msldata_ptr = &msldata;

    /* Pwsmsl() allocates space for sv2_equivalence */
    sv2_ptr      = &sv2_equivalence;

    /*----------------------------------------------------------------*/
    /* D) 2. ASSIGN SimBuilder DATA PARAMETERS                        */
    /*----------------------------------------------------------------*/

    /* Create a 'C' style string from the FORTRAN based one. */
    for ( i = 0 ; i < simcon_ptr->strlength ; i++ ) {
        sim_name[i] = simcon_ptr->wpnname[i];
    }
    sim_name[i] = '\0';

    /* Modify islot for 'c' arrays. */
    islot = simcon_ptr->islot - 1;

    /* Set data parameters from saved arrays. */
    if (SB_GENERIC_ERROR == set_data_pointers(sim_name, &ptrData)) {

        /* An invalid simulation name was probably encountered, */
        /* stop this flyout before something undesirable happens.           */
        mslout_ptr->ifail[islot] = 47;
        mslout_ptr->ifail2[islot] = 63;
        mslout_ptr->tof[islot] = *sv2_ptr->ftime;
        mslout_ptr->wepspd[islot] = *sv2_ptr->v;
        mslout_ptr->dmiss[islot] = *sv2_ptr->r;

        return;
    }
    *sv2_ptr->vtf1 = mslin_ptr->velmt[islot][1];
    *sv2_ptr->vtfr = mslin_ptr->velmt[islot][0];
    *sv2_ptr->vtfi = mslin_ptr->velmt[islot][2];

    tgtspd = (float) sqrt(*sv2_ptr->vtf1**sv2_ptr->vtf1 +
                  *sv2_ptr->vtfr**sv2_ptr->vtfr +
                  *sv2_ptr->vtfi**sv2_ptr->vtfi);

    /* BRANCH IF NO EXTERNAL TERMINATION HAS BEEN REQUESTED. */

    if (simcon_ptr->lxterm) {

        /* IF A FAILURE HAS ALREADY BEEN DETECTED BRANCH SO THE TYPE */
        /* OF FAILURE IS NOT CHANGED.                                */

        if (mslout_ptr->ifail[islot] == 0) {
            mslout_ptr->ifail[islot] = 45;
        }

        mslout_ptr->dmiss[islot] = *sv2_ptr->r;
        *sv2_ptr->lpostf = TRUE;
        goto CONTINUE_9999;
    }

    /* 2.0 COMPUTE TILT AND ROLL FROM F (FIXED) TO M (MISSILE) COORDINATES */
    /*                                                                     */
    /* 2.1  COMPUTE TILT AND ROLL FROM FIXED TO VELOCITY COORDINATES       */

    tempb  = *sv2_ptr->v + *sv2_ptr->vf1;
    workar = *sv2_ptr->vfr;
    workai = *sv2_ptr->vfi;

    if (tempb <= *sv2_ptr->v*SMALL1) {
        tempa = *sv2_ptr->v * SMALL2;
        if (fabs(*sv2_ptr->vfr) < tempa) {
            if (*sv2_ptr->vfr < 0.0) {
                workar = -tempa;
            } else {
                workar = tempa;
            }
        }
        if (fabs(*sv2_ptr->vfi) < tempa) {
            if (*sv2_ptr->vfi < 0.0) {
                workai = -tempa;
            } else {
                workai = tempa;
            }
        }
        tempb = 0.5f*(workar*workar + workai*workai)/(*sv2_ptr->v);
    }

    tfvr = workar/tempb;
    tfvi = workai/tempb;
    dfv  = tempb/(*sv2_ptr->v);

    tempa = -dfv*tfvi;

    if (tempa <= UNITYM) {
        tempb = (float) sqrt(1.0 - tempa*tempa);
        rfvr = (1.0f + tempa*tfvi)/tempb;
        rfvi = tempa*tfvr/tempb;
        *mslequ_ptr->svrfvr = rfvr;
        *mslequ_ptr->svrfvi = rfvi;
    } else {
        rfvr = *mslequ_ptr->svrfvr;
        rfvi = *mslequ_ptr->svrfvi;
    }

    /* 2.2 TRANSFORM UNIT VECTOR IN MISSILE COORDINATES TO VELOCITY COORDINATES */

    unvr = *sv2_ptr->dvm**sv2_ptr->tvmr;
    unvi = *sv2_ptr->dvm**sv2_ptr->tvmi;
    unv1 = *sv2_ptr->dvm - 1.0f;

    /* 2.3 TRANSFORM THIS UNIT VECTOR FROM VELOCITY TO FIXED COORDS */
    /*     THROUGH ROLL AND TILT QUATERNIONS                        */

    workar = rfvr*unvr + rfvi*unvi;
    workai = -rfvi*unvr + rfvr*unvi;

    tempb = dfv*(unv1-workar*tfvr-workai*tfvi);
    unf1  = tempb-unv1;
    unfr  = workar+tempb*tfvr;
    unfi  = workai+tempb*tfvi;

    /* COMPUTE COSINE OF MISSILE BODY THETA ANGLE.   */
    /* THIS WILL BE USED BY GUIDANCE LOGIC AND FOR   */
    /* UPDATE OF DIRECTION COSINE MATRIX.            */

    fg_exp.cos_theta = (float) sqrt(unf1*unf1+unfr*unfr);

    /* 2.4 COMPUTE TILT AND ROLL FROM F TO M FROM UNIT */
    /*         VECTOR                                  */

    tempb  = 1.0f + unf1;
    workar = unfr;
    workai = unfi;

    if(tempb <= SMALL1) {

        if(fabs(unfr) < SMALL2) {
            if (unfr < 0.0) {
                workar = -SMALL2;
            } else {
                workar = SMALL2;
            }
        } else {
            if (unfi < 0.0) {
                workai = -SMALL2;
            } else {
                workai = SMALL2;
            }
        }

        tempb = 0.5f*(workar*workar + workai*workai);
    }

    fg_exp.tfmr = workar/tempb;
    fg_exp.tfmi = workai/tempb;
    fg_exp.dfm  = tempb;

    tempa = -fg_exp.dfm*fg_exp.tfmi;

    if (tempa <= UNITYM) {

        tempb  = (float) sqrt(1.0 - tempa*tempa);
        fg_exp.rfmr   = (1.0f+tempa*fg_exp.tfmi)/tempb;
        fg_exp.rfmi   = tempa*fg_exp.tfmr/tempb;
        *mslequ_ptr->svrfmr = fg_exp.rfmr;
        *mslequ_ptr->svrfmi = fg_exp.rfmi;
    } else {

        fg_exp.rfmr = *mslequ_ptr->svrfmr;
        fg_exp.rfmi = *mslequ_ptr->svrfmi;
    }

    /* ------------------------------------ */
    /*  DYN_GENERIC 1.0 - PHASES OF FLIGHT  */
    /* ------------------------------------ */
    /*                                      */
    /*  1.1   COMPUTE PHASES OF FLIGHT      */

    if (!*sv2_ptr->lguide) {

        /* IF A FAILURE CONDITION HAS BEEN DETECTED,      */
        /* DO NOT SET *sv2_ptr->lguide TO TRUE, AS        */
        /* FAILURE CONDITION PREVENTS SUCESSFUL GUIDANCE. */
        /* SKIP VELOCITY AND LOS RATE COMPUTATIONS.       */

        if (mslout_ptr->ifail[islot]!=0) {

            goto CONTINUE_3100;

            /* CHECK IF TIME TO BEGIN GUIDANCE HAS BEEN REACHED */

        } else if (*sv2_ptr->ftime >= msldata_ptr->tguidein) {
            *sv2_ptr->lguide = TRUE;
            *mslequ_ptr->llimit = TRUE;
        }

    /* CHECK IF IN LAMBDA COMPENSATION PHASE */
    } else if (*mslequ_ptr->lamcmp) {

        /* CHECK IF LAMBDA COMPENSATION NO LONGER APPLIES */

        if (*sv2_ptr->ftime >= msldata_ptr->tlcmpend) {
            *mslequ_ptr->lamcmp = FALSE;
        }
    }

    if (*sv2_ptr->lthrst) {

        /* SimBuilder Changes */

        /* Thrust Stage 1 */
        if ((!*mslequ_ptr->thrust_stage1_initialized) &&
            (ptrData->thrust.stage1.enabled)) {

            if (*sv2_ptr->ftime > (ptrData->thrust.stage1.start_time - 0.001)) {

                FLOAT_32_T thrust_start, thrust_end;
                FLOAT_32_T ht, tempb;

                /* Only run this code once. */
                *mslequ_ptr->thrust_stage1_initialized = TRUE;

                ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);
                tempb = ( *sv2_ptr->h + ht ) * 0.5f;

                if (ptrData->thrust.stage1.duration > 0.0) {

                    /* Calculate thrust correction for first thrust level. */
                    thrust_start = ptrData->thrust.stage1.beg_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    thrust_end = ptrData->thrust.stage1.end_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    *mslequ_ptr->thrust_slope =
                        (thrust_end - thrust_start) /
                        ptrData->thrust.stage1.duration;

                    *mslequ_ptr->thrust_intercept = thrust_start
                        - *mslequ_ptr->thrust_slope*ptrData->thrust.stage1.start_time;
                } else {
                    *mslequ_ptr->thrust_slope = 0.0;
                    *mslequ_ptr->thrust_intercept = 0.0;
                }

                /* Calculate thrust correction for first thrust level. */
                *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
                    + *mslequ_ptr->thrust_intercept;

                /* Estimate axial acceleration */

                msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G / (*sv2_ptr->w);

                /* DSM: May need better calculation of vd here. */
                *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw -
                    msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v) /
                    (1.0f+*sv2_ptr->h*1.0E-4f);

                /* Set weight rate now that motor is burning. */
                *sv2_ptr->wd = - ptrData->thrust.stage1.fuel_rate;
            }

        /* Thrust Stage 2 */
        } else if ((!*mslequ_ptr->thrust_stage2_initialized) &&
            (ptrData->thrust.stage2.enabled)) {

            if (*sv2_ptr->ftime > (ptrData->thrust.stage2.start_time - 0.001)) {

                FLOAT_32_T thrust_start, thrust_end;
                FLOAT_32_T ht, tempb;

                /* Only run this code once. */
                *mslequ_ptr->thrust_stage2_initialized = TRUE;

                ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);

                tempb = ( *sv2_ptr->h + ht ) * 0.5f;

                if (ptrData->thrust.stage2.duration > 0.0) {

                    /* Calculate thrust correction for first thrust level. */
                    thrust_start = ptrData->thrust.stage2.beg_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    thrust_end = ptrData->thrust.stage2.end_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    *mslequ_ptr->thrust_slope =
                        (thrust_end - thrust_start) /
                        ptrData->thrust.stage2.duration;

                    *mslequ_ptr->thrust_intercept = thrust_start
                        - *mslequ_ptr->thrust_slope*ptrData->thrust.stage2.start_time;
                } else {
                    *mslequ_ptr->thrust_slope = 0.0;
                    *mslequ_ptr->thrust_intercept = 0.0;
                }

                /* Calculate thrust correction for second thrust level. */
                *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
                    + *mslequ_ptr->thrust_intercept;

                /* Estimate axial acceleration */

                msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G / (*sv2_ptr->w);

                /* DSM: May need better calculation of vd here. */
                *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw -
                    msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v) /
                    (1.0f+*sv2_ptr->h*1.0E-4f);

                /* Set weight rate now that motor is burning. */
                *sv2_ptr->wd = - ptrData->thrust.stage2.fuel_rate;
            }

        /* Thrust Stage 3 */
        } else if ((!*mslequ_ptr->thrust_stage3_initialized) &&
            (ptrData->thrust.stage3.enabled)) {

            if (*sv2_ptr->ftime > (ptrData->thrust.stage3.start_time - 0.001)) {

                FLOAT_32_T thrust_start, thrust_end;
                FLOAT_32_T ht, tempb;

                /* Only run this code once. */
                *mslequ_ptr->thrust_stage3_initialized = TRUE;

                ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);
                tempb = ( *sv2_ptr->h + ht ) * 0.5f;

                if (ptrData->thrust.stage3.duration > 0.0) {

                    /* Calculate thrust correction for first thrust level. */
                    thrust_start = ptrData->thrust.stage3.beg_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    thrust_end = ptrData->thrust.stage3.end_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    *mslequ_ptr->thrust_slope =
                        (thrust_end - thrust_start) /
                        ptrData->thrust.stage3.duration;

                    *mslequ_ptr->thrust_intercept = thrust_start
                        - *mslequ_ptr->thrust_slope*ptrData->thrust.stage3.start_time;
                } else {
                    *mslequ_ptr->thrust_slope = 0.0;
                    *mslequ_ptr->thrust_intercept = 0.0;
                }

                /* Calculate thrust correction for third thrust level. */
                *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
                    + *mslequ_ptr->thrust_intercept;

                /* Estimate axial acceleration */

                msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G / (*sv2_ptr->w);

                /* DSM: May need better calculation of vd here. */
                *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw -
                    msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v) /
                    (1.0f+*sv2_ptr->h*1.0E-4f);

                /* Set weight rate now that motor is burning. */
                *sv2_ptr->wd = - ptrData->thrust.stage3.fuel_rate;
            }

        /* Thrust Stage 4 */
        } else if ((!*mslequ_ptr->thrust_stage4_initialized) &&
            (ptrData->thrust.stage4.enabled)) {

            if (*sv2_ptr->ftime > (ptrData->thrust.stage4.start_time - 0.001)) {

                FLOAT_32_T thrust_start, thrust_end;
                FLOAT_32_T ht, tempb;

                /* Only run this code once. */
                *mslequ_ptr->thrust_stage4_initialized = TRUE;

                ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);
                tempb = ( *sv2_ptr->h + ht ) * 0.5f;

                if (ptrData->thrust.stage4.duration > 0.0) {

                    /* Calculate thrust correction for first thrust level. */
                    thrust_start = ptrData->thrust.stage4.beg_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    thrust_end = ptrData->thrust.stage4.end_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    *mslequ_ptr->thrust_slope =
                        (thrust_end - thrust_start) /
                        ptrData->thrust.stage4.duration;

                    *mslequ_ptr->thrust_intercept = thrust_start
                        - *mslequ_ptr->thrust_slope*ptrData->thrust.stage4.start_time;
                } else {
                    *mslequ_ptr->thrust_slope = 0.0;
                    *mslequ_ptr->thrust_intercept = 0.0;
                }

                /* Calculate thrust correction for forth thrust level. */
                *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
                    + *mslequ_ptr->thrust_intercept;

                /* Estimate axial acceleration */

                msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G / (*sv2_ptr->w);

                /* DSM: May need better calculation of vd here. */
                *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw -
                    msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v) /
                    (1.0f+*sv2_ptr->h*1.0E-4f);

                /* Set weight rate now that motor is burning. */
                *sv2_ptr->wd = - ptrData->thrust.stage4.fuel_rate;
            }

        /* Thrust Stage 5 */
        } else if ((!*mslequ_ptr->thrust_stage5_initialized) &&
            (ptrData->thrust.stage5.enabled)) {

            if (*sv2_ptr->ftime > (ptrData->thrust.stage5.start_time - 0.001)) {

                FLOAT_32_T thrust_start, thrust_end;
                FLOAT_32_T ht, tempb;

                /* Only run this code once. */
                *mslequ_ptr->thrust_stage5_initialized = TRUE;

                ht = alt_calc(mslin_ptr->posmt[islot][0], mslin_ptr->posmt[islot][1], mslin_ptr->posmt[islot][2]);

                tempb = ( *sv2_ptr->h + ht ) * 0.5f;

                if (ptrData->thrust.stage5.duration > 0.0) {

                    /* Calculate thrust correction for first thrust level. */
                    thrust_start = ptrData->thrust.stage5.beg_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    thrust_end = ptrData->thrust.stage5.end_thrust +
                        ( msldata_ptr->aexit * PSL *
                        ( 1.0f - prsrat(tempb, 0.0, 0.0) ) );

                    *mslequ_ptr->thrust_slope =
                        (thrust_end - thrust_start) /
                        ptrData->thrust.stage5.duration;

                    *mslequ_ptr->thrust_intercept = thrust_start
                        - *mslequ_ptr->thrust_slope*ptrData->thrust.stage5.start_time;
                } else {
                    *mslequ_ptr->thrust_slope = 0.0;
                    *mslequ_ptr->thrust_intercept = 0.0;
                }

                /* Calculate thrust correction for fifth thrust level. */
                *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
                    + *mslequ_ptr->thrust_intercept;

                /* Estimate axial acceleration */

                msldata_ptr->vdcoeff = msldata_ptr->fca0[0] * RHOSLH * msldata_ptr->refarea * G / (*sv2_ptr->w);

                /* DSM: May need better calculation of vd here. */
                *sv2_ptr->vd = *sv2_ptr->t**sv2_ptr->gravw -
                    msldata_ptr->vdcoeff*(*sv2_ptr->v**sv2_ptr->v) /
                    (1.0f+*sv2_ptr->h*1.0E-4f);

                /* Set weight rate now that motor is burning. */
                *sv2_ptr->wd = - ptrData->thrust.stage5.fuel_rate;
            }

        } else if (*sv2_ptr->ftime >= (*mslequ_ptr->time_motor_burnout - 0.001)) {

            *mslequ_ptr->thrust_slope = 0.0;
            *mslequ_ptr->thrust_intercept = 0.0;
            *sv2_ptr->w = ptrData->physical.burnout_weight;
            *sv2_ptr->gravw = G/ptrData->physical.burnout_weight;
            *sv2_ptr->lthrst = FALSE;
            *sv2_ptr->vd = -*mslequ_ptr->ca0p**mslequ_ptr->qsgrav;
        }

        /* Calculate thrust level for this time step. */
        *sv2_ptr->t = *mslequ_ptr->thrust_slope**sv2_ptr->ftime
            + *mslequ_ptr->thrust_intercept;
    }

    /* ------------------------------ */
    /*  DYN_GENERIC 2.0 - VELOCITIES  */
    /* ------------------------------ */
    /*                                */

    /*  THIS SECTION COMPUTES NEW MISSILE VELOCITY COMPONENTS FROM    */
    /*  DESIRED NORMAL ACCELERATION.  TURNING RATE MAY BE LIMITED BY  */
    /*  AERODYNAMIC CAPABILITY OR COMMAND LIMIT.  GRAVITY IS INCLUDED */
    /*  INDEPENDENTLY.                                                */
    /*                                                                */
    /*  2.1   COMPUTE TILT FROM F TO L.                               */
    /*                                                                */
    /**************************************************************** */

    tempa = *sv2_ptr->r + *sv2_ptr->dlrf1;

    if (tempa<=(*sv2_ptr->r * SMALL1)) {

        if ( (*sv2_ptr->dlrfr!=0.0) || (*sv2_ptr->dlrfi!=0.0) ) {

            tempa = (*sv2_ptr->dlrfr**sv2_ptr->dlrfr +
                     *sv2_ptr->dlrfi**sv2_ptr->dlrfi)*0.5f /
                     (*sv2_ptr->r);
        } else {

            tflr = TLT180;
            tfli = TLT180;
            dfl  = DSC180;
            goto CONTINUE_2100;
        }
    }
    tflr = *sv2_ptr->dlrfr/tempa;
    tfli = *sv2_ptr->dlrfi/tempa;
    dfl  = tempa/(*sv2_ptr->r);

CONTINUE_2100:

    /*  2.2   TRANSFORM VTGT AND VMSL FROM F TO L AND FORM DLVL. */
    /*                                                           */
    /*********************************************************** */

    tempb = dfl*(*sv2_ptr->vtf1 +
                 tflr**sv2_ptr->vtfr +
                 tfli**sv2_ptr->vtfi);

    vtlr = *sv2_ptr->vtfr - tempb*tflr;
    vtli = *sv2_ptr->vtfi - tempb*tfli;

    tempb = dfl*(*sv2_ptr->vf1 + 
                 tflr**sv2_ptr->vfr +
                 tfli**sv2_ptr->vfi);

    vl1 = tempb-*sv2_ptr->vf1;
    vlr = *sv2_ptr->vfr - tempb*tflr;
    vli = *sv2_ptr->vfi - tempb*tfli;

    fg_exp.delta_vel_seeker.r = vtlr - vlr;
    fg_exp.delta_vel_seeker.i = vtli - vli;
    dlvlsq = fg_exp.delta_vel_seeker.r*fg_exp.delta_vel_seeker.r
        + fg_exp.delta_vel_seeker.i*fg_exp.delta_vel_seeker.i;

    /*  2.3   SEEKER SECTION */

    /*                                                         */
    /*  2.3.1 COMPUTE COSINE OF GIMBAL ANGLE LAMBDA            */
    /*                                                         */
    /********************************************************* */

    coslam = vl1/(*sv2_ptr->v);

    /*                                                         */
    /*  2.3.2 CALL GENERIC SEEKER MODULE AND BRANCH ON RETURN  */
    /*        CODE.                                            */
    /*                                                         */
    /********************************************************* */

    switch (generic_seeker(islot, tgtspd, coslam, dlvlsq))
    {
    case CONTINUE_AT_3100:
        {
            goto CONTINUE_3100;

        }
    case CONTINUE_AT_7100:
        {
            goto CONTINUE_7100;

        }
    default:
        {
            break;
        }
    }

CONTINUE_3100:

    /*                                    */
    /* ---------------------------------- */
    /*  DYN_GENERIC 3.0 - GUIDANCE MODEL  */
    /* ---------------------------------- */
    /*                                    */

    generic_guidance(islot);

    /* ------------------------------------- */
    /*  DYN_GENERIC 4.0 - AERODYNAMIC MODEL  */
    /* ------------------------------------- */
    /*                                       */

    /*  4.1.1 COMPUTE SPEED OF SOUND(VS), MISSILE MACH NUMBER(wmach) */
    /*                                                               */
    /*************************************************************** */
    /*                                                               */

    if ( *sv2_ptr->h < HBREAK) {
         vs = ( VSGRAD * *sv2_ptr->h ) + VSSLVL;
    } else {
         vs = VSBRK;
    }

    wmach = (*sv2_ptr->v + (*sv2_ptr->vd**sv2_ptr->dth)) / vs;

    /*                                          */
    /*  4.2   COMPUTE qs AND mslequ_ptr->qsgrav */
    /*                                          */
    /****************************************** */
    /*                                          */

    if (*sv2_ptr->lthrst)
        *sv2_ptr->gravw = G/(*sv2_ptr->w+*sv2_ptr->wd**sv2_ptr->dth);

    tempa = *sv2_ptr->h + *sv2_ptr->vfi**sv2_ptr->dth;

    if (tempa < HBREAK) {
        tempb = 1.0f + tempa*(RHO1 + (RHO2*tempa));
    } else {
        tempb = RHO3 + tempa*(RHO4 + (RHO5*tempa));
    }

    fg_exp.vmid = *sv2_ptr->v + *sv2_ptr->vd**sv2_ptr->dth;
    qs = RHOSLH*(tempb*fg_exp.vmid)*(tempb*fg_exp.vmid)*msldata_ptr->refarea;

    /* SimBuilder failure enable */

    if (ptrData->gen_sim.min_q_enabled) {
        if (!*sv2_ptr->lthrst && qs<msldata_ptr->qsminn) {
            mslout_ptr->ifail[islot] = 8;
            mslout_ptr->ifail2[islot] = 4;
            goto CONTINUE_7100;
        }
    }

    *mslequ_ptr->qsgrav = qs**sv2_ptr->gravw;

    /*                                    */
    /*  4.1.2 FIND MACH INTERVAL INDEX KM */
    /*                                    */
    /************************************ */

    /* SimBuilder failure enable */
    if (ptrData->gen_sim.min_Mach_enabled) {
        if (!*sv2_ptr->lthrst && wmach<=ptrData->gen_sim.min_Mach) {

            /* I DON"T SEE A MIN MACH FAILURE NUMBER, */
            /* USING MIN VELOCITY                     */

            mslout_ptr->ifail[islot] = 5;
            mslout_ptr->ifail2[islot] = 4;
            goto CONTINUE_7100;
        }
    }

    if (wmach > msldata_ptr->brkmach[msldata_ptr->nmachbrk-1] ) {
        km = (INT_16_T) (msldata_ptr->nmachbrk-2);
        dmach = 1.5;
    } else if (wmach < msldata_ptr->brkmach[0]) {
        km = 0;
        dmach = 0.0;
    } else {
        for ( km=1 ; km<msldata_ptr->nmachbrk ; km++ ) {
            if ( wmach < msldata_ptr->brkmach[km]) break;
        }

        km=km-1;
        dmach = wmach + (-msldata_ptr->brkmach[km]);
    }

    /* 2.2.4 COMPUTE ALTITUDE INDEX KALT. */

    if ( *sv2_ptr->h <= msldata_ptr->brkalt[*mslequ_ptr->kalt] ) {

        dalt = 0.0;

        if (*mslequ_ptr->kalt > 0) {
            *mslequ_ptr->kalt = *mslequ_ptr->kalt - 1;
        }
    } else {
        if (*mslequ_ptr->kalt < msldata_ptr->nmaltbrk-1) {
            if (*sv2_ptr->h > msldata_ptr->brkalt[*mslequ_ptr->kalt+1]) {
                *mslequ_ptr->kalt = *mslequ_ptr->kalt + 1;
            }
        }
    }

    dalt = *sv2_ptr->h - msldata_ptr->brkalt[*mslequ_ptr->kalt];


    /*                                                      */
    /*  4.1.3 COMPUTE AERODYNAMIC COEFFICIENTS USING LINEAR */
    /*        INTERPOLATION                                 */
    /*                                                      */
    /****************************************************** */

    ca0 = msldata_ptr->fca0[km] +
        msldata_ptr->slpca0[km] * dmach;

    /* SUBTRACT BASE DRAG IF ENGINE BURNING */

    if (*sv2_ptr->lthrst) {
        ca0 = ca0 + msldata_ptr->fcdb[km] +
                msldata_ptr->slpcdb[km] * dmach;
    }

    cdh = (msldata_ptr->fcdhm[km] +
        msldata_ptr->slpcdhm[km] * dmach) *
        (msldata_ptr->fcdha[*mslequ_ptr->kalt] +
        msldata_ptr->slpcdha[*mslequ_ptr->kalt] * dalt);

    ca0 = ca0 + cdh;

    caa2 = msldata_ptr->fcaa2[km] +
        msldata_ptr->slpcaa2[km] * dmach;

    cnmax = msldata_ptr->fcnmax[*mslequ_ptr->kalt][km] +
        msldata_ptr->slpcnmax[*mslequ_ptr->kalt][km] * dmach;

    cnalpr = msldata_ptr->cnalpha[km] +
        msldata_ptr->slpcnalp[km] * dmach;

    /*              * AERO6  3.0 - ACHIEVED ACCELERATION *                  */
    /*              **************************************                  */
    /*                                                                      */
    /*    3.0 APPLY TRIM AND COMMAND LIMITS TO BOTH CHANNELS.               */
    /*                                                                      */
    /************************************************************************/
    /*                                                                      */

    if (*sv2_ptr->lguide) {

        tempa = cnmax**mslequ_ptr->qsgrav;

        if (tempa > CMDLIMIT) tempa=CMDLIMIT;

        if (fabs(fg_exp.accmr) > tempa) {
            fg_exp.accmr=sign(tempa,fg_exp.accmr);
        }

        if (fabs(fg_exp.accmi) > tempa) {
            fg_exp.accmi=sign(tempa,fg_exp.accmi);
        }
    }

/*C*/
/*C    3.1 APPLY AUTOPILOT GAIN AND TIME CONSTANT */
/*C */
/*C*********************************************************************** */
/*C */
/*
      WAPB=FWAPB(KALT)+SLPWAPB(KALT)*DALT
      WAPS=FWAPS(KALT)+SLPWAPS(KALT)*DALT
      TEMPA=WMACH
      IF(TEMPA.GT.TMACHLIM) TEMPA=TMACHLIM
      TAUP=WAPB + TEMPA*WAPS
      IF(TAUP.LT.TAUPLL) TAUP=TAUPLL
      IF(TAUP.GT.TAUPUL) TAUP=TAUPUL
      WKAP=AUTOPLGN
      TAU=DT*TAUP
      ACMR=ACMR + (ACCMR*WKAP-ACMR)*TAU
      ACMI=ACMI + (ACCMI*WKAP-ACMI)*TAU
      IF(ABS(ACMR).LT.SMALL1) ACMR=0.0
      IF(ABS(ACMI).LT.SMALL1) ACMI=0.0
*/
    amr=fg_exp.accmr;
    ami=fg_exp.accmi;

    /*                                                                       */
    /*    3.2 COMPUTE ANGLE OF ATTACK AND TILT FROM VELOCITY TO              */
    /*        MISSILE COORDINATES.                                           */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */

    tempa = cnalpr / (*mslequ_ptr->qsgrav);
    alpy  = amr*tempa;
    alpp  = ami*tempa;

    *sv2_ptr->tvmr = alpy*8.72665e-3f;
    *sv2_ptr->tvmi = alpp*8.72665e-3f;
    *sv2_ptr->dvm  = 2.0f / (1.0f + *sv2_ptr->tvmr**sv2_ptr->tvmr
                                + *sv2_ptr->tvmi**sv2_ptr->tvmi);

    alpsq = alpy*alpy + alpp*alpp;

    /*                                                                        */
    /*    3.3 COMPUTE AXIAL ACCELERATION AND ADD GRAVITY TO ACCELERATION.     */
    /*                                                                        */
    /*    3.3.1 TRANSFORM GRAVITY TO MISSILE COORDINATES.                     */
    /*                                                                        */
    /**************************************************************************/

    tempb = -fg_exp.dfm*fg_exp.tfmi*G;

    gm1 = tempb;
    workar = -tempb*fg_exp.tfmr;
    workai = -G - tempb*fg_exp.tfmi;

    gmr = fg_exp.rfmr*workar - fg_exp.rfmi*workai;
    gmi = fg_exp.rfmi*workar + fg_exp.rfmr*workai;

    /*                                                                       */
    /*    3.3.2 COMPUTE AXIAL ACCELERATION.                                  */
    /*          ADD IN THRUST IF ENGINE IS BURNING.                          */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */

    *mslequ_ptr->am1 = (-ca0 - caa2*alpsq) * *mslequ_ptr->qsgrav + gm1;

    if (*sv2_ptr->lthrst) {
        *mslequ_ptr->am1 = *mslequ_ptr->am1 + *sv2_ptr->t**sv2_ptr->gravw;
    }

    /*                                                                      */
    /*    3.3.3 ADD GRAVITY IN MISSILE COORDINATES TO ACCELERATION IN       */
    /*          MISSILE COORDINATES.                                        */
    /*                                                                      */
    /************************************************************************/
    /*                                                                      */

    amr = amr + gmr;
    ami = ami + gmi;

    /*                                                                       */
    /*    3.3.4 COMPUTE VD BY COMPUTING FIRST COMPONENT OF ACCELERATION IN   */
    /*          VELOCITY COORDINATES.                                        */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */

    *sv2_ptr->vd=*sv2_ptr->dvm*(*mslequ_ptr->am1 - amr**sv2_ptr->tvmr
          - ami**sv2_ptr->tvmi) - *mslequ_ptr->am1;

    /*                                                                       */
    /*    3.3.5 TRANSFORM ACCELERATION FROM MSL TO FIXED COORDINATES USING   */
    /*          QUATERNION TILT AND ROLL.                                    */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */

    workar = fg_exp.rfmr*amr + fg_exp.rfmi*ami;
    workai = -fg_exp.rfmi*amr + fg_exp.rfmr*ami;

    tempb = fg_exp.dfm*(*mslequ_ptr->am1 - workar*fg_exp.tfmr - workai*fg_exp.tfmi);
    *mslequ_ptr->af1 = tempb - *mslequ_ptr->am1;
    *mslequ_ptr->afr = workar + tempb*fg_exp.tfmr;
    *mslequ_ptr->afi = workai + tempb*fg_exp.tfmi;

    /*                                                                       */
    /*              ****************************                             */
    /*              * PWSD6  3.0 - INTEGRATION *                             */
    /*              ****************************                             */
    /*                                                                       */
    /*    3.1 SAVE CURRENT VELOCITY VECTOR.                                  */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */

    tempa  = *sv2_ptr->vf1;
    workar = *sv2_ptr->vfr;
    workai = *sv2_ptr->vfi;

    /*                                                                       */
    /*    3.2 UPDATE MISSILE POSITION.                                       */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */
    /*        INTEGRATE ACCELERATION TO OBTAIN NEW MISSILE VELOCITY.         */
    /*                                                                       */

    *sv2_ptr->vf1 = *sv2_ptr->vf1 + *mslequ_ptr->af1**sv2_ptr->dt;
    *sv2_ptr->vfr = *sv2_ptr->vfr + *mslequ_ptr->afr**sv2_ptr->dt;
    *sv2_ptr->vfi = *sv2_ptr->vfi + *mslequ_ptr->afi**sv2_ptr->dt;
    *sv2_ptr->v = (float) sqrt(  *sv2_ptr->vf1**sv2_ptr->vf1
                       + *sv2_ptr->vfr**sv2_ptr->vfr
                       + *sv2_ptr->vfi**sv2_ptr->vfi);

    /*C */
    /*C        INTEGRATE BAROMETRIC ALTITUDE. */
    /*C */

    *sv2_ptr->h = *sv2_ptr->h + (*sv2_ptr->vfi + workai)**sv2_ptr->dth;

    /*C */
    /*C        INCREMENT TIME. */
    /*C */

    *sv2_ptr->ftime = *sv2_ptr->ftime + *sv2_ptr->dt;

    /*C */
    /*C        INTEGRATE WEIGHT. */
    /*C */

    if (*sv2_ptr->lthrst) *sv2_ptr->w = *sv2_ptr->w + *sv2_ptr->wd**sv2_ptr->dt;

    /*C */
    /*C        INTEGRATE VELOCITY USING TRAPEZOIDAL INTEGRATION. */
    /*C */

    *mslequ_ptr->msl_pos_n = *mslequ_ptr->msl_pos_n + (*sv2_ptr->vf1+tempa)**sv2_ptr->dth;
    *mslequ_ptr->msl_pos_e = *mslequ_ptr->msl_pos_e + (*sv2_ptr->vfr+workar)**sv2_ptr->dth;
    *mslequ_ptr->msl_pos_u = *mslequ_ptr->msl_pos_u + (*sv2_ptr->vfi+workai)**sv2_ptr->dth;


    /*                                                                       */
    /*    3.3.3 IRU/INS MODEL.                                               */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */
    /*          COMPUTE A NEW TARGET POSITION.                               */
    /*                                                                       */
    /* 3330 CONTINUE */

    ptf1 = mslin_ptr->posmt[islot][1] + *sv2_ptr->vtf1**sv2_ptr->dt;
    ptfr = mslin_ptr->posmt[islot][0] + *sv2_ptr->vtfr**sv2_ptr->dt;
    ptfi = mslin_ptr->posmt[islot][2] + *sv2_ptr->vtfi**sv2_ptr->dt;

    /*                                                                       */
    /*    3.3.4 COMPUTE DIFFERENTIAL RANGE AND MAGNITUDE OF DIFFERENTIAL     */
    /*          RANGE.                                                       */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */
    /* 3340 CONTINUE */

    *sv2_ptr->dlrf1 = ptf1 - *mslequ_ptr->msl_pos_n;
    *sv2_ptr->dlrfr = ptfr - *mslequ_ptr->msl_pos_e;
    *sv2_ptr->dlrfi = ptfi - *mslequ_ptr->msl_pos_u;

    *sv2_ptr->dlvf1 = *sv2_ptr->vtf1 - *sv2_ptr->vf1;
    *sv2_ptr->dlvfr = *sv2_ptr->vtfr - *sv2_ptr->vfr;
    *sv2_ptr->dlvfi = *sv2_ptr->vtfi - *sv2_ptr->vfi;
    *sv2_ptr->r = (float) sqrt(  *sv2_ptr->dlrf1**sv2_ptr->dlrf1
                       + *sv2_ptr->dlrfr**sv2_ptr->dlrfr
                       + *sv2_ptr->dlrfi**sv2_ptr->dlrfi);

    /*                                                                       */
    /*    3.4 CALCULATE TIME TO GO TO POINT OF CLOSEST APPROACH.             */
    /*                                                                       */
    /*************************************************************************/
    /*                                                                       */
    /*        COMPUTE NEW RANGE RATE BETWEEN MISSILE AND TARGET.  BRANCH     */
    /*        IF A FAILURE HAS BEEN DETECTED.                                */
    /*                                                                       */
    /*      IF(LWSAFAIL(LWSVSLOT).NE.0) GO TO 4000 */

    rrd = *sv2_ptr->dlrf1**sv2_ptr->dlvf1 +
          *sv2_ptr->dlrfr**sv2_ptr->dlvfr +
          *sv2_ptr->dlrfi**sv2_ptr->dlvfi;

    *sv2_ptr->rd = rrd/(*sv2_ptr->r);

    /*                                                                      */
    /*    3.4.1 BRANCH IF CLOSING RATE FAILURE IS DETECTED.                 */
    /*                                                                      */
    /************************************************************************/
    /*                                                                      */

    if (!*sv2_ptr->lthrst) {

        /* SimBuilder failure enable */

        if (ptrData->gen_sim.min_rd_enabled &&
            *sv2_ptr->rd >= ptrData->gen_sim.min_rd) {
            mslout_ptr->ifail[islot] = 29;
            mslout_ptr->ifail2[islot] = 4;
            goto CONTINUE_7100;
        } else if (ptrData->gen_sim.min_vel_enabled &&
                   *sv2_ptr->v <= ptrData->gen_sim.min_vel) {
            mslout_ptr->ifail[islot] = 5;
            mslout_ptr->ifail2[islot] = 4;
            goto CONTINUE_7100;
        }

    /*                                                                      */
    /*    3.4.2 WHEN TMTOGO IS LESS THAN TCLOSE SECONDS SET LCLOSE TO TRUE  */
    /*          AND COMPUTE TMTOGO WITH ACCURATE METHOD.                    */
    /*                                                                      */
    /************************************************************************/
    /*                                                                      */

    } else {
        if (*sv2_ptr->rd > -SMALL1) {
           goto CONTINUE_3500;
        }
    }

    if (!*sv2_ptr->lclose) {
        *sv2_ptr->tmtogo= -(*sv2_ptr->r)/(*sv2_ptr->rd);
         if(*sv2_ptr->tmtogo > TCLOSE) goto CONTINUE_3500;
         *sv2_ptr->lclose = TRUE;
    }

    *sv2_ptr->tmtogo = -rrd/(  *sv2_ptr->dlvf1**sv2_ptr->dlvf1
                             + *sv2_ptr->dlvfr**sv2_ptr->dlvfr
                             + *sv2_ptr->dlvfi**sv2_ptr->dlvfi);

    /*                                                                      */
    /*    3.4.3 SET END GAME FLAG AND CHECK FOR END OF FLIGHT.              */
    /*          SAVE DIFFERENTIAL RANGE AND ACCELERATION FOR POST FLIGT     */
    /*          COMPUTATIONS.                                               */
    /*                                                                      */
    /************************************************************************/
    /*                                                                      */

    if (!*mslequ_ptr->lendgm) {
        if(*sv2_ptr->tmtogo > *sv2_ptr->tout2) goto CONTINUE_3500;
        *mslequ_ptr->lendgm= TRUE;
    }

    if (*sv2_ptr->tmtogo > *sv2_ptr->tout) goto CONTINUE_3500;

    *sv2_ptr->lpostf = TRUE;

/*
    if (lwsvtarg.ge.3) then
         atnf1 = atdaxacl(lwsvtarg)-af1
         atnfr = atdayacl(lwsvtarg)-afr
         atnfi = -atdazacl(lwsvtarg)-afi
      elseif (lwsvtarg.eq.2) then
         atnf1 = atgvacx2-af1
         atnfr = atgvacy2-afr
         atnfi = -atgvacz2-afi
      else
         atnf1 = atgvacx1-af1
         atnfr = atgvacy1-afr
         atnfi = -atgvacz1-afi
      end if
*/

    /*                                                                            */
    /*    3.5 SET TERMINAL MODE FLAG IF TIME TO GO IS LESS THAN TMLFBSOF SECONDS. */
    /*                                                                            */
    /******************************************************************************/
    /*                                                                            */

CONTINUE_3500:

    /*                                                                            */
    /*      if (*sv2_ptr->tmtogo < TMLFBSOF) *sv2_ptr->ltrmnl = TRUE;             */
    /*                                                                            */
    /*    3.3 ERROR CHECKS.                                                       */
    /*                                                                            */
    /*    8.8.1 BRANCH IF MAXIMUM FLIGHT TIME HAS NOT BEEN EXCEEDED.              */
    /*                                                                            */
    /******************************************************************************/
    /*                                                                            */

    /* SimBuilder failure enable */

    if (ptrData->gen_sim.max_tof_enabled) {
        if (*sv2_ptr->ftime >= ptrData->gen_sim.max_tof) {
            mslout_ptr->ifail[islot] = 20;
            mslout_ptr->ifail2[islot] = 4;
            goto CONTINUE_7100;
        }
    }

    /*                                                                        */
    /*              ********************************                          */
    /*              * PWSD6  4.0 - VARIABLE UPDATE *                          */
    /*              ********************************                          */
    /*                                                                        */
    /*    4.0 UPDATE MISSILE OUTPUT PARAMETERS                                */
    /*                                                                        */
    /**************************************************************************/
    /*                                                                        */
    /*          ASSIGN MISSILE VELOCITY.                                      */
    /*                                                                        */

CONTINUE_7100:

    mslout_ptr->posmn[islot] = *mslequ_ptr->msl_pos_n;
    mslout_ptr->posme[islot] = *mslequ_ptr->msl_pos_e;
    mslout_ptr->posmu[islot] = *mslequ_ptr->msl_pos_u;

    /*                                                              */
    /* THESE ACCELERATION COMPONENTS DO NOT INCLUDE THRUST OR DRAG. */
    /*                                                              */

    mslout_ptr->tof[islot] = *sv2_ptr->ftime;
    mslout_ptr->timtgo[islot] = *sv2_ptr->tmtogo;
    mslout_ptr->wepspd[islot] = *sv2_ptr->v;
    mslout_ptr->dmiss[islot] = *sv2_ptr->r;

CONTINUE_9999:

	 return;

    /* END OF MODULE DYN_GENERIC */

}

short faacsims::set_data_pointers(CHAR_T *sim_name, DATA_T **pOutData)
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/

    MESSAGE_T *pMsg;
    DATA_T    *pData;
    MSLOUT_T  *mslout_ptr;
    SIMCON_T  *simcon_ptr;
    INT_32_T   islot;

    mslout_ptr  = &MSLOUT;
    simcon_ptr  = &SIMCON;

    /* Modify islot for 'c' arrays. */

    islot = simcon_ptr->islot - 1;

    /*----------------------------------------------------------------*/
    /* 2.0 SET DATA POINTERS                                          */
    /*----------------------------------------------------------------*/

    pMsg  = sim_name_exp.pMsg;
    pData = sim_data_exp.pData;

    /* Position both linked lists to the proper position. */
    while ( pMsg ) {

        /* Linked lists are positioned correctly when */
        /* pMsg->the_string == sim_name.              */
        if ( !strcmp(sim_name, pMsg->the_string) ) {
            break;
        } else {
            pMsg  = pMsg->pNextMsg;
            pData = pData->pNext;
        }
    }

    /* Make sure sim_name was found in data file. */
    if ( pMsg ) {

        /* assign data pointer to this missiles data parameters */
        *pOutData = pData;

    } else {

        mslout_ptr->ierror[islot] = 2;
        printf("%s not found in %s data file.\n",
                sim_name,
                SBDATAFILENAME);

        return SB_GENERIC_ERROR;
    }

    return SB_SUCCESS;

}

FLOAT_32_T faacsims::sign(FLOAT_32_T value, FLOAT_32_T signed_number)
{
    FLOAT_32_T rvalue;

    if (signed_number < 0.0) {
        rvalue = -value;
    } else {
        rvalue = value;
    }

    return rvalue;

}

FLOAT_32_T faacsims::prsrat(FLOAT_32_T h, FLOAT_32_T dth, FLOAT_32_T vfi)
{
    /* ************************************** */
    /*                                        */
    /* 1.0 COMPUTE ATMOSPHERIC PRESSURE RATIO */
    /*                                        */
    /* ************************************** */

    FLOAT_32_T tempa, tempb;

    tempa = h + vfi * dth;

    if (tempa <= 50000.0) {
        tempb = ( (4.848465E-15f*tempa+1.708091E-10f) *
                  tempa+1.835278E-5f) * tempa + 1.0f;
    } else {
        tempb = ( (8.708569E-15f*tempa-5.306787E-10f) *
                  tempa+5.883669E-5f) * tempa + 0.243958f;
    }

    /* END OF MODULE PRSRAT */

    return ((1.0f/tempb)*(1.0f/tempb));

}

FLOAT_32_T faacsims::alt_calc(FLOAT_32_T x, FLOAT_32_T y, FLOAT_32_T z)
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/

	FLOAT_32_T altitude;

	altitude = z + (x * x + y * y) * 2.389e-8f;


    return altitude;

}

short faacsims::generic_seeker(INT_32_T islot, FLOAT_32_T tgtspd, FLOAT_32_T coslam, FLOAT_32_T dlvlsq)
{
    INT_16_T rvalue = CONTINUE_NORMAL;

    /* if current seeker phase is less than the last possible seeker phase, check if next */
    /* seeker phase is enabled. */
    if (*mslequ_ptr->seeker_phase < MAX_NUM_SEEKER_PHASES-1 ) {

        /* Check if next seeker phase is enabled. */
        if (ptrData->seeker.phase[*mslequ_ptr->seeker_phase+1].enabled) {

            /* Next seeker phase is enabled.  See if seeker phase should be updated. */
            update_seeker_phase(ptrData->seeker.phase[*mslequ_ptr->seeker_phase].transition_type,
                                ptrData->seeker.phase[*mslequ_ptr->seeker_phase].transition_value);
        }
    }

    /* Execute the proper type of seeker for this phase. */
    switch (ptrData->seeker.phase[*mslequ_ptr->seeker_phase].seeker_type)
    {
    case SEEKER_IR:
        {
            rvalue = ir_seeker_model(islot, tgtspd, coslam, dlvlsq);
            break;
        }
    case SEEKER_RF_ACTIVE:
        {
            rvalue = rf_active_seeker_model(islot, coslam, dlvlsq);
            break;
        }
    case SEEKER_RF_SEMI_ACTIVE:
        {
            rvalue = rf_semi_active_seeker_model(islot, coslam, dlvlsq);
            break;
        }
    case SEEKER_INERTIAL:
        {
            rvalue = inertial_seeker_model();
            break;
        }
    }

    return rvalue;

}

short faacsims::update_seeker_phase(INT_32_T transition_type, FLOAT_32_T transition_value)
{
    switch (transition_type)
    {
    case PT_MISSILE_TIME_OF_FLIGHT:
        {
            /* Transition to new seeker phase if flight time is  */
            /* is greater than or equal to the transition value. */
            if (*sv2_ptr->ftime > (transition_value - 0.01))
            {
                *mslequ_ptr->seeker_phase = *mslequ_ptr->seeker_phase + 1;
            }
            break;
        }
    case PT_RANGE_TO_TARGET:
        {
            /* Transition to new seeker phase if range to target is  */
            /* is less than or equal to the transition value. */
            if (*sv2_ptr->r <= transition_value)
            {
                *mslequ_ptr->seeker_phase = *mslequ_ptr->seeker_phase + 1;
            }
            break;
        }
    case PT_TARGET_DETECTION:
        {
            /*!! This phase transition value not supported yet. */
            break;
        }
    case PT_TIME_AFTER_LAST_PHASE:
        {
            /*!! This phase transition value not supported yet. */
            break;
        }
    case PT_TIME_TO_GO:
        {
            /* Transition to new seeker phase if time to go is  */
            /* is less than or equal to the transition value. */
            if (*sv2_ptr->tmtogo < (transition_value + 0.01))
            {
                *mslequ_ptr->seeker_phase = *mslequ_ptr->seeker_phase + 1;
            }
            break;
        }
    }

    return 0;

}

short faacsims::ir_seeker_model(INT_32_T islot, FLOAT_32_T tgtspd, FLOAT_32_T coslam, FLOAT_32_T dlvlsq)
{
    FLOAT_32_T cosa, rzero, wloslm;
    BOOLEAN_32_T lafterb;

    MSLIN_T   * mslin_ptr;
    MSLOUT_T  * mslout_ptr;
    SIMCON_T  * simcon_ptr;

    mslin_ptr   = &MSLIN;
    mslout_ptr  = &MSLOUT;
    simcon_ptr  = &SIMCON;

    /* FAAC_GENERIC() allocates space for msldata */
    msldata_ptr = &msldata;

    /* Pwsmsl() allocates space for sv2_equivalence */
    sv2_ptr      = &sv2_equivalence;

    /*  2.3   SEEKER CHECKS */

    /*  2.3.1 COMPUTE AND CHECK MAX SEEKER RANGE (rzero) */
    /*                                                   */
    /*************************************************** */
    /*     INITIALIZE LOS RATE TO MECHANICAL LIMIT       */

    wloslm = ptrData->seeker.max_los_rate_total;

    /* LOS RATE LIMIT WILL BE LEFT AT MAXIMUM VALUE IF THE TARGET    */
    /* AFTERBURNER IS ON OR IF THE TARGET IS WITHIN RTRACK FEET      */
    /* OF THE MISSILE.  OTHERWISE, IT WILL BE COMPUTED AS A FUNCTION */
    /* OF TARGET ASPECT ANGLE AND RANGE.                             */

    if ( *sv2_ptr->r > msldata_ptr->rtrack ) {

        /* DETERMINE IF AFTERBURNER ON */

        lafterb = (BOOLEAN_32_T) mslin_ptr->xmsl[islot][0].l;

        if (!lafterb) {

            /* CALCULATE COSINE OF TARGET SOLID ASPECT ANGLE */

            cosa = (*sv2_ptr->vtf1**sv2_ptr->dlrf1 +
                    *sv2_ptr->vtfr**sv2_ptr->dlrfr +
                    *sv2_ptr->vtfi**sv2_ptr->dlrfi) /
                    (tgtspd**sv2_ptr->r);

            /* COMPUTE MAXIMUM SEEKER RANGE  */

            rzero = (msldata_ptr->rmaxcof1 +
                cosa * (msldata_ptr->rmaxcof2 +
                cosa * msldata_ptr->rmaxcof3 ) );

            /* CHECK IF CURRENT RANGE IS WITHIN MAXIMUM RANGE */

            if ( *sv2_ptr->r >= rzero ) {
                mslout_ptr->ifail[islot] = 33;
                return CONTINUE_AT_3100;
            }

            /*  2.3.2 COMPUTE LOS RATE LIMIT (wloslm)  */
            /*        AND LIMIT TO MECHANICAL MAXIMUM  */
            /*                                         */
            /***************************************** */

            wloslm = ( rzero - *sv2_ptr->r ) *
                (msldata_ptr->wlosmcof / rzero );

            if ( wloslm > ptrData->seeker.max_los_rate_total ) {
                wloslm = ptrData->seeker.max_los_rate_total;
            }
        }
    }

    /*                                                         */
    /*  2.3.3 CHECK COSINE OF GIMBAL ANGLE LAMBDA              */
    /*        AGAINST ITS LIMIT (CGIMLM).  BYPASS BOTH SEEKER  */
    /*        CHECKS DURING END GAME.                          */
    /*                                                         */
    /********************************************************* */

    if (!*mslequ_ptr->lendgm) {

        if (coslam < ptrData->seeker.cos_max_gimbal_solid_angle) {

            mslout_ptr->ifail[islot] = 6;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;

            /*                                                   */
            /*  2.3.4 CHECK LOS RATE AGAINST ITS LIMIT (wloslm). */
            /*                                                   */
            /*************************************************** */
        } else if (dlvlsq >=
            ((wloslm**sv2_ptr->r)*(wloslm**sv2_ptr->r))) {

            mslout_ptr->ifail[islot] = 7;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;
        }
    }

    return CONTINUE_NORMAL;

}

short faacsims::rf_active_seeker_model(INT_32_T islot, FLOAT_32_T coslam, FLOAT_32_T dlvlsq)
{
    MSLOUT_T  * mslout_ptr;

    mslout_ptr  = &MSLOUT;

    /* TARGET DETECTION RANGE CHECK. */

    /* Fail if target not within detection range */
    if ( *sv2_ptr->r > ptrData->seeker.phase[*mslequ_ptr->seeker_phase].rf_tracking_range) {

        /*    36  OUTSIDE MISSILE SEEKER RANGE */
        mslout_ptr->ifail[islot] = 36;
        mslout_ptr->ifail2[islot] = 4;
        return CONTINUE_AT_7100;
    }

    /* MISSILE GIMBAL ANGLE CHECK. */

    if (!*mslequ_ptr->lendgm) {

        if (coslam < ptrData->seeker.cos_max_gimbal_solid_angle) {

            mslout_ptr->ifail[islot] = 6;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;

        /*  CHECK LOS RATE AGAINST ITS LIMIT. */
        } else if (dlvlsq >=
            ((ptrData->seeker.max_los_rate_total**sv2_ptr->r) *
             (ptrData->seeker.max_los_rate_total**sv2_ptr->r))) {

            mslout_ptr->ifail[islot] = 7;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;
        }
    }

    return CONTINUE_NORMAL;

}

short faacsims::rf_semi_active_seeker_model(INT_32_T islot, FLOAT_32_T coslam, FLOAT_32_T dlvlsq)
{
    MSLIN_T   * mslin_ptr;
    MSLOUT_T  * mslout_ptr;
    FLOAT_32_T vf1, vfr, vfi;
    FLOAT_32_T vl1, vlr, vli;
    FLOAT_32_T dlrf1, dlrfr, dlrfi;
    FLOAT_32_T missile_velocity_magn;
    FLOAT_32_T range, tempa, tempb;
    FLOAT_32_T cos_solid_gimbal_angle_launcher;
    FLOAT_32_T dfl, tflr, tfli;

    mslin_ptr   = &MSLIN;
    mslout_ptr  = &MSLOUT;

    /*  if illumination check */
    if (!*mslequ_ptr->lendgm) {
        if (ptrData->seeker.phase[*mslequ_ptr->seeker_phase].rf_illumination) {

            vf1 = mslin_ptr->velml[islot][1];
            vfr = mslin_ptr->velml[islot][0];
            vfi = mslin_ptr->velml[islot][2];
            missile_velocity_magn = (float) sqrt(vf1*vf1 + vfr*vfr + vfi*vfi);

            dlrf1 = mslin_ptr->posmt[islot][1] - mslin_ptr->posml[islot][1];
            dlrfr = mslin_ptr->posmt[islot][0] - mslin_ptr->posml[islot][0];
            dlrfi = mslin_ptr->posmt[islot][2] - mslin_ptr->posml[islot][2];

            range = (float) sqrt(dlrf1*dlrf1 + dlrfr*dlrfr + dlrfi*dlrfi);


            /* COMPUTE TILT FROM F TO L */

            tempa = range + dlrf1;

            if (tempa <= (range * SMALL1)) {

                if ( (dlrfr != 0.0) || (dlrfi != 0.0) ) {

                    tempa = (float) ((dlrfr*dlrfr + dlrfi*dlrfi)*0.5 / range);

                    tflr = dlrfr/tempa;
                    tfli = dlrfi/tempa;
                    dfl  = tempa/range;
                } else {

                    tflr = TLT180;
                    tfli = TLT180;
                    dfl  = DSC180;
                }
            } else {

                tflr = dlrfr/tempa;
                tfli = dlrfi/tempa;
                dfl  = tempa/range;
            }

            /*                                                      */
            /* TRANSFORM LAUNCHER VELOCITY FROM F TO L COORDINATES. */
            /*                                                      */

            tempb = dfl*(vf1 + vfr*tflr + vfi*tfli);

            vl1 = tempb - vf1;
            vlr = *sv2_ptr->vfr - tempb*tflr;
            vli = *sv2_ptr->vfi - tempb*tfli;

            cos_solid_gimbal_angle_launcher = vl1 / missile_velocity_magn;

            if (cos_solid_gimbal_angle_launcher < 0.5) {

                /*    14  LAUNCHER RADAR BROKE LOCK            */
                /*        LAUNCHER RADAR OUTSIDE GIMBAL LIMITS */
                mslout_ptr->ifail[islot] = 14;
                return CONTINUE_AT_7100;
            }
        }
    }

    /* Fail if target not within detection range */
    if ( *sv2_ptr->r > ptrData->seeker.phase[*mslequ_ptr->seeker_phase].rf_tracking_range) {

        /*    36  OUTSIDE MISSILE SEEKER RANGE */
        mslout_ptr->ifail[islot] = 36;
        mslout_ptr->ifail2[islot] = 4;
        return CONTINUE_AT_7100;
    }

    /* MISSILE GIMBAL ANGLE CHECK. */

    if (!*mslequ_ptr->lendgm) {

        if (coslam < ptrData->seeker.cos_max_gimbal_solid_angle) {

            mslout_ptr->ifail[islot] = 6;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;

        /*  CHECK LOS RATE AGAINST ITS LIMIT. */
        } else if (dlvlsq >=
            ((ptrData->seeker.max_los_rate_total**sv2_ptr->r) *
             (ptrData->seeker.max_los_rate_total**sv2_ptr->r))) {

            mslout_ptr->ifail[islot] = 7;
            mslout_ptr->ifail2[islot] = *sv2_ptr->ildlg;
            return CONTINUE_AT_7100;
        }
    }

    return CONTINUE_NORMAL;

}

short faacsims::inertial_seeker_model()
{
    /* This seeker model is not supported yet. */
    return CONTINUE_NORMAL;

}

short faacsims::generic_guidance(INT_32_T islot)
{
    INT_16_T rvalue = CONTINUE_NORMAL;

    test_proc(islot);
    return rvalue;

}

short faacsims::test_proc(INT_32_T islot)
{
    FLOAT_32_T  atm1, atmi, atmr, atsi, atsr, azr, biasi,
                biasr, biasv, cazr, celr, dlrm1, dlrmi,
                dlrmr, dlvs1, dlvsi, dlvsr, dms, ellim, elr, pdlvf1,
                pdlvfi, pdlvfr, rmid, rmsi, rmsr, rv, sigdaz, 
                sigdel, tazr, telr, tempa,
                tempb, tib33, tmsi, tmsr, vtempi,
                vtempr, wktgo, wlamda, workai, workar, workbi,
                workbr, workci, workcr, wlosdr, wlosdi; /*, cosasp, wks, wkt, xmtrng*/

    MSLIN_T   * mslin_ptr;

    mslin_ptr  = &MSLIN;

/*C */
/*C    1.2 CALCULATE LINE OF SIGHT RATES. */
/*C */
/*C    1.2.1 COMPUTE DIFFERENTIAL VELOCITY IN SEEKER COORDS. */
/*C*********************************************************************** */
/*C */
/*C            COMPUTE V EXTRAPOLATED FORWARD TO DT*DTFRAC (VMID). */
/*C */
    fg_exp.vmid = (float) (*sv2_ptr->v + *sv2_ptr->vd * *sv2_ptr->dt*0.5);

/*C */
/*C            BRANCH IF CONTROL HAS NOT BEEN INITIATED. */
/*C */
    if (*sv2_ptr->lguide) {

/*C */
/*C            COMPUTE DIFFERENTIAL VELOCITY IN FIXED COORDS USING MISSILE */
/*C            VELOCITY PREDICTED AHEAD DT*DTFRAC SECONDS. */
/*C */
        pdlvf1 = *sv2_ptr->vtf1 - (*sv2_ptr->vf1*fg_exp.vmid/(*sv2_ptr->v));
        pdlvfr = *sv2_ptr->vtfr - (*sv2_ptr->vfr*fg_exp.vmid/(*sv2_ptr->v));
        pdlvfi = *sv2_ptr->vtfi - (*sv2_ptr->vfi*fg_exp.vmid/(*sv2_ptr->v));
/*C */
/*C            TRANSFORM RANGE VECTOR FROM FIXED TO MSL COORDS THROUGH */
/*C            TILT AND ROLL QUATERNIONS. */
/*C */
        tempb = fg_exp.dfm*(*sv2_ptr->dlrf1 + *sv2_ptr->dlrfr*fg_exp.tfmr + *sv2_ptr->dlrfi*fg_exp.tfmi);
        dlrm1 = tempb - *sv2_ptr->dlrf1;
        workar = *sv2_ptr->dlrfr - tempb*fg_exp.tfmr;
        workai = *sv2_ptr->dlrfi - tempb*fg_exp.tfmi;
/*C */
      dlrmr = fg_exp.rfmr*workar - fg_exp.rfmi*workai;
      dlrmi = fg_exp.rfmi*workar + fg_exp.rfmr*workai;
/*C */
/*C            COMPUTE TILT FROM MISSILE TO SEEKER COORDINATES. */
/*C */
      tempb = *sv2_ptr->r+dlrm1;
      workar=dlrmr;
      workai=dlrmi;

      if (tempb <= *sv2_ptr->r*SMALL1) {
         tempa = *sv2_ptr->r*SMALL2;
         if (fabs(dlrmr) < tempa) workar = sign(tempa,dlrmr);
         if (fabs(dlrmi) < tempa) workai = sign(tempa,dlrmi);
         tempb = 0.5f*(workar*workar+workai*workai)/(*sv2_ptr->r);
      }
      tmsr = workar/tempb;
      tmsi = workai/tempb;
      dms = tempb/(*sv2_ptr->r);

/*C */
/*C            COMPUTE PATH ROLL FROM MISSILE TO SEEKER COORDINATES. */
/*C */
        tempa = -dms*tmsr;
        if (tempa <= UNITYM) {
            tempb = (float) sqrt(1.0-tempa*tempa);
            rmsr=(1.0f+tempa*tmsr)/tempb;
            rmsi=tempa*tmsi/tempb;
            *mslequ_ptr->svrmsr=rmsr;
            *mslequ_ptr->svrmsi=rmsi;
        } else {
            rmsr=*mslequ_ptr->svrmsr;
            rmsi=*mslequ_ptr->svrmsi;
        }
/*C */
/*C            TRANSFORM PREDICTED DIFF VELOCITY FROM FIXED TO MSL COORDS */
/*C            USING TILT AND ROLL QUATERNIONS. */
/*C */
      tempb=fg_exp.dfm*(pdlvf1+pdlvfr*fg_exp.tfmr+pdlvfi*fg_exp.tfmi);
      tempa=tempb-pdlvf1;
      workar=pdlvfr-tempb*fg_exp.tfmr;
      workai=pdlvfi-tempb*fg_exp.tfmi;

      workbr=fg_exp.rfmr*workar - fg_exp.rfmi*workai;
      workbi=fg_exp.rfmi*workar + fg_exp.rfmr*workai;
/*C */
/*C            TRANSFORM PREDICTED DIFF VELOCITY FROM MSL TO SEEKER */
/*C            COORDINATES USING TILT AND ROLL QUATERNIONS. */
/*C */
      tempb=dms*(tempa+workbr*tmsr+workbi*tmsi);
      dlvs1=tempb-tempa;
      workcr=workbr-tempb*tmsr;
      workci=workbi-tempb*tmsi;

      dlvsr=rmsr*workcr - rmsi*workci;
      dlvsi=rmsi*workcr + rmsr*workci;
/*C */
/*C   1.2.2 COMPUTE LINE OF SIGHT RATE BY CHANNEL.  USE FILTER */
/*C         DURING NON-ACTIVE PHASE. */
/*C */
/*C************************************************************************ */
/*C */
      *sv2_ptr->rd = (*sv2_ptr->dlrf1*(*sv2_ptr->vtf1 - *sv2_ptr->vf1)
          + *sv2_ptr->dlrfr*(*sv2_ptr->vtfr - *sv2_ptr->vfr)
          + *sv2_ptr->dlrfi*(*sv2_ptr->vtfi - *sv2_ptr->vfi))/(*sv2_ptr->r);

      rmid=*sv2_ptr->r+(*sv2_ptr->rd+dlvs1)* *sv2_ptr->dt*0.25f;
      sigdaz=dlvsr/rmid;
      sigdel=dlvsi/rmid;
/*      if (.not. lactgd) { */
/*         wks=(dt/flttccof)+1.0; */
/*         wkt=dt/fltgncof; */
/*         wlosdr=(wkt*(sigdaz+psgdaz) + wlosdr)/wks; */
/*         wlosdi=(wkt*(sigdel+psgdel) + wlosdi)/wks; */
/*         psgdaz=sigdaz; */
/*         psgdel=sigdel; */
/*      } else { */
         wlosdr=sigdaz;
         wlosdi=sigdel;
/*      } */

/*C */
/*C    1.3 COMPUTE AZIMUTH AND ELEVATION GIMBAL ANGLES IN RADIANS. */
/*C        ALSO COMPUTE COSINES AND TANGENTS OF THESE ANGLES FOR */
/*C        USE IN GUIDANCE LOGIC. */
/*C */
/*C*********************************************************************** */
/*C */
      azr = (float) asin(dlrmr/(*sv2_ptr->r));
      elr = (float) atan2(dlrmi,dlrm1);
      rv = (float) sqrt(dlrm1*dlrm1+dlrmi*dlrmi);
      cazr=rv/(*sv2_ptr->r);
      tazr=dlrmr/rv;
      celr=dlrm1/rv;
      telr=dlrmi/dlrm1;
/*C */
/*C   1.4 SENSOR FAILURE CHECKS. */
/*C */
/*C   1.4.1 BRANCH IF NO GIMBAL LIMIT FAILURE IS DETECTED.  BRANCH */
/*C         DURING END GAME OR BEFORE ACTIVE GUIDANCE HAS BEEN */
/*C         INITIATED. */
/*C */
/*C*********************************************************************** */
/*C */
/*      IF(LENDGM.OR.(.NOT.LACTGD)) GO TO 2100 */
/*      IF(ABS(AZR).LT.GIMBLMX .AND. ABS(ELR).LT.GIMBLMX) GO TO 2100 */
/*      LWSAFAIL(LWSVSLOT)=6 */
/*      LGUIDE=.FALSE. */
/*      GO TO 21100 */
/*C */
/*C              ************************************** */
/*C              * GUID6   2.0 - CONTROL SYSTEM MODEL * */
/*C              ************************************** */
/*C */
/*C     2.1 APPLY VC LIMIT. */
/*C */
/*C*********************************************************************** */
/* 2100 CONTINUE */

      if (*mslequ_ptr->vc > -400) {
         *mslequ_ptr->vc= -400;
      } else {
         *mslequ_ptr->vc=*sv2_ptr->rd;
      }
/*C */
/*C     2.2 COMPUTE ELEVATION LOS RATE BIAS FOR TRAJECTORY SHAPING. */
/*C */
/*C*********************************************************************** */
    /* Calculate loft bias. */

      biasv = calculate_vbias();

/*C */
/*C*********************************************************************** */
/*C     2.4 COMPUTE BODY TO INERTIAL DIRECTION COSINE MATRIX */
/*C         ELEMENT TIB(3,3) (USING THE ASSUMED PHI OF ZERO, */
/*C         THIS IS SIMPLY THE COSINE OF THETA). */
/*C */
/*C*********************************************************************** */
      tib33 = fg_exp.cos_theta;
/*C */
/*C     2.5 COMPUTE VC * (SIGMA DOT + BIASES). */
/*C */
/*C*********************************************************************** */
      vtempr=*mslequ_ptr->vc*wlosdr;
      vtempi=*mslequ_ptr->vc*(wlosdi+biasv*tib33);
/*C */
/*C     2.6 COMPUTE ACCELERATION BIASES. */
/*C */
/*C     2.6.1 BRANCH IF NOT IN ACTIVE GUIDANCE. */
/*C */
/*C*********************************************************************** */
      biasr=0.0;
      biasi=0.0;

/*      if (lactgd) { */

/*C */
/*C     2.6.2 COMPUTE ACCELERATION BIAS. */
/*C */
/*C*********************************************************************** */
         tempa=*sv2_ptr->tmtogo;
         if (tempa > TTGOLMAB) tempa=TTGOLMAB;
         tempa=tempa/TTGODIV;
         wktgo=(WKTGOCF1+tempa)/(WKTGOCF2+WKTGOCF3*tempa+tempa*tempa);
/*C */
/*C     2.6.3 TRANSFORM TARGET ACCELERATION FROM FIXED TO */
/*C           SEEKER COORDINATES. */
/*C */
/*C     2.6.3.1 TRANSFORM TARGET ACCELERATION FROM FIXED TO */
/*C             MISSILE COORDINATES. */
/*C */
/*C*********************************************************************** */
/*C */
/*C             FIRST TILT, */
/*C */
         tempa=fg_exp.dfm*(*mslequ_ptr->atf1
             + *mslequ_ptr->atfr*fg_exp.tfmr
             + *mslequ_ptr->atfi*fg_exp.tfmi);

         atm1 = tempa- *mslequ_ptr->atf1;
         workar = *mslequ_ptr->atfr - tempa*fg_exp.tfmr;
         workai = *mslequ_ptr->atfi - tempa*fg_exp.tfmi;
/*C */
/*C             THEN ROLL. */
/*C */
         atmr=fg_exp.rfmr*workar-fg_exp.rfmi*workai;
         atmi=fg_exp.rfmi*workar+fg_exp.rfmr*workai;
/*C */
/*C     2.6.3.2 TRANSFORM TARGET ACCELERATION FROM MISSILE TO */
/*C             SEEKER COORDINATES. */
/*C */
/*C*********************************************************************** */
/*C */
/*C             FIRST TILT, */
/*C */
         tempa=dms*(atm1+atmr*tmsr+atmi*tmsi);
         workar=atmr-tempa*tmsr;
         workai=atmi-tempa*tmsi;
/*C */
/*C             THEN ROLL. */
/*C */
         atsr=rmsr*workar-rmsi*workai;
         atsi=rmsi*workar+rmsr*workai;
/*C */
/*C     2.6.4 COMPUTE ACCELERATION BIASES. */
/*C */
/*C*********************************************************************** */
         biasr=atsr*wktgo;
         biasi=atsi*wktgo;

/*      } */

/*C */
/*C     2.7 COMPUTE LAMBDA GAIN. */
/*C */
/*C*********************************************************************** */
      wlamda=GUIDGAN;
/*      if (lactgd) wlamda=aguidgan; */
/*C */
/*C     2.8 COMPUTE COMMANDED ACCELERATION. */
/*C */
/*C*********************************************************************** */
      fg_exp.accmr= -wlamda*(vtempr+biasr);
      fg_exp.accmi= -wlamda*(vtempi+biasi);
/*C */
/*C     2.9 APPLY COMMAND LIMITS. */
/*C */
/*C*********************************************************************** */
      ellim=ELLIMIN;
      if ((*sv2_ptr->tmtogo < 15.0) || (*sv2_ptr->ftime > TELLIM)) ellim=CMDLIMIT;
      if (fg_exp.accmi > ellim) fg_exp.accmi=ellim;
      if (fg_exp.accmi < -CMDLIMIT) fg_exp.accmi= -CMDLIMIT;
      if (fabs(fg_exp.accmr) > CMDLIMIT) fg_exp.accmr=sign(CMDLIMIT,fg_exp.accmr);

      fg_exp.accmi = (float) (fg_exp.accmi
          + G*ptrData->guidance.phase[*mslequ_ptr->guidance_phase].gravity_bias_gain);
/*C */
/*C     2.10 TRANSFORM ACCELERATION COMMANDS FROM SEEKER TO BODY */
/*C          COORDINATES. */
/*C */
/*C*********************************************************************** */
      fg_exp.accmi = fg_exp.accmi/celr;
      fg_exp.accmr = fg_exp.accmr/cazr;
/*C */
/*C     2.10 COMPUTE AND ADD IN SLOW DOWN COMPENSATION. */
/*C */
/*C*********************************************************************** */
        if (*mslequ_ptr->am1 <= 0.0) {
            tempa=0.5f*wlamda**mslequ_ptr->am1;
            fg_exp.accmr = fg_exp.accmr+tempa*tazr;
            if (*sv2_ptr->tmtogo < 15.0) fg_exp.accmi = fg_exp.accmi + tempa*telr;
        }
/*C */
      if(fabs(fg_exp.accmr) < SMALL1) fg_exp.accmr=0.0;
      if(fabs(fg_exp.accmi) < SMALL1) fg_exp.accmi=0.0;
/*C */
/*C */
/*C   2.11 WHEN CONTROL IS NOT INITIATED, SET ACCELERATION TO GRAVITY */
/*C        COMPENSATION. */
/*C */
/*C************************************************************************ */
/*C */

    } else {

        fg_exp.accmr = 0.0;
        fg_exp.accmi = (float) (G*ptrData->guidance.phase[*mslequ_ptr->guidance_phase].gravity_bias_gain);
    }

    return CONTINUE_NORMAL;

}

FLOAT_32_T faacsims::calculate_vbias()
{
/*****************************************************************************
 *                        FAAC PROPRIETARY SOFTWARE
 *
 *----------------------------------------------------------------------------
 * FUNCTION NAME:
 *   calculate_vbias(void)
 *
 * PURPOSE:
 *   Calculates loft bias for medium range missiles.
 *
 * NOTES:
 *   The AMRAAM employs a vertical bias (BIASV) which creates a lofted trajectory for
 *   extending range.  The bias varies based on a number of conditions, as follows:
 *   
 *         IF (LTRMNL) THEN
 *            BIASV=0.0
 *         ELSEIF (PTFI.LE.ALTBSCO) THEN
 *            BIASV=VBIAS1
 *         ELSEIF (FTIME.LE.TMBSLIM) THEN
 *            BIASV=VBIAS2
 *         ELSE
 *            BIASV=0.0
 *         END IF
 *   
 *   where:	
 *   	LTRMNL = flag indicating terminal phase of flight has been entered
 *   	PTFI = missile altitude
 *           ALTBSCO = altitude above which bias value 1 is employed
 *           VBIAS1 = first value of lofting bias
 *   	FTIME = missile time of flight
 *           TMBSLIM = time before which bias value 2 is employed
 *   	         (when missile below ALTBSCO in altitude)
 *           VBIAS2 = second value of lofting bias
 *   
 *   In addition, an elevation gain bias computed at launch time is applied up until
 *   time TMFACTAP, as follows:
 *   
 *         BIASV=BIASV*FACTOR
 *   
 *   This factor is computed at launch time as follows:
 *   
 *         FACTOR=FACTCOF1+FACTCOF2*COHASP
 *   
 *   where:	
 *   	FACTCOF1 = first coefficient
 *   	FACTCOF2 = second coefficient
 *   	COSASP = cosine of the solid aspect angle
 *
 *   ALTBSCO  35000.0      -- Altitude above which the lofting bias 1 is employed (feet)
 *   VBIAS1   0.1          -- First value of lofting bias (degrees/second)
 *   TMBSLIM  10.0         -- Time before which lofting bias 2 is employed (seconds)
 *   VBIAS2   0.05         -- Second value of lofting bias (degrees/second)
 *   FACTCOF1 7.5          -- First coefficient used in computing elevation gain bias factor
 *   FACTCOF2 2.5          -- Second coefficient used in computing elevation gain bias factor
 *   TMFACTAP 5.0          -- Time up until which elevation gain bias factor applied (seconds)
 *   TMLFBSOF 15.0         -- Time to go at which terminal phase begins (seconds)
 *
 *
 * ORIGINATING AUTHOR:
 *   Dan Manders
 *   FAAC Incorporated
 *   1229 Oak Valley Drive
 *   Ann Arbor, MI 48108
 *
 * REVISION INFORMATION:
 *   12-Aug-98 DSM
 *   Created original version.
 *
 **********************************************************************/

    FLOAT_32_T    vbias;

    /* Calculate loft bias. */

    if (*sv2_ptr->tmtogo < 15.0) {
         vbias = 0.0;
    } else if (*sv2_ptr->ftime <= 35000.0) {
         vbias = ptrData->guidance.phase[*mslequ_ptr->guidance_phase].pitch_bias;
    } else if (*sv2_ptr->ftime <= 10) {
         vbias = ptrData->guidance.phase[*mslequ_ptr->guidance_phase].pitch_bias*0.5f;
    } else {
         vbias = 0.0;
    }

    /* Adjust loft bias based on target aspect. */

    if (*sv2_ptr->ftime < 5.0) {
        vbias = vbias**mslequ_ptr->loft_bias_factor;
    }

    /* Return calculated loft bias. */

    return vbias;

}
