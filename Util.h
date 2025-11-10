#ifndef UTIL_H
#define UTIL_H

#include <string.h>
#include <math.h>
#include <fstream.h>
#include "parms.h"

class Util
{
	public:
	
		static void xy_to_ll(int, int, int, char*, char*, int*);
		static void itoa(int, char*);
		static void itoa(int, char*, int);
		static void dms_to_str2(double, char*);
		static void dms_to_str(double, char*);
		static void ll_to_xy(char*, char*, int, int*);
		static void dtoa(double , char*, int);
		static void ftoa(float , char*, int);
		bool GetMissionData(const char *, bool);
		static unsigned int VerticalParity(unsigned char *, int);
		static void ClearFlash();
		static void ClearFlash(int);
		static float Convert32(unsigned short *, float lsb);
		static short Convert16Short(unsigned short, float lsb);
		static float Convert16float(unsigned short, float lsb, float factor);
		static void ConvertIEEE_to_ADDS(float *);
		static int PcCardStat();
		Util();
		~Util();
		
	private:
};

#endif
