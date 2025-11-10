// GenUtil.cpp: implementation of the GenUtil class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "GenUtil.h"
#include "Eceflib.h"
#include <math.h>
#include ".\genutil.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GenUtil::GenUtil()
{
	_eceflib = new Eceflib;
}

GenUtil::~GenUtil()
{
	delete _eceflib;
}

/*
 * NAME: gpstime
 * AUTHOR: Steve Frye
 * DATE: 7/16/98
 * PURPOSE: convert pod gps time to seconds
 *
 * INPUTS: int tm[] - gps time from dlp 
 *
 * OUTPUTS: float gpstime - gps time in seconds
 *
 * GLOBALS: none
 *
 * LOCALS: none
 *
 * FUNCTIONS CALLED: none
 *
 *	REVISION HISTORY:
 *	000 - Steve Frye, 10/6/97, AARI program
 *			Module created
 *
 *
 */
unsigned int GenUtil::gpstime(unsigned short time_in[])
{
	unsigned int tm[2];
	tm[0] = (unsigned int) (time_in[1] | (time_in[0] << 16));
	tm[1] = (unsigned int) (time_in[3] | (time_in[2] << 16));
	
	return ((unsigned int) (tm[0] * 100 + tm[1] / 21474836.48));


}

/*
 * NAME: convert_gps_to_ccs
 * PURPOSE: 
 * AUTHOR: Steve Frye
 * DATE: 8/15/98
 *
 * INPUTS:	unsigned short in[] - dlp message data
 *
 * OUTPUTS: int - converted data format
 *
 */
int GenUtil::convert_gps_to_ccs(unsigned short in[])
{
	int out = (in[1] | (in[0] << 16));
	return (out);

}

float GenUtil::Convert32(unsigned short wrd[], float lsb)
{
	float retval;
	int sign = (wrd[1] & 0x8000);
	
	if (sign)
		retval = (float) (((wrd[1] & 0x7fff) * 4096.0 + wrd[0] * .0625) - 134217728.0);
	else
		retval = ((float) wrd[1] * 4096.0f + (float) wrd[0] * .0625f);
	
	return retval;
}

short GenUtil::Convert16Short(unsigned short wrd, float lsb)
{
	short retval;
	int sign = (wrd & 0x8000);
	
	if (sign)
		retval = (short) (((wrd & 0x7fff) * lsb) - 2048);
	else
		retval = (short) (wrd * lsb);
	
	return retval;
}

float GenUtil::Convert16float(unsigned short wrd, float lsb, float factor)
{
	float retval;
	int sign = (wrd & 0x8000);
	
	if (sign)
		retval = ((wrd & 0x7fff) * lsb) - factor;
	else
		retval = (wrd * lsb);
	
	return retval;
}

short GenUtil::GpsTas(short v[])
{ 
	return ((short)(sqrt((float) (v[0]*v[0] + v[1]*v[1] + v[2]*v[2])))); 
}


short GenUtil::GpsAoa(short v[], float h)
{
	return (short)(h - asin((float)v[0]/(sqrt((float) (v[0]*v[0] + v[1]*v[1])))));
}


short GenUtil::GpsDca(short v[])
{
	return (short)( atan((float)(v[0]*v[0] + v[1]*v[1] + v[2]*v[2])/
		sqrt((float) (v[0]*v[0] + v[1]*v[1])))*57.3);
}


void GenUtil::GpsXyz(float tang[], unsigned short ecef_data[], double *origin_ecef, double *elm)
{
	int i;
	double ec[3];
	int ecef[3];

	for (i = 0; i < 3; i++) {
		GenUtil::convert_gps_to_ccs(&ecef_data[i*2], &ecef[i]);
		ec[i] = ((double) ecef[i])/16;
	}
	_eceflib->ecef_ltp_convert(tang, ec, origin_ecef, elm);
	for (i = 0; i < 3; i++)
		tang[i] = (float) (tang[i] * METERS_TO_FEET);

}


void GenUtil::GpsXyz(float tang[], int ecef_data[], double *origin_ecef, double *elm)
{
	int i;
	double ec[3];

	for (i = 0; i < 3; i++) {
		ec[i] = ((double) ecef_data[i])/16;
	}
	_eceflib->ecef_ltp_convert(tang, ec, origin_ecef, elm);
	for (i = 0; i < 3; i++)
		tang[i] = (float) (tang[i] * METERS_TO_FEET);

}


void GenUtil::GpsXyzFeet(float tang[], float ecef_data[], double *origin_ecef, double *elm)
{
	int i;
	double ec[3];

	for (i = 0; i < 3; i++) {
		ec[i] = ((double) ecef_data[i]);
	}
	_eceflib->ecef_ltp_convert(tang, ec, origin_ecef, elm);

}


void GenUtil::XyzGps(float tang[], unsigned short ecef_data[], double * origin_ecef, double * elm)
{
	int i;
	float ec[3];
	int ecef[3];

	_eceflib->ltp_ecef_convert(tang, ec, origin_ecef, elm);

	for (i = 0; i < 3; i++) {
		ecef[i] = (int) (ec[i]*16);
		GenUtil::convert_ccs_to_gps(&ecef_data[i*2], ecef[i]);
	}
}


void GenUtil::GpsVel(short tang[], unsigned short ecef_data[], double * elm)
{
	int i;
	double ec[3];
	double ec2[3];
	int ecef[3];
	
	memcpy(ecef, ecef_data, 12);
	for (i = 0; i < 3; i++) {
		GenUtil::convert_gps_to_ccs(&ecef_data[i*2], &ecef[i]);
		ec[i] = ((double) ecef[i])/256.0;
	}

	_eceflib->matrix_mult(elm, ec, ec2);
	
	for (i = 0; i < 3; i++) {
		tang[i] = (short)(ec2[i] * METERS_TO_FEET);
	}

}

void GenUtil::GpsVel(short tang[], int ecef[], double * elm)
{
	int i;
	double ec[3];
	double ec2[3];
	
	for (i = 0; i < 3; i++) {
		ec[i] = ((double) ecef[i])/256.0;
	}

	_eceflib->matrix_mult(elm, ec, ec2);
	
	for (i = 0; i < 3; i++) {
		tang[i] = (short)(ec2[i] * METERS_TO_FEET);
	}

}

void GenUtil::GpsVelFeet(short tang[], short ecef[], double * elm)
{
	_eceflib->matrix_mult(elm, ecef, tang);
}

void GenUtil::GpsAcc(short tang[], short ecef[], double * elm)
{
	int i;
	double ec[3];
	double ec2[3];
	
	for (i = 0; i < 3; i++) {
		ec[i] = ((double)ecef[i])/256.0;
	}

	_eceflib->matrix_mult(elm, ec, ec2);
	
	for (i = 0; i < 3; i++) {
		tang[i] = (short)(ec2[i] * METERS_TO_FEET);
	}

}


int GenUtil::convert_gps_to_ccs(unsigned short in[], int *out)
{
	*out = (in[1] | (in[0] << 16));
	return (*out);
}


void GenUtil::convert_ccs_to_gps(unsigned short out[], int in)
{
	out[0] = ((in & 0xffff0000) >> 16);
	out[1] = (in & 0x0000ffff);
		
}

unsigned short GenUtil::pdp_to_sgi_s(unsigned short x)
{
	return ((x & 0x00ff) << 8) | ((x & 0xff00) >> 8);
}

unsigned int GenUtil::pdp_c_to_sgi_i(unsigned char m[])
{
	return (m[2] | m[3] << 8 | m[0] << 16 | m[1] << 24);
}




unsigned int GenUtil::GpsTime(ds_message4 *gt, unsigned short time_in[])
{
	int tmp = 0;
    unsigned int tm[2];

    tm[0] = ((unsigned int) time_in[0] * 0x10000) | time_in[1];
    tm[1] = ((unsigned int) time_in[2] * 0x10000) | time_in[3];

	gt->hrs = (unsigned char) (tm[0]/3600) % 24;
	tmp = tm[0] % 3600;
	gt->min = tmp/60;
	gt->sec = tmp % 60;
	gt->hunsec = (int)(tm[1] / 21474836.48);
	return (tm[0]*100 + gt->hunsec);

}

void GenUtil::set_az_el(unsigned short temp, float *wd, short *mdm)
{
	unsigned short isign = (temp & 0x8000);

	temp = (temp & 0x7fff);
	*wd = (float) (temp * .0054931640625);
	if (isign != 0)
		*wd -= 180.0;

	*mdm = (short) (*wd + .5);
}


float GenUtil::epeCalc(short in)
{
	float result;

	result = (float) (.25 * pow(2, in));
	return result;
}


unsigned int GenUtil::GpsTimeOfWeek(unsigned char in[])
{
	unsigned int tmpin = 0;
	unsigned int tmp2 = 0;
	unsigned int secs = 0;

	ds_message4 tmp;

	tmpin = (unsigned int) (in[0] * 0x100 | in[1] * 0x10000 | in[3]);
	secs = tmpin/10;

	tmp.hrs = (unsigned char) (secs/3600) % 24;
	tmp2 = secs % 3600;
	tmp.min = tmp2/60;
	tmp.sec = tmp2 % 60;
	tmp.hunsec = (int)((tmpin - secs * 10) *10);
	return (tmpin*10);
}

void GenUtil::GeoidToLTP(double lat, double lon, int alt, long& x, long& y, long& z)
{
	double latt, lont, lono;
	double n = 0;
	double erad = 20925646.325375615; //20925392; //1/2.389e-8 = earth radius
	double flatten_coef = 1/298.257223563;
	double eccn2 = 1 - (1 - 1/ELLIPTICITY)*(1 - 1/ELLIPTICITY);
	double slato = sin(DEG_TO_RAD*msndat.range_ctr_lat);
	double clato = cos(DEG_TO_RAD*msndat.range_ctr_lat);
	double slatt = 0;
	double clatt = 0;
	double delt = 0;
	double rhot;
	double rhoo = erad / sqrt(1 - eccn2*slato*slato);

	eccn2 = .00669437999013;
	
	latt = (double) lat;
	
	if (lon < 0) {
		lont = (double) (360 + lon);
	} else {
		lont = (double) lon;
	}	
	
	lono = msndat.range_ctr_long;	
	if (msndat.range_ctr_long < 0) {
		lono = 360 + msndat.range_ctr_long;
	}

	slatt = sin(DEG_TO_RAD*latt);
	clatt = cos(DEG_TO_RAD*latt);
	delt = lono - lont;
	rhot = erad / sqrt(1 - eccn2*slatt*slatt);
	
	x = (int) (-(alt + rhot)*clatt*sin(DEG_TO_RAD*delt));
	y = (int) ((alt + rhot)*(clato*slatt - slato*clatt*cos(DEG_TO_RAD*delt)) +
		eccn2*clato*(rhoo*slato - rhot*slatt));
	z = (int) ((alt + rhot)*(clato*clatt*cos(DEG_TO_RAD*delt) + slato*slatt) +
		eccn2*slato*(rhoo*slato - rhot*slatt) - (rhoo + msndat.range_ctr_alt));
}

unsigned int GenUtil::GpsThtTime(long ttime, int tday)
{
	unsigned int hsecs;

	hsecs = ttime * 10 + tday * 360000 * 24;

	return hsecs;
}

// Converts hrs and min from msg4 struct to char time
char * GenUtil::Msg4toChar(char hrs, char min)
{
	static char ReturnTime[6];
	char temp[6];

	if (hrs < 10) {
		strcpy(ReturnTime, "0");
		strcat(ReturnTime, itoa(hrs, temp, 10));
	} else {
		strcpy(ReturnTime, itoa(hrs, temp, 10));
	}
	if (min < 10) {
		strcat(ReturnTime, "0");
	}
	strcat(ReturnTime, itoa(min, temp, 10));

	return ReturnTime;
}

// Calculate altitude above sea level given tangent plane coordinates
float GenUtil::AltCalc(float x, float y, float z)
{
 
	float altitude;

	altitude = z + (x * x + y * y) * 2.389e-8f;


    return altitude;
}

