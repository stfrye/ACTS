// ds_teq.h: interface for the ds_teq class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DS_TEQ_H__7B36095F_1DF5_4058_BD87_3D0B584E358D__INCLUDED_)
#define AFX_DS_TEQ_H__7B36095F_1DF5_4058_BD87_3D0B584E358D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "shm_teq.h"
#include <fstream>

#define TEQ_HEADER_SIZE	8
#define TEQ_HEAD_REC_SIZE	8
#define TEQ_DATA_REC_SIZE	92
#define TEQ_DATA_SIZE	40

class ds_teq  
{
public:
	ds_teq();
	virtual ~ds_teq();
		enum event_types {
			NoEntry, 
			Ccs_Coms_Up,
			Ccs_Coms_Down,
			Engagement_Up,
			Engagement_Down,
			Mode_Change,
			Pk,
			Missile_Fire,
			Missile_Result,
			Threat_Stat_Chg,
			Bomb_Data,
			No_Sim_Slot,
			Threat_Mode_Chg,
			Threat_Elop_Oo,
			FOOTPRINT,
			T0_Msg_Recv,
			Tcp_Reached,
			Target_Reached,
			Jamming_Level,
			Bomb_Target_Data,
			teq20, 
			Lgb_Designator,
			Lgb_Fire,
			Lgb_Result,
			Lgb_Target_Data,
			Onboard_Jammer,
			Countermeasures,
			Phoenix_Active,
			Launch_Fail_Prob,
			Gun_Target_Data,
			Escort_Thr_Evelop
		};
		
		struct teq_head_rec {
			unsigned char event_type;
			unsigned char mode		:4;
			unsigned char msn_num	:4;
			unsigned char length;
			unsigned char last_len;
			time_rec_hundreds time;
		};
		
		struct teq_data_rec {
			teq_head_rec head;
			teq_data data;
		};

		
		teq_head_rec * teq_head_ptr;
		int last_event;
		bool teq_overflow;
		teq_shm_rec queue;
		teq_shm_rec * teq_shm_ptr;

		void Replay_Init();
		void Replay_Close();
		bool Get_Event(int, teq_data_rec *);
		int Add_Event(teq_head_data *, teq_data *);
		bool Open_File(const char *);
		bool Close_File();
		bool Write_File();
		ofstream teqfile;

	protected:
	
};

#endif // !defined(AFX_DS_TEQ_H__7B36095F_1DF5_4058_BD87_3D0B584E358D__INCLUDED_)
