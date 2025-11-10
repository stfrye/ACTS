// ReadCards.cpp: implementation of the ReadCards class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "ReadCards.h"
#include "DataFileOps.h"
#include "CommonFunctions.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ReadCards::ReadCards()
{
	_genutil = new GenUtil; 
}

ReadCards::~ReadCards()
{
	delete _genutil;
}

int ReadCards::UnloadCard(ifstream& infile, ofstream& outfile, ofstream& wpnfile, ofstream& othrfile, int file_index)
{
	int byte_count;
	CommonFunctions mUtil;

	dataFormat = df_ops.getDataFormat(infile);
	byte_count = 0;
	if (dataFormat == 10) {
		byte_count = ReadCards::UnloadACMI(infile, outfile);
	} else if (dataFormat == 17) {
		byte_count = ReadCards::UnloadACTS(infile, outfile, wpnfile, othrfile, file_index);
	} else {
		byte_count = 0;
	}
	return (byte_count);
}

int ReadCards::UnloadACMI(ifstream& infile, ofstream& datfile)
{
	acmi_record *message_acmi;
	gpstime last_time;
	bool file_error = false;
	int NumRecords = 0;

	last_time.gps_time[0] = last_time.gps_time[1] = 0;
	message_acmi = new acmi_record;

	message_acmi->secs = 0;
	message_acmi->hunsecs = 0;

	do {
		file_error = df_ops.GetRecord(message_acmi, infile);
		
		if (!file_error) {

			if (ReadCards::time_compare_acmi(&message_acmi->secs, last_time.gps_time) != 0) {
				NumRecords++;
				datfile.write((char *) message_acmi, sizeof (acmi_record));
				last_time.gps_time[0] = message_acmi->secs;
				last_time.gps_time[1] = message_acmi->hunsecs;
		
			}
		}
				
	} while (!file_error);

	delete message_acmi;

	return (NumRecords * sizeof (acmi_record)/1024);

}

int ReadCards::UnloadACTS(ifstream& infile, ofstream& datfile, ofstream& wpnfile, ofstream& othrfile, int file_index)
{
	message_17_pod * message17;
	message_18_pod * message18;
	message_19_pod * message19;
	//message_20_pod * message20;
	message_29_pod * message29;
	message_29_missile * message29msl;
	message_29_bomb * message29bom;
	int numbytes = 0;
	unsigned short *m2;
	unsigned short last_time[4];
	bool file_error = false;
	int NumRecords = 0;
	int i;
	int own_podid = 0;
	int nvThisTime;
	GenUtil _genutil;
	ds_message4 gt;
	int msgtype = 0;
	int fidx = -1;
	bool first17 = false;

	last_time[0] = last_time[1] = last_time[2] = last_time[3] = 0;
	unsigned short * message = new unsigned short[50];
	message17 = (message_17_pod *) message;
	message18 = (message_18_pod *) message;
	message19 = (message_19_pod *) message;
	//message20 = (message_20_pod *) message;
	message29 = (message_29_pod *) message;
	message29msl = (message_29_missile *) message;
	message29bom = (message_29_bomb *) message;

	memset(&message17->sync, 0, sizeof (message_17_pod));
	memset(&message29->msghd.sync, 0, sizeof (message_29_pod));
	memset(&message29msl->msghd.sync, 0, sizeof (message_29_missile));
	memset(&message29bom->msghd.sync, 0, sizeof (message_29_bomb));
	m2 = (unsigned short *) message29msl;

	own_podid = df_ops.getPodId(infile);
	if (own_podid != 0) {
	do {
		file_error = df_ops.getNextMsg(infile, message, own_podid, wpnfile, &msgtype);
		//file_error = df_ops.getNextMsg17(infile, message17, message18, message19, 
			//message29, message29msl, message29bom, own_podid, wpnfile);
		
		if (!file_error) {

			if (msgtype == 17) {
				if (message17->receiver_id == own_podid) {
					if (ReadCards::time_compare(message17->gps_time, last_time) != 0) {
						numbytes += sizeof (message_17_pod);
						datfile.write((char *) message17, sizeof (message_17_pod));
						first17 = true;
						last_time[0] = message17->gps_time[0];
						last_time[1] = message17->gps_time[1];
						last_time[2] = message17->gps_time[2];
						last_time[3] = message17->gps_time[3];
						nvThisTime = _genutil.GpsTime(&gt, message17->gps_time);
						if (( ((nvStartOfMission - nvThisTime) > 0) && ((nvStartOfMission - nvThisTime) < 3600)) || (nvStartOfMission == 0)) {  
							nvStartOfMission = nvThisTime;
							gtStart.hrs = gt.hrs;
							gtStart.min = gt.min;
						}
						if (nvEndOfMission < nvThisTime) {
							nvEndOfMission = nvThisTime;
							gtEnd.hrs = gt.hrs;
							gtEnd.min = gt.min;
						}
					}
				} else {
					fidx = -1;
					for (i = 0; i < msndat.number_of_ac; i++) {
						if (message17->receiver_id == msndat.acdata[i].podid) {
							fidx = i;
							break;
						}
					}
					if (fidx >= 0) {
						if (writeTempFile[fidx]) {
							tempfiles[fidx].write((char *) message17, sizeof (message_17_pod));
							nvThisTime = _genutil.GpsTime(&gt, message17->gps_time);
						}
					}
				}
			} else if (msgtype == 29 && first17) {
				if (message29->msghd.ac_type < 100 && message29->msghd.ac_type != STATLOG && message29->msghd.ac_type != MONITOR) {
					foundMessage29[file_index] = true;
					numbytes += sizeof (message_29_pod);
					datfile.write((char *) message29, sizeof (message_29_pod));
				} else if (message29->msghd.ac_type == MISSILE) {
					for (i = 0; i < 4; i++) {
						if (message29msl->msldat[i].missile_id != 0) {  // && (message29msl->msghd.gps_time[0] >= gpsStart)) {
							numbytes += 36;
							wpnfile.write((char *) &message29msl->msghd.sync, 16);
							wpnfile.write((char *) &message29msl->msldat[i].missile_id, 20);
							message29msl->msldat[i].missile_id = 0;
						}
					}
				} else if (message29->msghd.ac_type == BOMBMSG) {
					for (i = 0; i < 4; i++) {
						if (message29bom->bomdat[i].bomb_id != 0) {
							numbytes += 36;
							wpnfile.write((char *) &message29bom->msghd.sync, 16);
							wpnfile.write((char *) &message29bom->bomdat[i].bomb_id, 20);
							message29bom->bomdat[i].bomb_id = 0;
						}
					}
				}
			} else if (msgtype == 18) {
				numbytes += sizeof (message_18_pod);
				othrfile.write((char *) message18, sizeof (message_18_pod));
			} else if (msgtype == 19) {
				numbytes += sizeof (message_19_pod);
				othrfile.write((char *) message19, sizeof (message_19_pod));
			} else if (msgtype == 20) {
				//numbytes += sizeof (message_20_pod);
				//othrfile.write((char *) message20, sizeof (message_20_pod));
			}
		}
				
	} while (!file_error);
	if (nvEndOfMission < nvThisTime) {
		nvEndOfMission = nvThisTime;
		gtEnd.hrs = gt.hrs;
		gtEnd.min = gt.min;
		gtEnd.sec = gt.sec;
		gtEnd.hunsec = gt.hunsec;

	}
	}
	delete message;

	return (numbytes/1024);
}

int ReadCards::time_compare_acmi(unsigned int gps_time1[], unsigned int gps_time2[])
{
	int retval = 1;
	int timediff = (gps_time1[0]*100 +  gps_time1[1]) - (gps_time2[0]*100 +  gps_time2[1]);
	if (timediff < 0)
		retval = -1;	
	else if (timediff == 0)
		retval = 0;
	
	return (retval);

}	// End ReadCards::time_compare_acmi

int ReadCards::time_compare(unsigned short gps_time1[], unsigned short gps_time2[])
{
	int retval = 1;
	int timediff = (int) (_genutil->gpstime(gps_time1) - _genutil->gpstime(gps_time2));
	if (timediff < 0)
		retval = -1;	
	else if (timediff == 0)
		retval = 0;
	
	return (retval);

}
