/*****************************************************************************
 *                        FAAC PROPRIETARY SOFTWARE
 *
 * Use of this software is subject to the restrictions in the Non-Disclosure
 * Agreement between Metric Corporation and FAAC Incorporated dated
 * 30 June 1998.
 *
 *     Copyright (C) 1998, FAAC Incorporated. All Rights Reserved.
 *----------------------------------------------------------------------------
 * LIBRARY NAME:
 *   FAAC C LIBRARIES
 *
 * MODULE NAME:
 *   faac_base_types.h
 *
 * PURPOSE:
 *   This header file declares basic types used throughout the C code.
 *
 * NOTES:
 *   None
 *
 * ORIGINATING AUTHOR:
 *   Dan Manders
 *   FAAC Incorporated
 *   1229 Oak Valley Drive
 *   Ann Arbor, MI 48108
 *   April 7, 1998
 *
 **********************************************************************/

#ifndef _FAAC_BASE_TYPES_H_
#define _FAAC_BASE_TYPES_H_

/* Maximum line length of text in data file. */
#define MAXLINE 256

/*--------------------------------------------------------------------*/
/* BASE TYPE DEFINITIONS                                              */
/*--------------------------------------------------------------------*/

typedef unsigned char  BOOLEAN_T;     /* Boolean (0 or 1)        */ 
typedef unsigned short boolean_16_t;  /* Boolean (0 or 1)        */
typedef unsigned long  BOOLEAN_32_T;  /* Boolean (0 or 1)        */
typedef char           CHAR_T;        /* Character               */
typedef unsigned char  boolean_t;     /* Boolean (0 or 1)        */ 
typedef unsigned short boolean_16_t;  /* Boolean (0 or 1)        */
typedef unsigned long  boolean_32_t;  /* Boolean (0 or 1)        */
typedef char           CHAR_T;        /* Character               */

typedef unsigned char  ENUM_8_T;   /*  8 bit enumerated value */
typedef unsigned short ENUM_16_T;  /* 16 bit enumerated value */
typedef unsigned long  ENUM_32_T;  /* 32 bit enumerated value */

typedef unsigned char  UINT_8_T;   /*  8 bit unsigned integer */
typedef unsigned short UINT_16_T;  /* 16 bit unsigned integer */
typedef unsigned long  UINT_32_T;  /* 32 bit unsigned integer */

typedef short          INT_16_T;   /* 16 bit signed integer   */
typedef long           INT_32_T;   /* 32 bit signed integer   */

typedef float          FLOAT_32_T; /* 32 bit float            */
typedef double         FLOAT_64_T; /* 64 bit float            */

/*--------------------------------------------------------------------*/
/* BOOLEAN CONSTANTS                                                  */
/*--------------------------------------------------------------------*/

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE  1
#endif

typedef union _EQUIV_T {
    FLOAT_32_T   r;
    INT_32_T     i;
    BOOLEAN_32_T l;
} EQUIV_T;

typedef enum _FUNCTION_RETURN_T {
    SB_GENERIC_ERROR  = -1,
    SB_SUCCESS        =  0
} FUNCTION_RETURN_T;

#endif

