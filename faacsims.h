// faacsims.h: interface for the faacsims class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FAACSIMS_H__3BCD2EB2_F5E9_4067_B8E9_4EB61F434B68__INCLUDED_)
#define AFX_FAACSIMS_H__3BCD2EB2_F5E9_4067_B8E9_4EB61F434B68__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "faac_bas.h"
#include "data_file.h"

#define TTGOLMAB 60
#define TTGODIV 2.5f
#define WKTGOCF1 2.5f
#define WKTGOCF2 5.0f
#define WKTGOCF3 3.0f
#define GUIDGAN 2.9f
#define ELLIMIN 190.0
#define TELLIM 9.0
#define CMDLIMIT 1500.0
#define TMLFBSOF 15.0
#define TCLOSE 1.5

class faacsims  
{
public:
	FLOAT_32_T calculate_vbias();
	short test_proc(INT_32_T islot);
	short generic_guidance(INT_32_T islot);
	short inertial_seeker_model();
	short rf_semi_active_seeker_model(INT_32_T islot, FLOAT_32_T coslam, FLOAT_32_T dlvlsq);
	short rf_active_seeker_model(INT_32_T islot, FLOAT_32_T coslam, FLOAT_32_T dlvlsq);
	short ir_seeker_model(INT_32_T islot, FLOAT_32_T tgtspd, FLOAT_32_T coslam, FLOAT_32_T dlvlsq);
	short update_seeker_phase(INT_32_T transition_type, FLOAT_32_T transition_value);
	short generic_seeker(INT_32_T islot,FLOAT_32_T tgtspd,FLOAT_32_T coslam,FLOAT_32_T dlvlsq);
	FLOAT_32_T alt_calc(FLOAT_32_T x, FLOAT_32_T y, FLOAT_32_T z);
	FLOAT_32_T prsrat(FLOAT_32_T h, FLOAT_32_T dth, FLOAT_32_T vfi);
	FLOAT_32_T sign(FLOAT_32_T value, FLOAT_32_T signed_number);
	short set_data_pointers(CHAR_T *sim_name, DATA_T **pOutData);
	void dyn_generic();
	void int_generic();
	void pst_generic();
	void pwsmsl();
	faacsims();
	virtual ~faacsims();

	BOOLEAN_T ldbinit[100];
};

#endif // !defined(AFX_FAACSIMS_H__3BCD2EB2_F5E9_4067_B8E9_4EB61F434B68__INCLUDED_)
