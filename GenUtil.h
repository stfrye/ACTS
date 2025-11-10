// GenUtil.h: interface for the GenUtil class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GENUTIL_H__D41DE6A4_B6CC_11D4_8CE0_509554C10000__INCLUDED_)
#define AFX_GENUTIL_H__D41DE6A4_B6CC_11D4_8CE0_509554C10000__INCLUDED_

class Eceflib;

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class GenUtil  
{
public:
	unsigned int GpsThtTime(long, int);
	void GeoidToLTP(double, double, int, long&, long&, long&);

	unsigned int GpsTimeOfWeek(unsigned char *);
	float epeCalc(short);
	void set_az_el(unsigned short, float *, short *);
	unsigned int GpsTime(ds_message4 *, unsigned short *);
	unsigned short pdp_to_sgi_s(unsigned short);
	unsigned int pdp_c_to_sgi_i(unsigned char *);

	short GpsTas(short *);
	short GpsAoa(short *, float);
	short GpsDca(short *);
	void GpsXyz(float *, unsigned short *, double *, double *);
	void GpsXyz(float *, int *, double *, double *);
	void GpsXyzFeet(float *, float*, double *, double *);
	void XyzGps(float *, unsigned short *, double *, double *);
	void GpsVel(short *, unsigned short *, double *);
	void GpsVel(short *, int *, double *);
	void GpsVelFeet(short *, short *, double *);
	void GpsAcc(short *, short *, double *);
	int convert_gps_to_ccs(unsigned short *, int *);
	void convert_ccs_to_gps(unsigned short *, int in);
	float Convert16float(unsigned short wrd, float lsb, float factor);
	short Convert16Short(unsigned short wrd, float lsb);
	float Convert32(unsigned short wrd[], float lsb);
	int convert_gps_to_ccs(unsigned short in[]);
	unsigned int gpstime(unsigned short *);
	GenUtil();
	virtual ~GenUtil();

	Eceflib * _eceflib;

	// Converts hrs and min from msg4 struct to char time
	char * Msg4toChar(char hrs, char min);
	// Calculate altitude above sea level given tangent plane coordinates
	float AltCalc(float x, float y, float z);
};

#endif // !defined(AFX_GENUTIL_H__D41DE6A4_B6CC_11D4_8CE0_509554C10000__INCLUDED_)
