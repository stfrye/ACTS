// ds_teq.cpp: implementation of the ds_teq class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "ds_teq.h"
#include "GenUtil.h"
#include "AfxSock.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

int teq_size[] = {  0, 12, 12, 12, 12, 12, 16, 28, 40, 24, 80, 16, 20, 20,
     0, 16, 16, 16, 0, 32, 0, 24,  24, 36,  32, 20, 36, 24, 
     12, 32, 20};

bool is_data[] = { False, False, False, False, False, False, 
     True, True, True, True, True, True, True, True, False, 
     True, True, True, False, True, False, True, True,
     True, True, True, True, True, True, True, True};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ds_teq::ds_teq()
{
	teq_shm_ptr = new teq_shm_rec;
	teq_shm_ptr->current_byte = 0;
	teq_shm_ptr->previous_rec_len = 0;
	teq_shm_ptr->current_event = 0;
	teq_shm_ptr->number_of_records = 0;
	memset(teq_shm_ptr, 0, teq_shm_rec_size);



}

ds_teq::~ds_teq()
{
	delete teq_shm_ptr;

}
void ds_teq::Replay_Init()
{
	int teq_index = 0;
	int teq_count = 0;
	char * teq_event_byte;
	bool not_done = True;
	
	do {
		teq_count++;
		if (teq_shm_ptr->queue[teq_index] != 0) {
			teq_event_byte = &teq_shm_ptr->queue[teq_index];
			teq_index += teq_size[*teq_event_byte]*4;
		} else {
			not_done = false;
		}
	} while (not_done);
	
	teq_shm_ptr->current_byte = 0;
	teq_shm_ptr->previous_rec_len = 0;
	teq_shm_ptr->number_of_records = teq_count;
	last_event = teq_count;
	
}    // End ds_teq::Replay_Init


void ds_teq::Replay_Close()
{
	
	teq_shm_ptr->number_of_records = 0;
	teq_shm_ptr->current_byte = 0;
	teq_shm_ptr->previous_rec_len = 0;
	teq_shm_ptr->current_event = 0;
	teq_shm_ptr->search_pointer = 0;
	teq_shm_ptr->overflow = 0;
	last_event = 0;
	
}    // End ds_teq::Replay_Close


bool ds_teq::Get_Event(int pos, teq_data_rec *event_rec)
{
     int current_event = teq_shm_ptr->current_event;
     int current_pointer = teq_shm_ptr->search_pointer;
     bool status = True;
     bool up = False;
     int offset;

     if (current_event == 0) {
          current_event = 1;
          current_pointer = 0;
     }

     if (pos < teq_shm_ptr->number_of_records && pos >= 0) {
          offset = current_event - pos;
          if (offset < 0) {
               up = True;
               offset = -offset;
          }

          for (int i = 0; i < offset; i++) {
               if (up) {
                    current_pointer += teq_shm_ptr->queue[current_pointer + 2]*4;
                    current_event++;
               } else {
                    current_pointer -= teq_shm_ptr->queue[current_pointer + 3]*4;
                    current_event--;

               }
          }

          if (is_data[teq_head_ptr->event_type]) {
               memcpy(&event_rec->head, teq_head_ptr, TEQ_HEAD_REC_SIZE);
          }
     } else {
          status = False;
     }
     teq_shm_ptr->current_event = current_event;
     teq_shm_ptr->search_pointer = current_pointer;
     return status;

}    // End ds_teq::Get_Event


int ds_teq::Add_Event(teq_head_data *event_head, teq_data *event_record)
{
	int teq_index = teq_shm_ptr->current_byte;
	int new_len;
	teq_head_rec *new_rec;
	unsigned char *teq_head_pointer = (unsigned char *) &teq_shm_ptr->queue;
	unsigned short event_record_data[40];

	memset(&event_record_data, 0, sizeof event_record_data);
	new_len = teq_index + teq_size[event_record->event];
	if (new_len >= max_teq_size) {
		teq_shm_ptr->overflow = teq_overflow = True;
		return false;
	}
	
	new_rec = (teq_head_rec *) &teq_head_pointer[teq_index];
	new_rec->event_type = event_record->event;
	new_rec->mode = event_head->mode;
	new_rec->msn_num = event_head->msn_num;
	new_rec->length = teq_size[event_record->event]/4; //words
	new_rec->last_len = teq_shm_ptr->previous_rec_len;
	new_rec->time = event_head->time;
	teq_index += TEQ_HEAD_REC_SIZE;
	
	if (is_data[event_record->event]) {
		for (int i = 0; i < (teq_size[event_record->event] - TEQ_HEAD_REC_SIZE)/4 - 1; i++) {
			event_record_data[i] = htons(event_record->d[i*2]);
		}
		memcpy(&teq_head_pointer[teq_index], &event_record_data[0], teq_size[event_record->event] - TEQ_HEAD_REC_SIZE);
	}
	
	teq_shm_ptr->current_byte = new_len;
	teq_shm_ptr->queue[teq_shm_ptr->current_byte] = 0;
	teq_shm_ptr->previous_rec_len = teq_size[event_record->event]/4; //words
	teq_shm_ptr->number_of_records++;
	last_event = teq_shm_ptr->number_of_records;
	return teq_index;
}


bool ds_teq::Open_File(const char * filename)
{
	teqfile.open(filename, ios::out | ios::trunc | ios::binary);
	if (teqfile.fail()) {
		return true; 
	} else {
		return false;
	}

}


bool ds_teq::Close_File()
{
	teqfile.close();
	if (teqfile.fail()) {
		return true; 
	} else {
		return false;
	}
}


bool ds_teq::Write_File()
{
	teqfile.write(teq_shm_ptr->queue, max_teq_size);
	if (teqfile.fail()) {
		return True;
	} else {
		return False;
	}
}

