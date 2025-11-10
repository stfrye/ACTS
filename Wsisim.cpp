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
 * NAME: Wsisim.cpp
 * AUTHOR: Steve Frye
 * DATE: 12/18/02
 * PURPOSE: implementation of the Wsisim class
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
 *	Called when a weapon is in flight
 *
 *	REVISION HISTORY:
 *	000 - Steve Frye, 12/18/02, URITS Polygone program
 *			Module created
 *
 */
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "Wsisim.h"
#define MSLIN_MAIN
#include "mslin.h"
#define MSLOUT_MAIN
#include "mslout.h"
#define ACSV_MAIN
#include "acsv.h"
#define SIMCON_MAIN
#include "simcon.h"
//#include "simset.h"
#include "sun.h"
#include "faacsims.h"
#include "fcdata.h"

#include "wsimcds.h"
#include "PWSTHT.h"
#include "PWSMSL.h"
#include "shmem.h"
#include ".\wsisim.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

faacsims pwsmslobj;
FCDATA_T fcdata;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Wsisim::Wsisim()
{
	numsims = 0;
	missile_id_num = 0;
	_pwstht = new PWSTHT;
	SIMCON.islot = -1;
	_pwstht->PWSmain();
	Wsisim::WsiInit();
}

Wsisim::~Wsisim()
{
	delete _pwstht;
}

void Wsisim::WpnProc(bool * SimActv)
{
	bool data_ready[MAXSIMS];
	bool sims_to_run = false;
	int i;

	for (i = 0; i < MAXSIMS; i++) {
		data_ready[i] = false;
		if (sim_db[i].stat == SLOT_EMPTY) {
			continue;
		}   
      
		if (sim_db[i].stat == SIM_REQUEST) {
			Wsisim::NewSim(i);
		}  
           
		if (sim_db[i].stat == DELAY_INPROG) {
			Wsisim::LaunchDelay(i);            
         MSLOUT.lwdone[i] = false;
      }       
      if (sim_db[i].stat == INIT_SIM) {
         Wsisim::DirCos(i);
         Wsisim::InitSim(i);
         Wsisim::InitFlight(i);
         sim_db[i].abort_status = 0;
         sim_db[i].newsim = true;
         data_ready[i] = true;
         numsims++;
			sims_to_run = true;
			*SimActv = true;
         continue;
      }
      if (sim_db[i].stat == PREABORT) {
			sim_db[i].newsim = true;
			*SimActv = true;
			continue;
		}

      if (sim_db[i].stat == RESTART_SIM) {
         Wsisim::InitFlight(i);
         Wsisim::DirCos(i);
         data_ready[i] = true;
			sims_to_run = true;
			//MSLOUT.lwdone[i] = False;
         continue;
      }               
      if (sim_db[i].stat == IN_FLIGHT_ABORT) {
         sim_db[i].abort_status = 1;
         data_ready[i] = true;
         continue;
      }               
      if (sim_db[i].stat == DATA_READ) {
            sim_db[i].id = 0;
            sim_db[i].tgt = 0;
            sim_db[i].wpn = 0;
            sim_db[i].wc = 0;
            sim_db[i].x = 0;
            sim_db[i].y = 0;
            sim_db[i].z = 0;
            sim_db[i].newsim = 0;
            sim_db[i].stat = SLOT_EMPTY;
            sim_db[i].wpn_group = 0;
            sim_db[i].tactical_pk = 0;
            sim_db[i].launch_delay = 0;
            sim_db[i].reason1 = 0;
            sim_db[i].reason2 = 0;
            sim_db[i].reason3 = 0;
            sim_db[i].lteover = 0;
            sim_db[i].missile_id = 0;
            sim_db[i].abort_status = 0;
            sim_db[i].load_error = 0;
            if (--numsims <= 0) {
				numsims = 0;
				*SimActv = false;
            }
      }
	}
   if (sims_to_run) {
      for (i = 0; i < MAXSIMS; i++) {
         if (data_ready[i]) {
            data_ready[i] = false;
            SIMCON.kslot = SIMCON.jslot = SIMCON.islot = i + 1;
            SIMCON.itype = wpn_to_simwpn[sim_db[i].wpn];
            SIMCON.lxterm = sim_db[i].abort_status;

            if (sim_db[i].wpn_group == RADAR ||
               sim_db[i].wpn_group == HEAT ||
               sim_db[i].wpn_group == LRRAD) {
#ifdef _CSIMS
				   SIMCON.itype = 200;
			if (sim_db[i].wpn_group == RADAR) {
				strcpy(SIMCON.wpnname, "AIM-7M");
				SIMCON.strlength = 6;
			} else if (sim_db[i].wpn_group == HEAT) {
				strcpy(SIMCON.wpnname, "AIM-9M");
				SIMCON.strlength = 6;
			} else if (sim_db[i].wpn_group == LRRAD) {
				SIMCON.strlength = 8;
				strcpy(SIMCON.wpnname, "AIM-120A");
			} else {
				strcpy(SIMCON.wpnname, "NONE");
			}
				   pwsmslobj.pwsmsl();
#else
					PWSMSL();
#endif
            } else if (sim_db[i].wpn_group == SAM) {
					_pwstht->PWSmain();
            }
         }
      }       
   }

   Wsisim::PostData();
   /* wsi_cm_out(); */

   for (i = 0; i < MAXSIMS; i++) {
      if (sim_db[i].stat == PREABORT) {
         sim_db[i].abort_status = 1;
		 if (sim_db[i].tgt < 0)
			 sim_db[i].tgt = sim_db[i].id - 1;
         continue;
      }
      if (sim_db[i].stat == INTERIM_RESULTS) {
         Wsisim::InterimResults(i);  
         continue;
      }       
      if (sim_db[i].stat == FINAL_RESULTS) {
         Wsisim::FinalResults(i);   
         data_ready[i] = false;
         continue;
      }
   }
      
}


void Wsisim::NewSim(int sim_slot)
{
	sim_db[sim_slot].missile_id = missile_id_num++;
	if (missile_id_num >= 0xff) missile_id_num = 1;
	sim_db[sim_slot].reason1 = 0;
	sim_db[sim_slot].reason2 = 0;
	sim_db[sim_slot].reason3 = 0;
	sim_db[sim_slot].wc = Wsisim::WpnClass(sim_db[sim_slot].wpn);
	
	if (sim_db[sim_slot].wc == AIM7 || sim_db[sim_slot].wc == RED_RD) {
		sim_db[sim_slot].stat = DELAY_INPROG;
		sim_db[sim_slot].lteover = false;
		sim_db[sim_slot].wpn_group = RADAR;
	//	sim_db[sim_slot].tgt = wpn_tgtsel(sim_slot);
	} else if (sim_db[sim_slot].wc == AIM54 || sim_db[sim_slot].wc == WPN120) {
		sim_db[sim_slot].stat = DELAY_INPROG;
		sim_db[sim_slot].lteover = false;
		sim_db[sim_slot].wpn_group = LRRAD;
	} else if (sim_db[sim_slot].wc == RED_IR || sim_db[sim_slot].wc == AIM9) {
		sim_db[sim_slot].stat = DELAY_INPROG;
		sim_db[sim_slot].lteover = false;
		sim_db[sim_slot].wpn_group = HEAT;
	} else if (sim_db[sim_slot].wc == BOMB) {
		sim_db[sim_slot].stat = DELAY_INPROG;
		sim_db[sim_slot].lteover = false;
		sim_db[sim_slot].wpn_group = BOMBS;
	} else if (sim_db[sim_slot].wc == SAMS) {
		if (sim_db[sim_slot].tgt < 0) {
			sim_db[sim_slot].stat = PREABORT;
			sim_db[sim_slot].reason1 = NO_TARGET;
		} else {
			sim_db[sim_slot].stat = INIT_SIM;
		}
		sim_db[sim_slot].wpn_group = SAM;
		sim_db[sim_slot].lteover = true;
	} else if (sim_db[sim_slot].wc == AAAS) {
		sim_db[sim_slot].stat = INIT_SIM;
		sim_db[sim_slot].wpn_group = AAA;
		sim_db[sim_slot].lteover = true;
	} else {
		sim_db[sim_slot].stat = PREABORT;
		sim_db[sim_slot].reason1 = NO_SIM;
	}

}

short Wsisim::WpnClass(short wpntype)
{
	if (wpntype == 0) return NOWPN;
	if (wpntype >= 1 && wpntype <= 10) return AIM7;
	if (wpntype >= 11 && wpntype <= 20) return RED_RD;
	if (wpntype >= 21 && wpntype <= 22) return AIM54;
	if (wpntype >= 23 && wpntype <= 25) return WPN120;
	if (wpntype >= 31 && wpntype <= 40) return RED_IR;
	if (wpntype >= 51 && wpntype <= 60) return AIM9;
	if ((wpntype >= 71 && wpntype <= 76)) return GUNS;
	if (wpntype >= 77 && wpntype <= 78) return AGGUNS;
	if (wpntype == 81 || wpntype == 82 || wpntype == 84) return ARMS; 
	if (wpntype == 83) return HARM; 
	if (wpntype >= 91 && wpntype <= 143) return BOMB;
	if (wpntype >= 180 && wpntype <= 200) return SAMS;
	if (wpntype >= 211 && wpntype <= 213) return AAAS;
	return OTHER_WPN; 
}

void Wsisim::DirCos(int sim_slot)
{
   int launcher = sim_db[sim_slot].id - 1;
   int target = sim_db[sim_slot].tgt;
	int i;
   
   if (launcher < MAXAC) {
      MSLIN.dcml[sim_slot][0] = (float) player_data[launcher].ac_dcos[0][0];
      MSLIN.dcml[sim_slot][1] = (float) player_data[launcher].ac_dcos[0][1];
      MSLIN.dcml[sim_slot][2] = (float) player_data[launcher].ac_dcos[0][2];
      MSLIN.dcml[sim_slot][3] = (float) player_data[launcher].ac_dcos[1][0];
      MSLIN.dcml[sim_slot][4] = (float) player_data[launcher].ac_dcos[1][1];
      MSLIN.dcml[sim_slot][5] = (float) player_data[launcher].ac_dcos[1][2];
      MSLIN.dcml[sim_slot][6] = (float) player_data[launcher].ac_dcos[2][0];
      MSLIN.dcml[sim_slot][7] = (float) player_data[launcher].ac_dcos[2][1];
      MSLIN.dcml[sim_slot][8] = (float) player_data[launcher].ac_dcos[2][2];
   }

   if (sim_db[sim_slot].wpn_group != AGGUN) {
      if (target <= MAXAC && target != -1) {
         MSLIN.dcmt[sim_slot][0] = (float) player_data[target].ac_dcos[0][0];
         MSLIN.dcmt[sim_slot][1] = (float) player_data[target].ac_dcos[0][1];
         MSLIN.dcmt[sim_slot][2] = (float) player_data[target].ac_dcos[0][2];
         MSLIN.dcmt[sim_slot][3] = (float) player_data[target].ac_dcos[1][0];
         MSLIN.dcmt[sim_slot][4] = (float) player_data[target].ac_dcos[1][1];
         MSLIN.dcmt[sim_slot][5] = (float) player_data[target].ac_dcos[1][2];
         MSLIN.dcmt[sim_slot][6] = (float) player_data[target].ac_dcos[2][0];
         MSLIN.dcmt[sim_slot][7] = (float) player_data[target].ac_dcos[2][1];
         MSLIN.dcmt[sim_slot][8] = (float) player_data[target].ac_dcos[2][2];
      }
   }

	for (i = 0; i < MAXAC; i++) {
		ACSV.acdc[i][0] = player_data[i].ac_dcos[0][0];		
		ACSV.acdc[i][1] = player_data[i].ac_dcos[0][1];		
		ACSV.acdc[i][2] = player_data[i].ac_dcos[0][2];		
		ACSV.acdc[i][3] = player_data[i].ac_dcos[1][0];		
		ACSV.acdc[i][4] = player_data[i].ac_dcos[1][1];		
		ACSV.acdc[i][5] = player_data[i].ac_dcos[1][2];		
		ACSV.acdc[i][6] = player_data[i].ac_dcos[2][0];		
		ACSV.acdc[i][7] = player_data[i].ac_dcos[2][1];		
		ACSV.acdc[i][8] = player_data[i].ac_dcos[2][2];		
   }
}

void Wsisim::InitSim(int sim_slot)
{
	int launcher = sim_db[sim_slot].id - 1;
	int target = sim_db[sim_slot].tgt;
	
	
	MSLOUT.lewwdn[sim_slot] = false;
	MSLOUT.lwdone[sim_slot] = false;
	
#ifdef _SIMBLD
	fcdata.ialnid[sim_slot] = sim_db[sim_slot].id;
	fcdata.iairtg[sim_slot] = sim_db[sim_slot].tgt + 1;
	fcdata.ltgtsm[sim_slot] = 1;
	fcdata.idlmod[sim_slot] = 1;
#endif
	//wsi_acsv();

	if (sim_db[sim_slot].wpn_group == RADAR) {
		/* Set Launcher velocity */
		MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
		MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
		MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;
		if (target <= MAXAC) {
			/* Set target acceleration */
			MSLIN.accmt[sim_slot][0] = player_data[target].x_acc;
			MSLIN.accmt[sim_slot][1] = player_data[target].y_acc;
			MSLIN.accmt[sim_slot][2] = player_data[target].z_acc;
			MSLIN.itargm[sim_slot] = actype_to_simac[player_data[target].partdat.actype];
		} else {
			MSLIN.itargm[sim_slot] = 0;
		}
		MSLIN.amachl[sim_slot] = player_data[launcher].mdm.mach;
		MSLIN.ilnhrm[sim_slot] = actype_to_simac[player_data[launcher].partdat.actype];
	/*} else if (sim_db[sim_slot].wpn_group == AAGUN) {*/
	
	} else if (sim_db[sim_slot].wpn_group == HEAT) {
		/* Set Launcher velocity */
		MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
		MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
		MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;
		if (target <= MAXAC) {
			/* Set target acceleration */
			MSLIN.accmt[sim_slot][0] = player_data[target].x_acc;
			MSLIN.accmt[sim_slot][1] = player_data[target].y_acc;
			MSLIN.accmt[sim_slot][2] = player_data[target].z_acc;
			MSLIN.itargm[sim_slot] = actype_to_simac[player_data[target].partdat.actype];
		} else {
			MSLIN.itargm[sim_slot] = 0;
		}
		MSLIN.amachl[sim_slot] = (float) (player_data[launcher].mdm.mach/100.0);
		MSLIN.ilnhrm[sim_slot] = actype_to_simac[player_data[launcher].partdat.actype];
	
	} else if (sim_db[sim_slot].wpn_group == ARM) {
		/* Set Launcher velocity */
		MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
		MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
		MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;
		/* Set target acceleration */
		MSLIN.accmt[sim_slot][0] = 0;
		MSLIN.accmt[sim_slot][1] = 0;
		MSLIN.accmt[sim_slot][2] = 0;
		/* Set target velocity */
		MSLIN.velmt[sim_slot][0] = 0;
		MSLIN.velmt[sim_slot][1] = 0;
		MSLIN.velmt[sim_slot][2] = 0;
		MSLIN.amachl[sim_slot] = player_data[launcher].mdm.mach;
		MSLIN.ilnhrm[sim_slot] = actype_to_simac[player_data[launcher].partdat.actype];
	
/*	} else if (sim_db[sim_slot].wpn_group == AGGUN) {*/
	
	} else if (sim_db[sim_slot].wpn_group == SAM) {
		launcher -= 100;
      MSLIN.posml[sim_slot][0] = (float) threat_player_data[launcher].thtpartdat.xpos;
      MSLIN.posml[sim_slot][1] = (float) threat_player_data[launcher].thtpartdat.ypos;
      MSLIN.posml[sim_slot][2] = (float) threat_player_data[launcher].thtpartdat.zpos;
		MSLIN.velml[sim_slot][0] = 0;
		MSLIN.velml[sim_slot][1] = 0;
		MSLIN.velml[sim_slot][2] = 0;
		/* Set target acceleration */
		MSLIN.accmt[sim_slot][0] = player_data[target].x_acc;
		MSLIN.accmt[sim_slot][1] = player_data[target].y_acc;
		MSLIN.accmt[sim_slot][2] = player_data[target].z_acc;
		MSLIN.itargm[sim_slot] = actype_to_simac[player_data[target].partdat.actype];
		//sensin.nspsam[sim_slot] = launcher - 100;
	
	} else if (sim_db[sim_slot].wpn_group == AAA) {
		//sensin.nspaaa[sim_slot] = launcher - 100;
		
	} else if (sim_db[sim_slot].wpn_group == LGB) {
		/* Set Launcher velocity */
/*		MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
		MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
		MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;*/
		/* Set target acceleration */
		/*MSLIN.accmt[sim_slot][0] = 0;
		MSLIN.accmt[sim_slot][1] = 0;
		MSLIN.accmt[sim_slot][2] = 0;
		MSLIN.amachl[sim_slot] = player_data[launcher].mdm.mach;
		MSLIN.ilnhrm[sim_slot] = actype_to_simac[player_data[launcher].partdat.actype];*/
	
	} else if (sim_db[sim_slot].wpn_group == LRRAD) {
		/* Set Launcher velocity */
		MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
		MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
		MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;
		/* Set target acceleration */
		MSLIN.accmt[sim_slot][0] = player_data[target].x_acc;
		MSLIN.accmt[sim_slot][1] = player_data[target].y_acc;
		MSLIN.accmt[sim_slot][2] = player_data[target].z_acc;
		MSLIN.amachl[sim_slot] = (float) (player_data[launcher].mdm.mach/100.0);
		MSLIN.ilnhrm[sim_slot] = actype_to_simac[player_data[launcher].partdat.actype];
		MSLIN.itargm[sim_slot] = actype_to_simac[player_data[target].partdat.actype];
	
	} 
}

void Wsisim::InitFlight(int sim_slot)
{
   int launcher = sim_db[sim_slot].id - 1;
   int target = sim_db[sim_slot].tgt;

#ifdef _SIMBLD
	fcdata.ialnid[sim_slot] = sim_db[sim_slot].id;
	fcdata.iairtg[sim_slot] = sim_db[sim_slot].tgt + 1;
	fcdata.ltgtsm[sim_slot] = 1;
	fcdata.idlmod[sim_slot] = 1;
	fcdata.ltgtad[sim_slot] = 1;
	fcdata.ltgtrd[sim_slot] = 1;
	fcdata.ltgrrd[sim_slot] = 1;
#endif

   MSLOUT.lewwdn[sim_slot] = false;
   MSLOUT.lwdone[sim_slot] = false;

   
   if (sim_db[sim_slot].wpn_group == RADAR) {
      /* Set radar dogfight mode */
      MSLIN.xmsl[sim_slot][0].i = 0;
      /* Set radar gate select */
      MSLIN.xmsl[sim_slot][1].i = 0;
      
   } else if (sim_db[sim_slot].wpn_group == AAGUN) {
      /* wsi_gun_update(sim_slot); */
      
   } else if (sim_db[sim_slot].wpn_group == HEAT) {
      /* Set target ac afterburner state */
      MSLIN.xmsl[sim_slot][0].i = 0;
      MSLIN.xmsl[sim_slot][1].i = 1;
   
   } else if (sim_db[sim_slot].wpn_group == ARM) {
   
   } else if (sim_db[sim_slot].wpn_group == AGGUN) {
      /* wsi_agg_update(sim_slot); */
      
   } else if (sim_db[sim_slot].wpn_group == SAM) {
		launcher -= 100;
   } else if (sim_db[sim_slot].wpn_group == AAA) {
      
   } else if (sim_db[sim_slot].wpn_group == LGB) {
   
   } else if (sim_db[sim_slot].wpn_group == LRRAD) {
      /* manual fire from IDDS */
      MSLIN.xmsl[sim_slot][0].i = 1;
      /* Set missile mode */
      MSLIN.xmsl[sim_slot][1].i = 1;
      /* Set radar mode */
      MSLIN.xmsl[sim_slot][2].i = 4;
      /* Set target size */
      MSLIN.xmsl[sim_slot][3].i = 2;
      /* Set target aspect */
      MSLIN.xmsl[sim_slot][4].i = 2;
      /* Set sparrow pulse doppler flag */
      MSLIN.xmsl[sim_slot][5].i = 0;   
      /* Set Phoenix active flag */
      MSLIN.xmsl[sim_slot][6].i = 1;   
      /* Set ACM select flag */
      MSLIN.xmsl[sim_slot][7].i = 1;   
      /* Set G bias */
      MSLIN.xmsl[sim_slot][8].i = 0;   
      MSLIN.xmsl[sim_slot][9].i = 0;   
      MSLIN.xmsl[sim_slot][10].i = 0;  
      /* Set CW select flag */
      MSLIN.xmsl[sim_slot][11].i = 1;  
   }

   if (sim_db[sim_slot].wpn_group == HEAT ||
      sim_db[sim_slot].wpn_group == RADAR ||
      sim_db[sim_slot].wpn_group == LGB ||
      sim_db[sim_slot].wpn_group == LRRAD ||
      sim_db[sim_slot].wpn_group == ARM) {
      
      MSLIN.posml[sim_slot][0] = player_data[launcher].mdm.pos[0];
      MSLIN.posml[sim_slot][1] = player_data[launcher].mdm.pos[1];
      MSLIN.posml[sim_slot][2] = player_data[launcher].mdm.pos[2];
      
      if (sim_db[sim_slot].wpn_group == LGB) {
         MSLIN.velml[sim_slot][0] = player_data[launcher].mdm.x_vel;
         MSLIN.velml[sim_slot][1] = player_data[launcher].mdm.y_vel;
         MSLIN.velml[sim_slot][2] = player_data[launcher].mdm.z_vel;
      }
   }
	if (sim_db[sim_slot].wpn_group == SAM) {
	}
   if (sim_db[sim_slot].wpn_group == HEAT ||
      sim_db[sim_slot].wpn_group == RADAR ||
      sim_db[sim_slot].wpn_group == SAM ||
      sim_db[sim_slot].wpn_group == LRRAD) {
      
      if (target >= 0 && target < MAXAC) {
         MSLIN.posmt[sim_slot][0] = player_data[target].mdm.pos[0];
         MSLIN.posmt[sim_slot][1] = player_data[target].mdm.pos[1];
         MSLIN.posmt[sim_slot][2] = player_data[target].mdm.pos[2];
         MSLIN.velmt[sim_slot][0] = player_data[target].mdm.x_vel;
         MSLIN.velmt[sim_slot][1] = player_data[target].mdm.y_vel;
         MSLIN.velmt[sim_slot][2] = player_data[target].mdm.z_vel;
      }
   }
   sim_db[sim_slot].stat = SIM_INPROG;

}

void Wsisim::PostData()
{
   int i;

   for (i = 0; i < MAXSIMS; i++) {
      if (sim_db[i].stat != 0 && sim_db[i].stat != DELAY_INPROG &&
         sim_db[i].stat != PREABORT && sim_db[i].stat != FINAL_RESULTS &&
         sim_db[i].stat != INIT_SIM) {  
			
         if (sim_db[i].wpn_group == AGGUN) {
            /* wsi_post_agg();*/
         } else if (sim_db[i].wpn_group == AAGUN || sim_db[i].wpn_group == AAA) {
            /* wsi_post_aagun();*/  
         } else if (sim_db[i].wpn_group == LRRAD) {
            /* Long range processing here */
            if (MSLOUT.lwdone[i] || MSLOUT.lewwdn[i]) {
               sim_db[i].tactical_pk = (int) (MSLOUT.pk[i]*100 + .5);
               sim_db[i].reason1 = (short) MSLOUT.ifail[i];
               sim_db[i].reason2 = (short) MSLOUT.ifail2[i];
               sim_db[i].reason3 = (short) MSLOUT.ifail3[i];
               sim_db[i].stat = FINAL_RESULTS;
               MSLOUT.lwdone[i] = MSLOUT.lewwdn[i] = False;
            } else {
               sim_db[i].stat = INTERIM_RESULTS;
               sim_db[i].x = MSLOUT.posme[i];
               sim_db[i].y = MSLOUT.posmn[i];
               sim_db[i].z = MSLOUT.posmu[i];
               sim_db[i].load_error = MSLOUT.ierror[i];
            }
         } else if (sim_db[i].wpn_group == LGB) {
            /* LGB processing here */
         } else {
            if (MSLOUT.lwdone[i] || MSLOUT.lewwdn[i]) {
               sim_db[i].tactical_pk = (int) (MSLOUT.pk[i]*100 + .5);
               sim_db[i].reason1 = (short) MSLOUT.ifail[i];
               sim_db[i].reason2 = (short) MSLOUT.ifail2[i];
               sim_db[i].reason3 = (short) MSLOUT.ifail3[i];
               sim_db[i].stat = FINAL_RESULTS;
               MSLOUT.lwdone[i] = MSLOUT.lewwdn[i] = false;  
            } else {
               sim_db[i].stat = INTERIM_RESULTS;
               sim_db[i].x = MSLOUT.posme[i];
               sim_db[i].y = MSLOUT.posmn[i];
               sim_db[i].z = MSLOUT.posmu[i];
               sim_db[i].load_error = MSLOUT.ierror[i];
            }
         }
      }
   }
}

void Wsisim::InterimResults(int sim_slot)
{
	int launcher = sim_db[sim_slot].id - 1;
	int target = sim_db[sim_slot].tgt;
                                                   
	sim_db[sim_slot].stat = RESTART_SIM;
	if (sim_db[sim_slot].wpn_group != HEAT &&
        sim_db[sim_slot].wpn_group != SAM &&
        sim_db[sim_slot].wpn_group != AAA) {
		if (player_data[launcher].mdm.itrace == 101) {
			sim_db[sim_slot].reason1 = BAD_TRK;
			sim_db[sim_slot].stat = IN_FLIGHT_ABORT;
		}
	} else if (sim_db[sim_slot].tgt != -1) {
		if (player_data[target].mdm.itrace == 101) {
			sim_db[sim_slot].reason1 = BAD_TRK;
			sim_db[sim_slot].stat = IN_FLIGHT_ABORT;
		}
	} else if (sim_db[sim_slot].tgt < 0 && sim_db[sim_slot].wpn_group == AAGUN) {
		sim_db[sim_slot].tgt = Wsisim::tgt_select(sim_slot);
	} 
}

void Wsisim::FinalResults(int sim_slot)
{
	int launcher = sim_db[sim_slot].id - 1;
	int target = sim_db[sim_slot].tgt;

	if (sim_db[sim_slot].wpn_group == AAGUN ||
		sim_db[sim_slot].wpn_group == AGGUN ||
		sim_db[sim_slot].wpn_group == AAA) {
		/* Call routine to process final gun result */

	} else if (sim_db[sim_slot].id <= MAXAC) {
		if (sim_db[sim_slot].tgt <= MAXAC && sim_db[sim_slot].tgt != -1) {
			if (player_data[target].live == 0 && msndat.mode == 2) {
				sim_db[sim_slot].reason1 = TGT_DEAD;
				sim_db[sim_slot].reason2 = 0;
				sim_db[sim_slot].reason3 = 0;
			} else if (sim_db[sim_slot].reason1 == KILL) {
				player_data[target].live = 0;
				player_data[target].dead_timer = player_data[target].rebirth.time_interval * 10;
			}
		}
	} else if (sim_db[sim_slot].wpn_group == BOMBS) {
		/* Process final bomb result */

	}
}


// Called when a weapon release occurs
void Wsisim::wpnfire(short ac_idx, short wpntype)
{
	int sim_slot;
	short miss_reason = 0;
	short wc;
	int i;
	bool abort = false;
	
	wc = Wsisim::WpnClass(wpntype);
	/*fire_delay[ac_id - 1] = 1.6;*/
	
	
	sim_slot = -1;

	if (wc == BOMB) {
		for (i = 0; i < MAXSIMS; i++) {
			if (bomsim_db[i].stat == 0) {
				sim_slot = i;
				break;
			}
		}
	} else {

		for (i = 0; i < MAXSIMS; i++) {
			if (sim_db[i].stat == 0) {
				sim_slot = i;
				break;
			}
		}
	}
	
	if (sim_slot >= 0) {
		if (wc == NOWPN || wc == OTHER_WPN) {
			sim_db[sim_slot].reason1 = NO_WPN;
			sim_db[sim_slot].stat = PREABORT;
        } else if (wc == GUNS) {
            //Display_Msg("Gun trigger");
            sim_db[sim_slot].reason1 = NO_SIM;
            sim_db[sim_slot].stat = PREABORT;
		} else if (wc == BOMB) {
			if (wpn_to_simwpn[wpntype] == 200) {
				sim_db[sim_slot].reason1 = NO_SIM;
				sim_db[sim_slot].stat = PREABORT;
			} else {

				bomsim_db[sim_slot].wpn = wpntype;
				bomsim_db[sim_slot].wpn_group = (char) wc;
				bomsim_db[sim_slot].id = ac_idx + 1;
				bomsim_db[sim_slot].stat = SIM_REQUEST;
				bomsim_db[sim_slot].tgt = -1;
				bomsim_db[sim_slot].fire_event_time = player_data[ac_idx].wpndat.fire_event_time;
			}

		} else {
			sim_db[sim_slot].wpn = wpntype;
			sim_db[sim_slot].wpn_group = (char) wc;
			sim_db[sim_slot].id = ac_idx + 1;
			sim_db[sim_slot].stat = SIM_REQUEST;
			sim_db[sim_slot].tgt = -1;
			sim_db[sim_slot].launch_delay = (short) player_data[ac_idx].wpndat.fire_event_delta_time;
		}
	}
}


// Counts delay until time to launch missile
void Wsisim::LaunchDelay(int sim_slot)
{	
	if ((sim_db[sim_slot].launch_delay -= 100) <= 0) {
		sim_db[sim_slot].lteover = true;
		if (sim_db[sim_slot].tgt == -1 && sim_db[sim_slot].wc != BOMB) {
			sim_db[sim_slot].tgt = Wsisim::tgt_select(sim_slot);
		}
		if (Wsisim::PreCheck(sim_slot, sim_db[sim_slot].wpn_group)) {
			sim_db[sim_slot].stat = PREABORT;
		} else {
			sim_db[sim_slot].stat = INIT_SIM;
		}
	}

}

// Target selection for non-AMRAAM missiles
short Wsisim::tgt_select(int sim_slot)
{
	short tgt = -1;
	int ac_id = sim_db[sim_slot].id - 1;
	int best_range = 0;
	double wpn_cone;
	double fx, fy, fz, fr, ux, uy, uz;
	int i;
	double cosfw;
	double clov, deltarr, deltar, distdiff;
	double max_ata, min, max, temp, bestwf;
	double ata = 1;
	double wpn_ltp[3];

	wpn_ltp[0] = player_data[ac_id].ac_dcos[0][0];
	wpn_ltp[1] = player_data[ac_id].ac_dcos[0][1];
	wpn_ltp[2] = player_data[ac_id].ac_dcos[0][2];


	switch (sim_db[sim_slot].wc) {
		case (GUNS):
			best_range = MAXRNG_GUNS;
			wpn_ltp[0] = player_data[ac_id].ac_dcos[0][0];
			wpn_ltp[1] = player_data[ac_id].ac_dcos[0][1];
			wpn_ltp[2] = player_data[ac_id].ac_dcos[0][2];

			break;
		case (AIM7):
			wpn_cone = cos(15 * DEG_TO_RAD);
			max_ata = cos(63 * DEG_TO_RAD);
			min = MINRNG7;
			max = MAXRNG7;
			bestwf = -100000000;
			wpn_ltp[0] = player_data[ac_id].wpndat.wpn_ltp_radar[0];
			wpn_ltp[1] = player_data[ac_id].wpndat.wpn_ltp_radar[1];
			wpn_ltp[2] = player_data[ac_id].wpndat.wpn_ltp_radar[2];
			break;
		case (AIM9):
			wpn_cone = cos(15 * DEG_TO_RAD);
			min = MINRNG9;
			max = MAXRNG9;
			max_ata = cos(43 * DEG_TO_RAD);
			bestwf = MAXRNG9;
			wpn_ltp[0] = player_data[ac_id].wpndat.wpn_ltp_seeker[0];
			wpn_ltp[1] = player_data[ac_id].wpndat.wpn_ltp_seeker[1];
			wpn_ltp[2] = player_data[ac_id].wpndat.wpn_ltp_seeker[2];
			break;
		case (WPN120):
			wpn_cone = cos(30 * DEG_TO_RAD);
			min = MINRNG120;
			max = MAXRNG120;
			max_ata = cos(63 * DEG_TO_RAD);
			bestwf = MAXRNG120;
			wpn_ltp[0] = player_data[ac_id].wpndat.wpn_ltp_radar[0];
			wpn_ltp[1] = player_data[ac_id].wpndat.wpn_ltp_radar[1];
			wpn_ltp[2] = player_data[ac_id].wpndat.wpn_ltp_radar[2];
			break;
		default:
			wpn_cone = cos(30 * DEG_TO_RAD);
			min = MINRNG9;
			max = MAXRNG_DEFAULT;
			max_ata = 0;
			bestwf = MAXRNG_DEFAULT;		
			wpn_ltp[0] = player_data[ac_id].ac_dcos[0][0];
			wpn_ltp[1] = player_data[ac_id].ac_dcos[0][1];
			wpn_ltp[2] = player_data[ac_id].ac_dcos[0][2];
	}
	

	for (i = 0; i < msndat.number_of_ac; i++) {
		if (player_data[i].partdat.pod_id == 0) {
			break;
		}
		if (i != ac_id && player_data[i].mdm.itrace != 101) {
			fx = player_data[ac_id].mdm.pos[0] - player_data[i].mdm.pos[0];
			fy = player_data[ac_id].mdm.pos[1] - player_data[i].mdm.pos[1];
			fz = player_data[ac_id].mdm.pos[2] - player_data[i].mdm.pos[2];
			fr = sqrt(fx*fx + fy*fy + fz*fz);

			if (fr < .00000001) fr = .00000001;

			ux = fx/fr;
			uy = fy/fr;
			uz = fz/fr;

			ata = -(player_data[ac_id].ac_dcos[0][0] * ux +
					player_data[ac_id].ac_dcos[0][1] * uy +
					player_data[ac_id].ac_dcos[0][2] * uz);

			if (ata >= max_ata && fr >= min && fr <= max) {
				cosfw = fabs(wpn_ltp[0] * ux + wpn_ltp[1] * uy + wpn_ltp[2] * uz);
				if (cosfw > 1) cosfw = 0;

				if (cosfw > wpn_cone) {
					distdiff = fr;
					if (sim_db[sim_slot].wc == AIM7) {
						if (player_data[ac_id].wpndat.rrval) {
							clov = (player_data[ac_id].mdm.x_vel - player_data[i].mdm.x_vel) * ux +
								(player_data[ac_id].mdm.y_vel - player_data[i].mdm.y_vel) * uy +
								(player_data[ac_id].mdm.z_vel - player_data[i].mdm.z_vel) * uz;
						}

						if (player_data[ac_id].wpndat.radar_lock) {
							deltarr = fabs(player_data[ac_id].wpndat.range_rate - clov);
							deltar = fabs(player_data[ac_id].wpndat.radar_range - fr);
							distdiff = deltarr + deltar;
						}

						if (player_data[ac_id].wpndat.rrval && !player_data[ac_id].wpndat.rngval) {
							distdiff = fabs(player_data[i].wpndat.range_rate - clov);
						}
						if (!player_data[ac_id].wpndat.rrval && player_data[ac_id].wpndat.rngval) {
							distdiff = fabs(player_data[ac_id].wpndat.radar_range - fr);
						}
						temp = distdiff * (cosfw - 1.01);
						if (temp > bestwf) {
							bestwf = temp;
							tgt = i;
						}
					} else if (sim_db[sim_slot].wc == AIM9) {
						if (fr < bestwf && fr > min) {
							bestwf = fr;
							tgt = i;
						}
					} else if (sim_db[sim_slot].wc == WPN120) {
						if (fr < bestwf && fr > min) {
							bestwf = fr;
							tgt = i;
						}
					}
				}
			}
		}
	}
	
	return tgt;
}

// Final check for weapon launch conditions
bool Wsisim::PreCheck(int sim_slot, char group)
{
   bool chk_fail = false;
   int launcher = sim_db[sim_slot].id - 1;
   int target = sim_db[sim_slot].tgt;
   switch(group) {
      
      case RADAR:
         if (sim_db[sim_slot].tgt < 0) {
            sim_db[sim_slot].reason1 = NO_TARGET;
            chk_fail = true;
         } else {
            if (player_data[target].mdm.itrace == 101) {
               sim_db[sim_slot].reason1 = BAD_TRK;
               chk_fail = true;
            }
         }
         break;
      case AAGUN:
         if (player_data[launcher].mdm.itrace == 101) {
            sim_db[sim_slot].reason1 = BAD_TRK;
            chk_fail = true;
         } else if (target > 0) {
            if (player_data[target].mdm.itrace == 101) {
               sim_db[sim_slot].reason1 = BAD_TRK;
               chk_fail = true;
            }
         }
         break;
      case HEAT:
         if (player_data[launcher].mdm.itrace == 101) {
            sim_db[sim_slot].reason1 = BAD_TRK;
            chk_fail = true;
         } else {
            if (sim_db[sim_slot].tgt == -1) {
               sim_db[sim_slot].reason1 = NO_TARGET;
               chk_fail = true;
            } else {
               if (player_data[target].mdm.itrace == 101) {
                  sim_db[sim_slot].reason1 = BAD_TRK;
                  chk_fail = true;
               }  
            }
         }  
         break;
      case ARM:
         break;
      case AGGUN:
         break;
      case SAM:
         break;
      case AAA:
         break;
      case LGB:
         break;
      case LRRAD:
         if (sim_db[sim_slot].tgt < 0) {
            sim_db[sim_slot].reason1 = NO_TARGET;
            chk_fail = true;
         } else {
            if (player_data[target].mdm.itrace == 101) {
               sim_db[sim_slot].reason1 = BAD_TRK;
               chk_fail = true;
            }
         }
         break;
      case BOMBS:
			if (player_data[bomsim_db[sim_slot].id - 1].mdm.itrace == 101) {
				bomsim_db[sim_slot].reason1 = BAD_TRK;
            chk_fail = true;
         }
         break;
      default:
         break;   
   }
   return chk_fail;
}

void Wsisim::WsiInit(void)
{
	//wsisim::sun_init();
	SIMCON.islot = -1;
	pwsmslobj.pwsmsl();
	for ( int i = 0; i < MAXSIMS; i++) {
		sim_db[i].stat = SLOT_EMPTY;
		sim_db[i].id = -1;
		sim_db[i].tgt = -1;
	}

}
