// Wsisim.h: interface for the Wsisim class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WSISIM_H__E73C05F7_BD21_40A2_8741_DEAAB7F5EFDB__INCLUDED_)
#define AFX_WSISIM_H__E73C05F7_BD21_40A2_8741_DEAAB7F5EFDB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PWSTHT;

class Wsisim  
{
public:
	void FinalResults(int);
	void InterimResults(int);
	void PostData();
	void InitFlight(int);
	void InitSim(int);
	void DirCos(int);
	short WpnClass(short);
	void NewSim(int);
	void WpnProc(bool *);
	Wsisim();
	virtual ~Wsisim();

	int numsims;
	int missile_id_num;
	PWSTHT * _pwstht;
	// Called when a weapon release occurs
	void wpnfire(short ac_idx, short wpntype);
	// Counts delay until time to launch missile
	void LaunchDelay(int sim_slot);
	// Target selection for non-AMRAAM missiles
	short tgt_select(int sim_slot);
	// Final check for weapon launch conditions
	bool PreCheck(int sim_slot, char group);
	void WsiInit(void);
};

#endif // !defined(AFX_WSISIM_H__E73C05F7_BD21_40A2_8741_DEAAB7F5EFDB__INCLUDED_)
