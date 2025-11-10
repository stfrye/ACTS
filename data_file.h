// data_file.h: interface for the data_file class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATA_FILE_H__65EE13BA_75E8_49D3_803C_5DB77FC76481__INCLUDED_)
#define AFX_DATA_FILE_H__65EE13BA_75E8_49D3_803C_5DB77FC76481__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MSLDATAFILENAME                 "faac_gen.dat"
#define SBDATAFILENAME                  "sb_msl.cfg"
#define MSLDATAFILENAME2 "/usr/people/acmi/bvrsim/unclass_wpn/faac_gen.dat"
#define SBDATAFILENAME2 "/usr/people/acmi/bvrsim/unclass_wpn/sb_msl.cfg"
#define NUMBER_PHASE_TRANSITION_NAMES   5
	static char *PhaseTransitionNames[] = {
    "Missile Time of Flight",
    "Range to Target",
    "Target Detection",
    "Time After Last Phase",
    "Time to Go" };

#include <stdio.h>
#include "faac_gen.h"
class data_file  
{
public:
	int findToken(char * str, char * list[], int max);
	short free_storage_for_data();
	short read_data();
	short record_sim_name(CHAR_T *name);
	short create_storage_for_data();
	void rddb_generic();
	void load_parms();
	short load_guidance_parameters(FILE *infile, char *sim_name, DATA_T *pData);
	short GetString(BOOLEAN_T do_rewind, FILE  *infile, CHAR_T *wpn_name, CHAR_T *string, CHAR_T *return_value);
	short GetBoolean(BOOLEAN_T do_rewind, FILE  *infile, CHAR_T *wpn_name, CHAR_T *string, BOOLEAN_32_T *return_value);
	short GetFloat(BOOLEAN_T do_rewind, FILE  *infile, CHAR_T *wpn_name, CHAR_T *string, FLOAT_32_T *return_value);
	short GetInteger(BOOLEAN_T do_rewnd, FILE *infile, CHAR_T *wpn_name, CHAR_T *string, INT_32_T *return_value);
	short load_seeker_parameters(FILE *infile, char *sim_name, DATA_T *pData);
	data_file();
	virtual ~data_file();



};

#endif // !defined(AFX_DATA_FILE_H__65EE13BA_75E8_49D3_803C_5DB77FC76481__INCLUDED_)
