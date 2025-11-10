///////////////////////////////////////////////////////////////////////////
//
// NAME: Util.C 
// AUTHOR: Steve Frye
// DATE: 8/4/97
// PURPOSE: Procedure file containing utility functions
//
//
//	REVISION HISTORY:
//	000 - Steve Frye, 8/4/97, AARI program
//			Module created
//
///////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include <stdlib.h>
//#include <ctype.h>
#include <math.h>

Util::Util()
{

}

Util::~Util()
{

}

void Util::xy_to_ll(int x, int y, int z, char xx[], char yy[], int *zz)
{

	double latt = 0;
	double lont = 0;
	double erad = 20925392;
	double eccn2 = 1 - (1 - 1/ELLIPTICITY)*(1 - 1/ELLIPTICITY);
	
	double slato = sin(DEG_TO_RAD*msndat.range_ctr_lat);
	double clato = cos(DEG_TO_RAD*msndat.range_ctr_lat);
	//double s2lato = slato*slato;
	
	double rhoo = erad / sqrt(1 - eccn2*slato*slato);
	int alt = y*clato + (z + msndat.range_ctr_alt + (1 - eccn2)*rhoo)*slato;
	double c = (z + msndat.range_ctr_alt + rhoo)*clato - y*slato;
	double r2 = x*x + c*c;
	double asq = erad*erad;
	//double esq1 = 1 - eccn2;
	//double s4 = (-asq/esq1);
	double zeta = 1 - (r2 + (1 - eccn2)*alt*alt)/asq;
	double xmu = 1 - ((zeta*.0625 + .125)*zeta + .5)*zeta +
		(eccn2/asq)*alt*alt;
	//double qmu = xmu*(xmu*(xmu*(s4*xmu + 2*eccn2*asq/esq1) +
	//	(r2/esq1 + alt*alt + eccn2*eccn2*s4)) +
	//	(-2*eccn2/esq1)) + r2*eccn2*eccn2/esq1;
	//double qmup = xmu*(xmu*(4*s4*xmu + 6*eccn2*asq/esq1) +
	//	2*(r2/esq1 + alt*alt + eccn2*eccn2*s4)) - 2*r2*eccn2/esq1;
				
	/*xmu -= qmu/qmup;*/
	latt = atan(xmu*alt/((xmu - eccn2)*sqrt(r2)));
	*zz = sqrt(r2)*cos(latt) + alt*sin(latt) -
		erad*sqrt(1 - eccn2*sin(latt)*sin(latt)); 
	lont = RAD_TO_DEG*atan(x/c);
	if (x < 0 && c < 0) lont -= 180;
	if (x >= 0 && c < 0) lont += 180;
	
	lont = msndat.range_ctr_long + lont;
	if (lont > 360) {
		lont -= 360;
	} else if (lont < -360) {
		lont += 360;
	}
	
	latt = RAD_TO_DEG*latt;
	
	Util::dms_to_str2(latt, xx);
	Util::dms_to_str2(lont, yy);

}

void Util::itoa(int n, char s[]) 
{
	int i, j, k, c, sign;

	if ((sign = n) < 0)
		n = -n;
	i = 0;
			
	do {
		s[i++] = n%10 + '0';
	} while ((n /= 10) > 0);
	
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
		
	for (j = 0, k = strlen(s) - 1; j < k; j++, k--){
		c = s[j];
		s[j] = s[k];
		s[k] = c;
	}
}

void Util::itoa(int n, char s[], int w) 
{
	int i;
	
	i = w - 1;	
	
	do {
		s[i--] = n%10 + '0';
	} while ((n /= 10) > 0);
	
	while (i >= 0) {
		s[i--] = '0';
	}
	s[w] = '\0';

}

void Util::dtoa(double d, char s[], int precision)
{
	int num, dec;
	char s1[20], s2[10];
	
	if (d < 0) {
		d -= 5*pow(.1, precision + 1);
	} else {
		d += 5*pow(.1, precision + 1);
	}
	num = (int) d;
	dec = abs((int) ((d - num)*pow(10, precision)));
	Util::itoa(num, s1);
	Util::itoa(dec, s2, precision);
	strcpy(s, s1);
	strcat(s, ".");
	strcat(s, s2);
	
}

void Util::ftoa(float d, char s[], int precision)
{
	int num, dec;
	char s1[20], s2[10];
	
	if (d < 0) {
		d -= 5*pow(.1, precision + 1);
	} else {
		d += 5*pow(.1, precision + 1);
	}
	num = (int) d;
	dec = abs((int) ((d - num)*pow(10, precision)));
	Util::itoa(num, s1);
	Util::itoa(dec, s2, precision);
	strcpy(s, s1);
	strcat(s, ".");
	strcat(s, s2);
	
}

void Util::dms_to_str(double dms, char s[])
{
	int deg, min, sec;
	
	if (dms < 0)
		dms = dms + 360;
	deg = (int) dms;
	min = (int) ((dms - deg) * 60);
	sec = (int) (((dms - deg) * 60 - min) * 60);
	Util::itoa(deg, &s[0], 3);
	s[3] = 0x64;
	Util::itoa(min, &s[4], 2);
	s[6] = 0x27;
	Util::itoa(sec, &s[7], 2);
	s[9] = 0x22;
	s[10] = 0x00;

}

void Util::dms_to_str2(double dms, char s[])
{
	int deg, min, sec, dec;
	
	if (dms < 0)
		dms = dms + 360;
	deg = (int) dms;
	min = (int) ((dms - deg) * 60);
	sec = (int) (((dms - deg) * 60 - min) * 60);
	dec = (int) (((((dms - deg) * 60 - min) * 60) - sec)*1000) ;
	Util::itoa(deg, &s[0], 3);
	s[3] = 0x64;
	Util::itoa(min, &s[4], 2);
	s[6] = 0x27;
	Util::itoa(sec, &s[7], 2);
	s[9] = '.';
	Util::itoa(dec, &s[10], 5);
	s[13] = 0x22;
	s[14] = 0x00;

}



void Util::ll_to_xy(char *lat, char *lon, int alt, int x[])
{

	char s[5];
	char s1[3];
	char s2[6];
	//int xyz[3];
	int len_dec;
	int div;
	int isNeg = 0;
	double latt, lont, lono;
	double n = 0;
	double erad = 20925392;
	double eccn2 = 1 - (1 - 1/ELLIPTICITY)*(1 - 1/ELLIPTICITY);
	double slato = sin(DEG_TO_RAD*msndat.range_ctr_lat);
	double clato = cos(DEG_TO_RAD*msndat.range_ctr_lat);
	double slatt = 0;
	double clatt = 0;
	double delt = 0;
	double rhot;
	double rhoo = erad / sqrt(1 - eccn2*slato*slato);
	
	s[3] = s1[2] = 0;
	// get lat, long in decimal
	strncpy(s, lat, 3);
	n = atoi(s);
	strncpy(s1, lat + 4, 2);
	n += (double) atoi(s1) / 60;
	strncpy(s1, lat + 7, 2); 
	latt = n + (double) atoi(s1) / 3600;
	if (lat[9] == '.') {
		strcpy(s2, lat + 10);
		len_dec = strlen(s2);
		div = pow(10, len_dec);
		n = ((double)atoi(s2))/div/3600;
		latt = latt + n;
	}
	
	if (lon[0] == '-') {
		s[4] = 0;
		strncpy(s, lon, 4);
		n = -atoi(s);
		isNeg = 1;
	} else {
		strncpy(s, lon, 3);
		n = atoi(s);
	}	
	strncpy(s1, lon + 4 + isNeg, 2);
	n += (double) atoi(s1) / 60;
	strncpy(s1, lon + 7 + isNeg, 2); 
	lont = n + (double) atoi(s1) / 3600;
	if (lon[9 + isNeg] == '.') {
		strcpy(s2, lon + 10 + isNeg);
		len_dec = strlen(s2);
		div = pow(10, len_dec);
		n = ((double)atoi(s2))/div/3600;
		lont = lont + n;
	}
	
	if (isNeg) {
		lont = 360 - lont;
	}
	
	lono = msndat.range_ctr_long;	
	if (msndat.range_ctr_long < 0) {
		lono = 360 + msndat.range_ctr_long;
	}

	slatt = sin(DEG_TO_RAD*latt);
	clatt = cos(DEG_TO_RAD*latt);
	delt = lono - lont;
	rhot = erad / sqrt(1 - eccn2*slatt*slatt);
	
	x[0] = -(alt + rhot)*clatt*sin(DEG_TO_RAD*delt);
	x[1] = (alt + rhot)*(clato*slatt - slato*clatt*cos(DEG_TO_RAD*delt)) +
		eccn2*clato*(rhoo*slato - rhot*slatt);
	x[2] = (alt + rhot)*(clato*clatt*cos(DEG_TO_RAD*delt) + slato*slatt) +
		eccn2*slato*(rhoo*slato - rhot*slatt) - (rhoo + msndat.range_ctr_alt);
		

	
}

Boolean Util::GetMissionData(const char*, Boolean)
{
    return True;
}

unsigned int Util::VerticalParity(unsigned char * msg, int numwords)
{
	int i;
	unsigned int vpw = 0;
	unsigned int *buf = (unsigned int *) msg;
	
	for (i = 0; i < numwords; i++) {
		vpw = vpw ^ buf[i];
	}
	
	return vpw;
}


///////////////////////////////////////////////////////////////////////////
//
// NAME:  ClearFlash
// AUTHOR: Steve Frye
// DATE: 1/9/01
// PURPOSE: 
//
//
//	REVISION HISTORY:
//	000 - Steve Frye, 1/9/01, AAU program
//			Module created
//
///////////////////////////////////////////////////////////////////////////

#include <fstream.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

void Util::ClearFlash ()
{
	char *fname[] = { 
   		"/pccard/fssrdata.dat", "/pccard2/fssrdata.dat", 
   		"/pccard3/fssrdata.dat", "/pccard4/fssrdata.dat", 
   		"/pccard5/fssrdata.dat", "/pccard6/fssrdata.dat", 
   		"/pccard7/fssrdata.dat", "/pccard8/fssrdata.dat"}; 
	unsigned short fill;
	unsigned short kbuf[512];
	fstream msgfile;
	Boolean eofile = 0;
	int i;
	int j;
	unsigned char buf[1024];
	char numcleared[17];
	
	fill = 0x55aa;
	for (i = 0; i < 512; i++)
		kbuf[i] = fill;

	numcleared[16] = 0;
	for (j = 0; j < MAXPCCARDS; j++) {
		if(access(fname[j], F_OK) == 0) {
			msgfile.open(fname[j], ios::in | ios::out | ios::nocreate);
			if (msgfile.fail()) {
				//cout << "ERROR: " << filename << " not found" << endl;
				//cout << "Insert DTD or use create file." << endl;
				numcleared[j] = 255;
			} else {
	
				do {
					msgfile.read(buf, 1024);
					if (msgfile.fail()) {
						eofile = True;
					} else {
		
						for (i = 0; i < 1024; i+=2) {
							if ((buf[i] == 0xaa && buf[i + 1] == 0x55)) {
								eofile = True;
							} else if ((buf[i] == 0x55 && buf[i + 1] == 0xaa)) {
								eofile = True;
							} else {
								eofile = False;
								break;
							}
						}
						if (!eofile) {
							msgfile.seekg(-1024, ios::cur);
							msgfile.write((unsigned char *) kbuf, 1024);
						}
					}

				} while (!eofile);
				numcleared[j] = 1;
		
			}
			msgfile.close();
		}
		numcleared[j] = 0;
	}
}

///////////////////////////////////////////////////////////////////////////
//
// NAME:  ClearFlash
// AUTHOR: Steve Frye
// DATE: 1/9/01
// PURPOSE: 
//
//
//	REVISION HISTORY:
//	000 - Steve Frye, 1/9/01, AAU program
//			Module created
//
///////////////////////////////////////////////////////////////////////////

#include <fstream.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

void Util::ClearFlash (int num)
{
	char *fname[] = { 
   		"/pccard/fssrdata.dat", "/pccard2/fssrdata.dat", 
   		"/pccard3/fssrdata.dat", "/pccard4/fssrdata.dat", 
   		"/pccard5/fssrdata.dat", "/pccard6/fssrdata.dat", 
   		"/pccard7/fssrdata.dat", "/pccard8/fssrdata.dat"}; 
	unsigned short fill;
	unsigned short kbuf[512];
	fstream msgfile;
	Boolean eofile = 0;
	int i;
	int j;
	unsigned char buf[1024];
	
	fill = 0x55aa;
	for (i = 0; i < 512; i++)
		kbuf[i] = fill;

	for (j = 0; j < num; j++) {
		if(access(fname[j], F_OK) == 0) {
			msgfile.open(fname[j], ios::in | ios::out | ios::nocreate);
			if (msgfile.fail()) {
				//cout << "ERROR: " << filename << " not found" << endl;
				//cout << "Insert DTD or use create file." << endl;
			} else {
				eofile = False;
	
				do {
					msgfile.read(buf, 1024);
					if (msgfile.fail()) {
						eofile = True;
					} else {
		
						for (i = 0; i < 1024; i+=2) {
							if ((buf[i] == 0xaa && buf[i + 1] == 0x55)) {
								eofile = True;
							} else if ((buf[i] == 0x55 && buf[i + 1] == 0xaa)) {
								eofile = True;
							} else {
								eofile = False;
								break;
							}
						}
						if (!eofile) {
							msgfile.seekg(-1024, ios::cur);
							msgfile.write((unsigned char *) kbuf, 1024);
						}
					}

				} while (!eofile);
			}
			msgfile.close();
		}
	}
}

float Util::Convert32(unsigned short wrd[], float lsb)
{
	float retval;
	int sign = (wrd[1] & 0x8000);
	
	if (sign)
		retval = ((wrd[1] & 0x7fff) * 4096.0 + wrd[0] * .0625) - 134217728.0;
	else
		retval = ((float) wrd[1] * 4096.0 + (float) wrd[0] * .0625);
	
	return retval;
}

short Util::Convert16Short(unsigned short wrd, float lsb)
{
	short retval;
	int sign = (wrd & 0x8000);
	
	if (sign)
		retval = ((wrd & 0x7fff) * lsb) - 2048;
	else
		retval = (wrd * lsb);
	
	return retval;
}

float Util::Convert16float(unsigned short wrd, float lsb, float factor)
{
	float retval;
	int sign = (wrd & 0x8000);
	
	if (sign)
		retval = ((wrd & 0x7fff) * lsb) - factor;
	else
		retval = (wrd * lsb);
	
	return retval;
}

void Util::ConvertIEEE_to_ADDS(float * input)
{
	float output = 0;
	unsigned int * in;
	unsigned int * out;
	unsigned int exponent;
	unsigned int mantissa;
	int shftfac;
	
	in = (unsigned int *) input;
	out = (unsigned int *) &output;
	
	exponent = (*in & 0x7f800000) >> 23;
	mantissa = (*in & 0x007fffff);
	
	if (exponent < 1) {
		output = 0;
	} else {
		shftfac = 3 - ((exponent + 1) % 4);
		exponent = (((float)exponent + 1.0) / 4.0 + 33);
		exponent = (exponent & 0x7f);
		
		mantissa = mantissa + 0x800000;
		if (shftfac > 0) {
			mantissa = (mantissa >> shftfac);
		}
		*out = (*in & 0x80000000);
		*out = ((exponent << 24) + *out);
		*out += mantissa;
	}
	
	*input = output;

}


int Util::PcCardStat()
{
    /*ANSI_STRING ntString;
    UNICODE_STRING ntUnicodeString;
    KEVENT event;
    PDEVICE_OBJECT PcmciaDeviceObject = NULL;
    NTSTATUS istatus = 0;
    PFILE_OBJECT fileObject = NULL;
    PIRP irp = NULL;
    LONG SktNo = 0;
    LONG ValidSkts = 0;
    PCMCIA_SOCKET_INFORMATION PcmciaSkt;
    IO_STATUS_BLOCK ioStatusBlock;
    CCHAR deviceNameBuffer[64];
    LONG portNumber = 0;
    LONG MorePorts = TRUE;
    LONG MoreSkts = TRUE;

    //Loop for all the controllers.
    do{
		sprintf(deviceNameBuffer,"\\Device\\Pcmcia%d",portNumber);
		RtlInitAnsiString(&ntString, deviceNameBuffer); //Initialize the string
		istatus = RtlAnsiStringToUnicodeString(
                                             &ntUnicodeString,
                                             &ntString,
                                             TRUE
                                            );
        if (!NT_SUCCESS(istatus)){
            //Handle this error properly.
            return STATUS_UNSUCCESSFUL; //Error
        }//ENDIF
        status = IoGetDeviceObjectPointer(
                                          &ntUnicodeString,
                                          FILE_READ_ATTRIBUTES,
                                          &fileObject,
                                          &PcmciaDeviceObject
                                         );
        if (!NT_SUCCESS(istatus)){
            return STATUS_UNSUCCESSFUL; //Error
        }//ENDIF
        do{
            RtlZeroMemory(
                          &PcmciaSkt,
                          sizeof(PCMCIA_SOCKET_INFORMATION)
                         );
            PcmciaSkt.Socket = (USHORT) SktNo;
            KeInitializeEvent(&event, NotificationEvent, FALSE);
            irp = IoBuildDeviceIoControlRequest
                        (
                         IOCTL_SOCKET_INFORMATION,
                         PcmciaDeviceObject,
                         &PcmciaSkt,
                         sizeof(PCMCIA_SOCKET_INFORMATION),
                         &PcmciaSkt,
                         sizeof (PCMCIA_SOCKET_INFORMATION),
                         FALSE,
                         &event,
                         &ioStatusBlock
                        );

            if (!irp){
                //Handle the error properly.
                MoreSkts = FALSE;
                break; //Error
            }//ENDIF

            ioStatusBlock.Status = STATUS_NOT_SUPPORTED;
            ioStatusBlock.Information = 0;

            // Send the request down.
            istatus = IoCallDriver(
                                  PcmciaDeviceObject,
                                  irp
                                 );
            if (istatus == STATUS_PENDING){
            // If pending then wait for done.
                KeWaitForSingleObject(
                                      &event,
                                      Executive,
                                      KernelMode,
                                      FALSE,
                                      NULL
                                     );
                istatus = ioStatusBlock.Status;
            }//ENDIF
            if (!NT_SUCCESS(istatus)){
                //The error can occur for many reasons including the
                //STATUS_INVALID_PARAMETER,STATUS_BUFFER_TOO_SMALL 
                //if the parameters in the IoBuildDevice.... function
                //are not valid.

                //If the error is because of invalid parameter then, 
                //it could be because there may not be more valid socket 
                //on this controller. In this case just break see if 
                //any other controller exists.
                //Otherwise handle the error carefully.    

                MoreSkts = FALSE;
                break;
            }//ENDIF
            //You have the socket information now to handle in your driver.
            SktNo++;
        }while (MoreSkts)//END FOR
        //Dereference the file object on this controller.
        ObDereferenceObject(fileObject);
        portNumber++;
        //Here before reinitializing the flag you can insert your code.
        MoreSkts = TRUE;
    }while(MorePorts)//END WHILE
    MorePorts = TRUE;*/
} 