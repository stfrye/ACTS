// Eceflib.h: interface for the Eceflib class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ECEFLIB_H__F13DD927_2940_48FE_83B6_C0E85DC9C1F0__INCLUDED_)
#define AFX_ECEFLIB_H__F13DD927_2940_48FE_83B6_C0E85DC9C1F0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "math.h"

class Eceflib  
{
public:
	void matrix_mult(double *matrix, short vector[], short result[]);
	void matrix_mult(double matrix[3][3], double *, double *);
	void matrix_mult(double *matrix, double vector[], double result[]);
	void matrix_premult(double *, double *, double *);
	void ecef_ltp_matrix(double, double, double elm[3][3]);
	void ecef_ltp_matrix(double, double, double *);
	void ecef_ltp_convert(float *, float *, double *, double elm[3][3]);
	void ecef_ltp_convert(float *, float *, double *, double *);
	void ecef_ltp_convert(float *, double *, double *, double *);
	void ltp_ecef_convert(float *, float *, double *, double *);
	void geo_ecef_convert(double lat, double lon, double alt, double ecef[]);
	void gps_to_xyz(float tang[], int ecef[], double *, double *);
	Eceflib();
	virtual ~Eceflib();


};

#endif // !defined(AFX_ECEFLIB_H__F13DD927_2940_48FE_83B6_C0E85DC9C1F0__INCLUDED_)
