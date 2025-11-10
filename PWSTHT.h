// PWSTHT.h: interface for the PWSTHT class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PWSTHT_H__E55F1F75_BB7B_4F04_833A_6ADCE88DDEF7__INCLUDED_)
#define AFX_PWSTHT_H__E55F1F75_BB7B_4F04_833A_6ADCE88DDEF7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PWSTHT  
{
public:
	void inittht10();
	void inittht09();
	void inittht08();
	void inittht03();
	bool PWSguidemsl();
	void inittht01();
	void PWSreset();
	bool PWSinitmsl();
	bool PWSerrorchk();
	bool PWSinit();
	void PWSmain();
	PWSTHT();
	virtual ~PWSTHT();


	int islot;
	short msltyp;

	typedef struct {
		float atnf1;
		float atnfi;
		float atnfr;
		float dlrf1;
		float dlrfi;
		float dlrfr;
		float dlvf1;
		float dlvfi;
		float dlvfr;
		float dt;
		float dtfrac;
		float dth;
		float dvm;
		float ftime;
		float gravw;
		float vtf1;
		float vtfi;
		float vtfr;
		float distance_traveled;
		float mslpos[3];
		float mslvel;
		float tgtpos[3];
		float maxrange;
		float maxalt;
		float machnum;
		float maxspeed;
		bool inflight;
		bool lewsim;
	} sim_data;

	sim_data simdat[MAXSIMS];

};

#endif // !defined(AFX_PWSTHT_H__E55F1F75_BB7B_4F04_833A_6ADCE88DDEF7__INCLUDED_)
