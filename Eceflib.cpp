// Eceflib.cpp: implementation of the Eceflib class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dtdi.h"
#include "Eceflib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Eceflib::Eceflib()
{

}

Eceflib::~Eceflib()
{

}

///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: perform matrix multiplication
//
// INPUTS:	double matrix[3][3] - matrix to multiply vector by
//			double vector[3] - vector to be multiplied by matrix
//
// OUTPUTS: double result[3] - resultant vector after matrix multiplication
//

void Eceflib::matrix_mult(double matrix[3][3], double vector[], double result[])
{
	for (int i = 0; i < 3; i++)
		result[i] = matrix[i][0]*vector[0] + matrix[i][1]*vector[1] + matrix[i][2]*vector[2];
	return;
}

void Eceflib::matrix_mult(double *matrix, short vector[], short result[])
{
	for (int i = 0; i < 3; i++)
		result[i] = (short) (*(matrix + i * 3) * vector[0] + 
					*(matrix + 1 + i * 3) * vector[1] + 
					*(matrix + 2 + i * 3) * vector[2]);
	return;
}

void Eceflib::matrix_mult(double *matrix, double vector[], double result[])
{
	for (int i = 0; i < 3; i++)
		result[i] = *(matrix + i * 3) * vector[0] + 
					*(matrix + 1 + i * 3) * vector[1] + 
					*(matrix + 2 + i * 3) * vector[2];
	return;
}


///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: perform prematrix multiplication
//
// INPUTS:	double matrix[3][3] - matrix to multiply vector by
//			double vector[3] - vector to be multiplied by matrix
//
// OUTPUTS: double result[3] - resultant vector after matrix multiplication
//

void Eceflib::matrix_premult(double *matrix, double vector[], double result[])
{
	for (int i = 0; i < 3; i++)
		result[i] = *(matrix + i)*vector[0] + 
					*(matrix + 3 + i)*vector[1] + 
					*(matrix + 6 + i)*vector[2];
	return;
}

///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: Construct the direction cosine matrix used in converting an ECEF
//			vector into an LTP vector. This matrix is constructed from the
//			sines and cosines of the Lat/Long of the origin of the tangent plane
//
//
// INPUTS:	double lat - latitude at origin of tangent plane
//			double lon - longitude at origin of tangent plane
//
// OUTPUTS: double elm[3][3] - direction cosine matrix
//      
//

void Eceflib::ecef_ltp_matrix(double lat, double lon, double elm[3][3])
{
	double latsin, latcos, lonsin, loncos;
	latsin = sin(lat);
	lonsin = sin(lon);
	latcos = cos(lat);
	loncos = cos(lon);
	elm[0][0] = -lonsin;
	elm[0][1] = loncos;
	elm[0][2] = 0;
	elm[1][0] = -latsin * loncos;
	elm[1][1] = -latsin * lonsin;
	elm[1][2] = latcos;
	elm[2][0] = latcos * loncos;
	elm[2][1] = latcos * lonsin;
	elm[2][2] = latsin;
	return;
}

void Eceflib::ecef_ltp_matrix(double lat, double lon, double *m)
{
	double latsin, latcos, lonsin, loncos;
	latsin = sin(lat);
	lonsin = sin(lon);
	latcos = cos(lat);
	loncos = cos(lon);
	*m = -lonsin;
	*(m + 1) = loncos;
	*(m + 2) = 0;
	*(m + 3) = -latsin * loncos;
	*(m + 4) = -latsin * lonsin;
	*(m + 5) = latcos;
	*(m + 6) = latcos * loncos;
	*(m + 7) = latcos * lonsin;
	*(m + 8) = latsin;
	return;
}

///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: Convert an ECEF vector into an LTP vector.
//
// INPUTS:	float ecef[3] - ECEF x, y, z values
//			double origin_ecef[3] - ECEF x, y, z values at tangent plane origin
//
// OUTPUTS: float ltp[3] - tangent plane x, y, z values
//      
//

void Eceflib::ecef_ltp_convert(float ltp[], float ecef[], double origin_ecef[], double elm[3][3])
{
	double temp_ltp[3];
	double temp2_ltp[3];
	int i;
	
	for (i = 0; i < 3; i++)
		temp_ltp[i] = ecef[i] - origin_ecef[i];
	matrix_mult(elm, temp_ltp, temp2_ltp);
	for (i = 0; i < 3; i++)
		ltp[i] = (float)(temp2_ltp[i]);		
	
	return;
}

void Eceflib::ecef_ltp_convert(float ltp[], float ecef[], double origin_ecef[], double *elm)
{
	double temp_ltp[3];
	double temp2_ltp[3];
	int i;
	
	for (i = 0; i < 3; i++)
		temp_ltp[i] = ecef[i] - origin_ecef[i];
	matrix_mult(elm, temp_ltp, temp2_ltp);
	for (i = 0; i < 3; i++)
		ltp[i] = (float)(temp2_ltp[i]);		
	
	return;
}

void Eceflib::ecef_ltp_convert(float ltp[], double ecef[], double origin_ecef[], double *elm)
{
	double temp_ltp[3];
	double temp2_ltp[3];
	int i;
	
	for (i = 0; i < 3; i++)
		temp_ltp[i] = ecef[i] - origin_ecef[i];
	matrix_mult(elm, temp_ltp, temp2_ltp);
	for (i = 0; i < 3; i++)
		ltp[i] = (float)(temp2_ltp[i]);		
	
	return;
}

///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: Convert an LTP vector into an ECEF vector.
//
// INPUTS:	float ecef[3] - ECEF x, y, z values
//			double ref_ecef[3] - ECEF x, y, z values at tangent plane origin
//
// OUTPUTS: float ltp[3] - tangent plane x, y, z values
//      
//

void Eceflib::ltp_ecef_convert(float ltp[], float ecef[], double ref_ecef[], double *m)
{
	double temp2_ecef[3];
	double temp_ltp[3];
	int i;
	
	for (i = 0; i < 3; i++)
		temp_ltp[i] = ltp[i];
	
	matrix_premult(m, temp_ltp, temp2_ecef);
	for (i = 0; i < 3; i++)
		ecef[i] = (float) (temp2_ecef[i] + ref_ecef[i]);
	
	return;
}

///////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: Convert a geodetic coordinates to ECEF coordinates. *
//
// INPUTS:	double lat - latitude in radians
//			double lon - longitude in radians
//			double alt - altitude
//
// OUTPUTS: double ecef[3] - ecef x, y, z values
//
// LOCALS:	double sin_lat - sin(lat)
//			double cos_lat - cos(lat)
//			double semi_major_axis = 6378137
//      
//


void Eceflib::geo_ecef_convert(double lat, double lon, double alt, double ecef[])
{
	double sin_lat, cos_lat;
	double semi_major_axis = 6378137;			// Feet
	double flatten_coef = 1/298.257223563;
	double first_eccen_sq;
	double r;
	
	first_eccen_sq = flatten_coef*(2-flatten_coef);
	first_eccen_sq = .00669437999013;
	sin_lat = sin(lat);
	cos_lat = cos(lat);
	r = semi_major_axis / (sqrt(1.0 - first_eccen_sq*sin_lat*sin_lat));	
	
	ecef[0] = (r + alt) * cos_lat * cos(lon);
	ecef[1] = (r + alt) * cos_lat * sin(lon);
	ecef[2] = (r * (1 - first_eccen_sq) + alt) * sin_lat;
	
	return;
}

//////////////////////////////////////////////////////////////////////////////
//
// PURPOSE: compute tangent plane xyz from ECEF 
//
// INPUTS:	int *ecef - pointer to dlp ECEF message data
//
// OUTPUTS: float tang[] - tangent plane xyz at *tang in feet
//      
//

void Eceflib::gps_to_xyz(float tang[], int ecef[], double origin_ecef[], double *elm)
{
	int i;
	float ec[3];
	
	for (i = 0; i < 3; i++)
		ec[i] = ((float) ecef[i])/16;
	ecef_ltp_convert(tang, ec, origin_ecef, elm);
	for (i = 0; i < 3; i++)
		tang[i] = tang[i] * METERS_TO_FEET;
	return;
}



