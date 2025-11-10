// DataFileOps.cpp: implementation of the DataFileOps class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "dtdiDlg.h"
#include "DataFileOps.h"
#include "GenUtil.h"
#include "typenums.h"
#include "f10types.h"
#include "CommonFunctions.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#ifdef SGI
#else
#define SYNC		0x81fe
#define NODATA		0xaa55
#endif

bool DataFileOps::end_of_data;
bool DataFileOps::previous_sync;
int DataFileOps::bad_checksums;
bool DataFileOps::mode6;
bool DataFileOps::f_Mode6;
bool DataFileOps::write18;
bool DataFileOps::write19;
bool DataFileOps::write20;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

DataFileOps::DataFileOps()
{
	DataFileOps::end_of_data = false;
	DataFileOps::previous_sync = false;
	DataFileOps::bad_checksums = 0;
	DataFileOps::mode6 = false;
	DataFileOps::f_Mode6 = false;
	DataFileOps::write18 = false;
	DataFileOps::write19 = false;
	DataFileOps::write20 = false;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			timHist[i].gpstime[j] = 0;
		}
	}
}

DataFileOps::~DataFileOps()
{

}

bool DataFileOps::getSync(ifstream& infile)
{
	unsigned short *sync;
	bool not_sync;
	bool found;
	char buffer[100];
	int i;
	streampos pos;

	not_sync = true;
	found = false;
	do {
		pos = infile.tellg();
		infile.read(buffer, 100);
		if (infile.fail()) {
			DataFileOps::end_of_data = true;
			break;
		} else {
			for (i = 0; i < 100; i++) {
				sync = (unsigned short *) &buffer[i];
				if (*sync == SYNC) {
					not_sync = false;
					DataFileOps::previous_sync = true;
					infile.seekg(pos + (streampos) i);
					found = true;
					break;
				}
				if (*sync == NODATA && DataFileOps::previous_sync) {
					DataFileOps::end_of_data = true;
					not_sync = false;
					break;
				}
			}
		}
	} while (not_sync);

	return (found);

}

bool DataFileOps::getNextMsg17(ifstream& infile, message_17_pod *msg17, 
										 message_18_pod *msg18, message_19_pod *msg19, 
										 message_29_pod *m29pod, message_29_missile *m29, 
										 message_29_bomb *m29bom, int ownid, ofstream& wpnfile)
{
	streampos pos;
	unsigned short msghd;
	bool not_found;
	int i;
	bool timediff = false;
	not_found = true;
	DataFileOps::end_of_data = false;
	DataFileOps::write18 = false;
	DataFileOps::write19 = false;
	DataFileOps::write20 = false;
	do {
		pos = infile.tellg();
		if (DataFileOps::getSync(infile)) {
			infile.read((char *) &msghd, 2);
			infile.read((char *) &msghd, 2);
			if (infile.fail()) {
				DataFileOps::end_of_data = true;
			} else {
				if ((msghd & 0x0ff0) == 0x0110) {
					//infile->seekg(pos);
					infile.read((char *) &msg17->gps_time[0], sizeof (message_17_pod) - 4);
					msg17->sync = SYNC;
					msg17->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						if ((msg17->gps_time[0] != 0 || msg17->gps_time[1] != 0 ||
							msg17->gps_time[2] != 0 || msg17->gps_time[3] != 0) &&
							msg17->receiver_id == ownid) {//&&
							//(DataFileOps::CheckSum((unsigned short *) msg17, 32))) {
								not_found = false;
						}
						if (!f_Mode6 && !not_found) {
							for (i = 0; i < 4; i++) {
								timHist[3].gpstime[i] = timHist[2].gpstime[i];
								timHist[2].gpstime[i] = timHist[1].gpstime[i];
								timHist[1].gpstime[i] = timHist[0].gpstime[i];
								timHist[0].gpstime[i] = msg17->gps_time[i];
							}
							if (timHist[0].gpstime[3] == timHist[1].gpstime[3] ||
								timHist[0].gpstime[3] == timHist[2].gpstime[3] || 
								timHist[0].gpstime[3] == timHist[3].gpstime[3] ||
								timHist[1].gpstime[3] == timHist[2].gpstime[3] ||
								timHist[1].gpstime[3] == timHist[3].gpstime[3] || 
								timHist[2].gpstime[3] == timHist[3].gpstime[3]) {
								f_Mode6 = false;
								not_found = true;
							} else {
								gpsStart = msg17->gps_time[0];
								f_Mode6 = true;
							}

						}
					}
				} else if ((msghd & 0x0ff0) == 0x01d0) {
					m29pod->msghd.sync = m29bom->msghd.sync = m29->msghd.sync = SYNC;
					m29pod->msghd.msg_header = m29bom->msghd.msg_header = m29->msghd.msg_header = msghd;
					DataFileOps::getMsg29(infile, m29pod, m29, m29bom, wpnfile);
				} else if ((msghd & 0x0ff0) == 0x0120) {
					infile.read((char *) &msg18->gps_time[0], sizeof (message_18_pod) - 4);
					msg18->sync = SYNC;
					msg18->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						DataFileOps::write18 = true;
					}
				} else if ((msghd & 0x0ff0) == 0x0130) {
					infile.read((char *) &msg19->gps_time[0], sizeof (message_19_pod) - 4);
					msg19->sync = SYNC;
					msg19->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						DataFileOps::write19 = true;
					}
				}
			}
		}
	} while (!DataFileOps::end_of_data && not_found);
	return (DataFileOps::end_of_data);
}

bool DataFileOps::getMsg29(ifstream& infile, message_29_pod *m29pod, message_29_missile *m29, message_29_bomb *m29bom, ofstream& wpnfile)
{
	header2 mtop;
	unsigned short * temp;
	char msg29[26];
	streampos pos = infile.tellg();
	infile.read((char *) &mtop, 2);
	temp = (unsigned short *) &mtop;
	if (infile.fail()) {
		DataFileOps::end_of_data = true;
	} else {
		if (mtop.ac_type == MISSILE) {
			infile.read((char *) &m29->msghd.gps_time[0], 94);
			m29->msghd.ac_type = mtop.ac_type;
			/*if (m29->msghd.gps_time[0] >= gpsStart) {
				for (i = 0; i < 4; i++) {
					if (m29->msldat[i].missile_id != 0) {
						wpnfile.write((char *) &m29->msghd.sync, 16);
						wpnfile.write((char *) &m29->msldat[i].missile_id, 20);
						m29->msldat[i].missile_id = 0;
					}
				}
			}*/
		} else if (mtop.ac_type == BOMBMSG) {
			infile.read((char *) &m29bom->msghd.gps_time[0], 94);
			m29bom->msghd.ac_type = mtop.ac_type;
		} else if (mtop.ac_type == WEAPON) {
			infile.read(msg29, 26);
		} else if (mtop.ac_type <= 99) {
			infile.read((char *) &m29pod->msghd.gps_time[0], 84);
			m29pod->msghd.ac_type = mtop.ac_type;
			m29pod->msghd.sub_slot_num = mtop.sub_slot_num;
		}

		if (infile.fail()) {
//			DataFileOps::end_of_data = true;
		}
	}
	return (!DataFileOps::end_of_data);
}

bool DataFileOps::isMode6(message_17_pod * mesg17)
{
	if ((mesg17->figure_of_merit & 0x400) > 0)
		DataFileOps::mode6 = true;

	return (false);
}

bool DataFileOps::CheckSum(unsigned short msg[], int size)
{
//-------------------------------------------------------------------------
//
//	Description:
//			This module is responsible for computing the message
//			checksum and comparing it to the checksum at the end of
//			the message.
//
//			A return value of "true" indicates the checksums match.
//			Otherwise, "false" is returned.
//
//			If the checksums don't match, the counter "bad_cksums" is
//			incremented.

//-------------------------------------------------------------------------
	int i;
	unsigned short temp = 0;
	
	for (i = 1; i < size - 1; i++)
		temp -= msg[i];

	return (temp == msg[size - 1]);
	/*for (i = 1; i < size - 1; i++) {
		temp = (temp ^ msg[i]);
	}
	
	return (temp == msg[size - 1]);*/
}


int DataFileOps::getDataFormat(ifstream& infile)
{
	unsigned short msghd;
	bool not_found;
//	unsigned short temp[50];


	not_found = true;
	DataFileOps::end_of_data = false;
	do {
		if (DataFileOps::getSync(infile)) {
			infile.read((char *) &msghd, 2);
			infile.read((char *) &msghd, 2);
			not_found = false;
			if (infile.fail()) {
				DataFileOps::end_of_data = true;
			} else {
				if ((msghd & 0x0ff0) == 0x0110) {
					dataFormat = 17;
				} else if ((msghd & 0x0ff0) == 0x01d0) {
					dataFormat = 17;
				} else if ((msghd & 0xff00) == 0x0a00) {
					dataFormat = 10;
				} else {
					// Unknown format
					not_found = true;
				}
			}
		}
	} while (!DataFileOps::end_of_data && not_found);
	return (dataFormat);
}


bool DataFileOps::GetRecord(acmi_record *msg_acmi, ifstream& infile)
{
	char msg[152];
	unsigned short *msg2;
	//Boolean found_us = False;
	//int counter;
	bool notdone;
	unsigned int this_time;
	bool CheckSumFail = False;
	GenUtil GenUtil;

#ifdef DEBUG_DATA
	char line[256];
#endif

	notdone = True;
	P4G_f10_generic *message;
	message = (P4G_f10_generic *) &msg[0];
	msg2 = (unsigned short *) &msg[0];
	
	do {
		if (!DataFileOps::getSync(infile)) 
			return True;

		infile.read(msg, sizeof (P4G_f10_generic));
		if(infile.fail()) {
			return True;
		}
		
		CheckSumFail = !DataFileOps::CheckSum(msg2, (sizeof (P4G_f10_generic))/2);
		if (CheckSumFail) {
			bad_checksums++;
			return false;
		}		
		if (message->cmn.dl10 != 10)
			return True;
			
		this_time = ((message->cmn.ms_of_week[1] * 65536 + message->cmn.ms_of_week[0])/1000) - 14;

		if (this_time - msg_acmi->secs > 3600 && msg_acmi->secs != 0) {
			return False;
		}

		if (message->cmn.config == 0) {
			msg_acmi->actype = 94;
		} else if (message->cmn.config == 5) {
			msg_acmi->actype = 86;
		} else if (message->cmn.config == 6) {
			msg_acmi->actype = 94;
		}
//		msg_acmi->aii_type = msndat.acdata.aii;
//		actypes[file_idx] = msg_acmi->actype;
		/* common for all configurations of format 10 */
		
		msg_acmi->pod_id = message->cmn.pod_id;
		//msg_acmi->x_pos = ((float) (message->cmn.pos[1] * 4096.0 + message->cmn.pos[0] *.0625);
		msg_acmi->x_pos = GenUtil.Convert32(&message->cmn.pos[0], .0625);
		msg_acmi->y_pos = GenUtil.Convert32(&message->cmn.pos[2], .0625);
		msg_acmi->z_pos = GenUtil.Convert32(&message->cmn.pos[4], .0625);
		msg_acmi->x_vel = GenUtil.Convert16Short(message->cmn.vel[0], .0625);
		msg_acmi->y_vel = GenUtil.Convert16Short(message->cmn.vel[1], .0625);
		msg_acmi->z_vel = GenUtil.Convert16Short(message->cmn.vel[2], .0625);
		/*msg_acmi->x_acc = message->cmn.acc[0]/256;
		msg_acmi->y_acc = message->cmn.acc[1]/256;
		msg_acmi->z_acc = message->cmn.acc[2]/256;
		msg_acmi->p_attitude_rate = ((float)message->cmn.ang_rate[0])/32.0f;
		msg_acmi->q_attitude_rate = ((float)message->cmn.ang_rate[1])/32.0f;			
		msg_acmi->r_attitude_rate = ((float)message->cmn.ang_rate[2])/32.0f;
		msg_acmi->roll = ((float)message->cmn.roll)/64.0f;
		msg_acmi->pitch = ((float)message->cmn.pitch)/64.0f;
		msg_acmi->heading = ((float)message->cmn.heading)/64.0f;*/
		
		msg_acmi->x_acc = GenUtil.Convert16Short(message->cmn.acc[0], .0625);
		msg_acmi->y_acc = GenUtil.Convert16Short(message->cmn.acc[1], .0625);
		msg_acmi->z_acc = GenUtil.Convert16Short(message->cmn.acc[2], .0625);
		msg_acmi->p_attitude_rate = GenUtil.Convert16float(message->cmn.ang_rate[0], .0004882812f, 16);
		msg_acmi->q_attitude_rate = GenUtil.Convert16float(message->cmn.ang_rate[1], .0001220703f, 4);			
		msg_acmi->r_attitude_rate = GenUtil.Convert16float(message->cmn.ang_rate[2], .0001220703f, 4);
		msg_acmi->roll = GenUtil.Convert16float(message->cmn.roll, .0054931643f, 180);
		msg_acmi->pitch = GenUtil.Convert16float(message->cmn.pitch, .0054931643f, 180);
		msg_acmi->heading = GenUtil.Convert16float(message->cmn.heading, .0054931643f, 180);
		msg_acmi->hunsecs = ((message->cmn.ms_of_week[1] * 65536 + message->cmn.ms_of_week[0])/10) - 1400;
		msg_acmi->secs = msg_acmi->hunsecs / 100;
		msg_acmi->hunsecs -= (msg_acmi->secs * 100);
		notdone = false;
		
#ifdef DEBUG_DATA
	 	int tmp = 0;
		ds_message4 gt;	
		gt.hrs = (msg_acmi->secs/3600) % 24;
		tmp = msg_acmi->secs % 3600;
		gt.min = tmp/60;
		gt.sec = tmp % 60;
		gt.hunsec = (int)(msg_acmi->hunsecs);
		sprintf(line, "%02d%02d:%02d.%02d", gt.hrs, gt.min, gt.sec, gt.hunsec);
		dbgfile << line;
		sprintf(line, " pos:%10.2f %10.2f %10.2f vel:%5d %5d %5d acc:%5d %5d %5d r:%4.1f p:%4.1f h:%6.1f\n",
			msg_acmi->x_pos,msg_acmi->y_pos,msg_acmi->z_pos,
			msg_acmi->x_vel,msg_acmi->y_vel,msg_acmi->z_vel,
			msg_acmi->x_acc,msg_acmi->y_acc,msg_acmi->z_acc,
			msg_acmi->roll,msg_acmi->pitch,msg_acmi->heading);
		dbgfile << line;
#endif
		
	} while (notdone);
	return False; 
}    // End ReadCards::GetRecord


int DataFileOps::getPodId(ifstream& infile)
{
	int pid = -1;
	bool notdone = true;
	message_29_header * msghd;
	message_17_pod * m17;
	char msg[60];

	if (dataFormat == 10) {
		acmi_record tmp;
		infile.read((char *) &tmp, sizeof (acmi_record));
		pid = tmp.pod_id;
	} else if (dataFormat == 17) {
		do {
			if (DataFileOps::getSync(infile)) {
				infile.read(msg, 60);
				//infile.read((char *) &msghd, sizeof (message_29_header));
				msghd = (message_29_header *) msg;
				if ((msghd->msg_header & 0x0ff0) == 0x01d0) {
					pid = msghd->receiver_id;
					if (pid == 0 || msghd->ac_type == STATLOG || msghd->ac_type == MONITOR) {
						pid = -1;
					} else {
						notdone = false;
					}
				} else if ((msghd->msg_header & 0x0ff0) == 0x0110) {
					m17 = (message_17_pod *) msg;
					if (m17->local17) {
						pid = m17->receiver_id;
						notdone = false;
					}
				}
			} else {
				pid = 0;
				notdone = false;
			}
		} while (notdone);

	}

	return pid;
}


bool DataFileOps::getNextMsg(ifstream& infile, unsigned short *msg, int ownid, ofstream& wpnfile, int *msgtype)
{
	streampos pos;
	unsigned short msghd;
	bool not_found;
	int i;
	bool timediff = false;
	not_found = true;
	DataFileOps::end_of_data = false;
	DataFileOps::write18 = false;
	DataFileOps::write19 = false;
	DataFileOps::write20 = false;
	message_17_pod * msg17;
	message_18_pod * msg18;
	message_19_pod * msg19;
	message_29_pod * m29pod;
	message_29_missile * m29;
	message_29_bomb * m29bom;
	do {
		pos = infile.tellg();
		if (DataFileOps::getSync(infile)) {
			infile.read((char *) &msghd, 2);
			infile.read((char *) &msghd, 2);
			if (infile.fail()) {
				DataFileOps::end_of_data = true;
			} else {
				not_found = false;
				if ((msghd & 0x0ff0) == 0x0110) {
					//infile->seekg(pos);
					msg17 = (message_17_pod *) msg;
					infile.read((char *) &msg17->gps_time[0], sizeof (message_17_pod) - 4);
					msg17->sync = SYNC;
					msg17->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						if ((msg17->gps_time[0] != 0 || msg17->gps_time[1] != 0 ||
							msg17->gps_time[2] != 0 || msg17->gps_time[3] != 0)) {//&&
							//(DataFileOps::CheckSum((unsigned short *) msg17, 32))) {
								not_found = false;
						} else {
							not_found = true;
						}
						if (!f_Mode6 && !not_found && msg17->receiver_id == ownid) {
							for (i = 0; i < 4; i++) {
								timHist[3].gpstime[i] = timHist[2].gpstime[i];
								timHist[2].gpstime[i] = timHist[1].gpstime[i];
								timHist[1].gpstime[i] = timHist[0].gpstime[i];
								timHist[0].gpstime[i] = msg17->gps_time[i];
							}
							if (timHist[0].gpstime[3] == timHist[1].gpstime[3] ||
								timHist[0].gpstime[3] == timHist[2].gpstime[3] || 
								timHist[0].gpstime[3] == timHist[3].gpstime[3] ||
								timHist[1].gpstime[3] == timHist[2].gpstime[3] ||
								timHist[1].gpstime[3] == timHist[3].gpstime[3] || 
								timHist[2].gpstime[3] == timHist[3].gpstime[3]) {
								f_Mode6 = false;
								not_found = true;
							} else {
								gpsStart = msg17->gps_time[0];
								f_Mode6 = true;
							}

						} else if (msg17->receiver_id != ownid && msg17->receiver_id != 0) {
							not_found = false;
						}
					}
					*msgtype = 17;
				} else if ((msghd & 0x0ff0) == 0x01d0) {
					m29pod = (message_29_pod *) msg;
					m29 = (message_29_missile *) msg;
					m29bom = (message_29_bomb *) msg;
					m29pod->msghd.sync = SYNC;
					m29pod->msghd.msg_header = msghd;
					DataFileOps::getNextMsg29(infile, msg, wpnfile);
					*msgtype = 29;
				} else if ((msghd & 0x0ff0) == 0x0120) {
					msg18 = (message_18_pod *) msg;
					infile.read((char *) &msg18->gps_time[0], sizeof (message_18_pod) - 4);
					msg18->sync = SYNC;
					msg18->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						DataFileOps::write18 = true;
					}
					*msgtype = 18;
				} else if ((msghd & 0x0ff0) == 0x0130) {
					msg19 = (message_19_pod *) msg;
					infile.read((char *) &msg19->gps_time[0], sizeof (message_19_pod) - 4);
					msg19->sync = SYNC;
					msg19->msg_header = msghd;
					if (infile.fail()) {
						DataFileOps::end_of_data = true;
					} else {
						DataFileOps::write19 = true;
					}
					*msgtype = 19;
				}
			}
		}
	} while (!DataFileOps::end_of_data && not_found);
	return (DataFileOps::end_of_data);

}

bool DataFileOps::getNextMsg29(ifstream& infile, unsigned short * msg, ofstream& wpnfile)
{
	header2 mtop;
	unsigned short * temp;
	streampos pos = infile.tellg();
	infile.read((char *) &mtop, 2);
	temp = (unsigned short *) &mtop;
	message_29_pod * m29pod;
	message_29_missile * m29;
	message_29_bomb * m29bom;

	if (infile.fail()) {
		DataFileOps::end_of_data = true;
	} else {
		if (mtop.ac_type == MISSILE) {
			m29 = (message_29_missile *) msg;
			infile.read((char *) &m29->msghd.gps_time[0], 94);
			m29->msghd.ac_type = mtop.ac_type;
		/*	if (m29->msghd.gps_time[0] >= gpsStart) {
				for (i = 0; i < 4; i++) {
					if (m29->msldat[i].missile_id != 0) {
						wpnfile.write((char *) &m29->msghd.sync, 16);
						wpnfile.write((char *) &m29->msldat[i].missile_id, 20);
						m29->msldat[i].missile_id = 0;
					}
				}
			}*/
		} else if (mtop.ac_type == BOMBMSG) {
			m29bom = (message_29_bomb *) msg;
			infile.read((char *) &m29bom->msghd.gps_time[0], 94);
			m29bom->msghd.ac_type = mtop.ac_type;
		} else if (mtop.ac_type == WEAPON) {
			m29pod = (message_29_pod *) msg;
			infile.read((char *) &m29pod->msghd.gps_time[0], 26);
			m29pod->msghd.ac_type = mtop.ac_type;
			m29pod->msghd.sub_slot_num = mtop.sub_slot_num;
			
		} else if (mtop.ac_type <= 99) {
			m29pod = (message_29_pod *) msg;
			infile.read((char *) &m29pod->msghd.gps_time[0], 84);
			m29pod->msghd.ac_type = mtop.ac_type;
			m29pod->msghd.sub_slot_num = mtop.sub_slot_num;
		}

		if (infile.fail()) {
//			DataFileOps::end_of_data = true;
		}
	}
	return (!DataFileOps::end_of_data);

}
