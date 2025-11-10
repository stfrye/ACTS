// PWSTHT.cpp: implementation of the PWSTHT class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "PWSTHT.h"
#include "MSLIN.h"
#include "SIMCON.h"
#include "ACSV.h"
#include "MSLOUT.h"
#include "wsimcds.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

PWSTHT::PWSTHT()
{

}

PWSTHT::~PWSTHT()
{

}

void PWSTHT::PWSmain()
{
	bool errreset;
	errreset = PWSinit();
	if (!errreset) {
		errreset = PWSerrorchk();
		if (!errreset) {
			msltyp = (short) SIMCON.itype;

			islot = SIMCON.islot - 1;
			MSLOUT.ierror[islot] = 0;

			if (simdat[islot].inflight) {
				errreset = PWSguidemsl();
			} else {
				errreset = PWSinitmsl();
			}
		}
	}
	if (errreset) {
		PWSreset();
	}
}

bool PWSTHT::PWSinit()
{
	if (SIMCON.islot <= 0) {

		for (int i = 0; i < MXISLT; i++ ) {
			MSLOUT.lwdone[i] = true;
			MSLOUT.lewwdn[i] = false;
			MSLOUT.ldrcos[i] = true;
			simdat[i].inflight = false;
		}
	}
	return false;
}

bool PWSTHT::PWSerrorchk()
{
	bool isError;

	isError = false;
	if (SIMCON.islot > MXISLT) {        
		MSLOUT.ierror[MXIERR - 1] = 3;     /* Changed for 0 based arrays SGF*/
		isError = true;
	} else {

		islot = SIMCON.islot - 1;

		if (SIMCON.itype >= 201 || SIMCON.itype <= 100) {
			MSLOUT.ierror[islot] = 2;
			isError = true;
		}

		if (SIMCON.lxterm) {
			MSLOUT.ierror[islot] = 5;
			isError = true;
		}
	}
	return isError;
}

bool PWSTHT::PWSinitmsl()
{
	bool isError = false;
	int ttype;

	simdat[islot].vtf1 = MSLIN.velmt[islot][1];
	simdat[islot].vtfr = MSLIN.velmt[islot][0];
	simdat[islot].vtfi = MSLIN.velmt[islot][2];
	simdat[islot].mslpos[0] = MSLIN.posml[islot][0];
	simdat[islot].mslpos[1] = MSLIN.posml[islot][1];
	simdat[islot].mslpos[2] = MSLIN.posml[islot][2];
	simdat[islot].tgtpos[0] = MSLIN.posmt[islot][0];
	simdat[islot].tgtpos[1] = MSLIN.posmt[islot][1];
	simdat[islot].tgtpos[2] = MSLIN.posmt[islot][2];
	MSLOUT.posme[islot] = simdat[islot].mslpos[0];
	MSLOUT.posmn[islot] = simdat[islot].mslpos[1];
	MSLOUT.posmu[islot] = simdat[islot].mslpos[2];
	MSLOUT.dmiss[islot] = 999999.0f;
	MSLOUT.distme[islot] = 999999.0f;
	MSLOUT.distmn[islot] = 999999.0f;
	MSLOUT.distmu[islot] = 999999.0f;
	MSLOUT.pk[islot] = 2.0f;
	MSLOUT.tof[islot] = 0.0f;
	MSLOUT.ifail[islot] = 0;
	MSLOUT.ifail2[islot] = 0;
	MSLOUT.ifail3[islot] = 0;
	MSLOUT.lewwdn[islot] = false;
	simdat[islot].distance_traveled = 0;
	ttype = msltyp - 180;
	if (ttype >= 0 && ttype < 100) {
		simdat[islot].maxrange = thtparms[ttype].maxrange;
		simdat[islot].maxalt = thtparms[ttype].maxalt;
		simdat[islot].machnum = thtparms[ttype].machnum;
		simdat[islot].mslvel = simdat[islot].maxspeed = thtparms[ttype].machnum * MACH_TO_FPS;
	} else {
		MSLOUT.ierror[islot] = 2;
		isError = true;
	}
	if (MSLOUT.ierror[islot] != 0) {
		isError = true;
	} else {
		simdat[islot].inflight = true;
	}

	return isError;

}

void PWSTHT::PWSreset()
{
	if (islot < 0) return;
	simdat[islot].inflight = false;
	if (simdat[islot].lewsim) {
		MSLOUT.lewwdn[islot] = true;
	} else {
		MSLOUT.lwdone[islot] = true;
	}
	MSLOUT.ldrcos[islot] = true;
}


bool PWSTHT::PWSguidemsl()
{
	bool err = false;

	float mslvec[3];
	float lastpos[3];
	float dist[3];
	float umag;
	float midpoint = 0;

	simdat[islot].tgtpos[0] = MSLIN.posmt[islot][0];
	simdat[islot].tgtpos[1] = MSLIN.posmt[islot][1];
	simdat[islot].tgtpos[2] = MSLIN.posmt[islot][2];
		mslvec[0] = simdat[islot].tgtpos[0] - simdat[islot].mslpos[0];
		mslvec[1] = simdat[islot].tgtpos[1] - simdat[islot].mslpos[1];
		mslvec[2] = simdat[islot].tgtpos[2] - simdat[islot].mslpos[2];
		lastpos[0] = simdat[islot].mslpos[0];
		lastpos[1] = simdat[islot].mslpos[1];
		lastpos[2] = simdat[islot].mslpos[2];
		umag = (float) sqrt(mslvec[0]*mslvec[0] + mslvec[1]*mslvec[1] + mslvec[2]*mslvec[2]);
	if (umag > MSLOUT.dmiss[islot]) {
		// Missile passed target
		midpoint = .36f * simdat[islot].maxrange;
		if (simdat[islot].distance_traveled < midpoint) {
			MSLOUT.pk[islot] = 100 * simdat[islot].distance_traveled/midpoint;
		} else {
			MSLOUT.pk[islot] = 100 * (simdat[islot].distance_traveled - midpoint)/midpoint;
		}
		MSLOUT.lewwdn[islot] = true;
	} else {
		MSLOUT.dmiss[islot] = umag;
		MSLOUT.distme[islot] = (float) fabs(mslvec[0]);
		MSLOUT.distmn[islot] = (float) fabs(mslvec[1]);
		MSLOUT.distmu[islot] = (float) fabs(mslvec[2]);
	}
	if (simdat[islot].distance_traveled > simdat[islot].maxrange) {
		MSLOUT.pk[islot] = 0.0f;
		MSLOUT.ifail[islot] = MAX_RNG;
		MSLOUT.lewwdn[islot] = true;
	} else {
		simdat[islot].mslpos[0] = (float) (simdat[islot].mslpos[0] + .1f * simdat[islot].mslvel * mslvec[0]/umag);
		simdat[islot].mslpos[1] = (float) (simdat[islot].mslpos[1] + .1f * simdat[islot].mslvel * mslvec[1]/umag);
		simdat[islot].mslpos[2] = (float) (simdat[islot].mslpos[2] + .1f * simdat[islot].mslvel * mslvec[2]/umag);
		MSLOUT.posme[islot] = simdat[islot].mslpos[0];
		MSLOUT.posmn[islot] = simdat[islot].mslpos[1];
		MSLOUT.posmu[islot] = simdat[islot].mslpos[2];
		MSLOUT.tof[islot] += 0.1f;
		MSLOUT.wepspd[islot] = simdat[islot].mslvel; 
		MSLOUT.timtgo[islot] = umag/simdat[islot].mslvel;
		dist[0] = simdat[islot].mslpos[0] - lastpos[0];
		dist[1] = simdat[islot].mslpos[1] - lastpos[1];
		dist[2] = simdat[islot].mslpos[2] - lastpos[2];
		simdat[islot].distance_traveled += (float) sqrt(dist[0]*dist[0] + dist[1]*dist[1] + dist[2]*dist[2]);

	}
	return err;
}

void PWSTHT::inittht01()
{
	// SA8 parms
	simdat[islot].maxrange = 12000 * METERS_TO_FEET;
	simdat[islot].maxalt = 5500 * METERS_TO_FEET;
	simdat[islot].mslvel = simdat[islot].maxspeed = 1.4 * MACH_TO_FPS;
	simdat[islot].machnum = 1.4f;

   // *sv2_ptr->tmtogo = 9999.0f;
   // *sv2_ptr->lclose = FALSE;
   // *sv2_ptr->lpostf = FALSE;
   // *sv2_ptr->linit = FALSE;

}
void PWSTHT::inittht03()
{
	// SA8 parms
	simdat[islot].maxrange = 25000 * METERS_TO_FEET;
	simdat[islot].maxalt = 5500 * METERS_TO_FEET;
	simdat[islot].mslvel = simdat[islot].maxspeed = 1.4 * MACH_TO_FPS;
	simdat[islot].machnum = 1.4f;

}

void PWSTHT::inittht08()
{
	// SA6 parms
	simdat[islot].maxrange = 24000 * METERS_TO_FEET;
	simdat[islot].maxalt = 12000 * METERS_TO_FEET;
	simdat[islot].mslvel = simdat[islot].maxspeed = 2.8 * MACH_TO_FPS;
	simdat[islot].machnum = 2.8f;

}

void PWSTHT::inittht09()
{

}

void PWSTHT::inittht10()
{
	// SA8 parms
	simdat[islot].maxrange = 12000 * METERS_TO_FEET;
	simdat[islot].maxalt = 5500 * METERS_TO_FEET;
	simdat[islot].mslvel = simdat[islot].maxspeed = 1.4 * MACH_TO_FPS;
	simdat[islot].machnum = 1.4f;


}
