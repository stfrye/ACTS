      SUBROUTINE PWSMSL     
	
  ! Expose subroutine PWSMSL to users of this DLL
  !DEC$ IF DEFINED (USEDLL)
  !DEC$ ATTRIBUTES DLLEXPORT::PWSMSL
  !DEC$ ATTRIBUTES DLLEXPORT::/SIMCON/, DATA
  !DEC$ END IF
                                                    
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C**********************************************************************         
C                                                                               
C     FILE:  MLIB                                                               
C     FILE CLASSIFICATION:  UNCLASSIFIED                                              
C     FILE TYPE: FORTRAN SOURCE CODE FILE                                       
C     FILE DESCRIPTION:  GENERIC MISSILE LIBRARY                                
C                                                                               
C     MODULES CONTAINED       MODULE PURPOSE                                    
C         PWSMSL              GENERIC MISSILE CALLING MODULE                    
C         AGMUPD              A/G GUIDED WEAPON UPDATE ROUTINE                  
C         APINIT              AUTOPILOT INITIALIZATION ROUTINE                  
C         ATMOM               CALCULATE ATOMOSPHERIC PARAMETERS                 
C         BLDGSM              A/G GUIDED WEAPON BLDG TGT SCORING                
C         BRIDGM              A/G GUIDED WEAPON BRIDGE TGT SCORING              
C         CALTVM              COMPUTE AOA AND TILT FROM VEL TO MSL              
C         CAZEL               CALCULATE AZ AND EL ANGLES IN AZ-EL ORDER         
C         CELAZ               CALCULATE AZ AND EL ANGLES IN EL-AZ ORDER         
C         CGRAVM              CALCULATE GRAVITY IN MSL COORDS                   
C         CMOSGN              CALCULATE MSL OVERSHOOT GAIN REDUCTION            
C         CPRLAE              CALC PATH ROLL USING AZ-EL ORDER                  
C         CPRLEA              CALC PATH ROLL USING EL-AZ ORDER                  
C         CTILTP              COMPUTE TILT AND DISCRIM WITH SING PROT           
C         FUZANG              COMPUTE INTERCEPT FUZE ANGLES                     
C         GINTEG              GENERAL INTEGRATION ROUTINE                       
C         GMBLAC              CALCULATE LAUNCH A/C GIMBAL LIMITS                
C         GNGEOM              INITIALIZE POSITION AND VEL VARIABLES             
C         GNINIT              GENERIC INITIALIZATION ROUTINE                    
C         ICLDLG              CALCULATE LEAD-LAG ERRORS                         
C         INTGSA              SAM INTEGRATION ROUTINE                           
C         INTLGB              LGB INTEGRATION ROUTINE                           
C         IRSIGC              C-TYPE IR SIGNATURE ROUTINE                       
C         IRSIGP              P-TYPE IR SIGNATURE ROUTINE                       
C         IRSIGT              T-TYPE IR SIGNATURE ROUTINE                       
C         ITPLDG              CALCULATE LEAD-LAG WITH GFE TGT PAIRING           
C         MPROLL              COMPUTE TILT-INDUCED ROLL WITH SING PROT          
C         PCLAPR              CALC POINT-OF-CLOSEST APPROACH BY EXTRAP          
C         POINTM              A/G GUIDED WEAPON POINT TGT SCORING               
C         PRSRAT              CALCULATE PRESSURE RATIO DUE TO ALT               
C         PWSTRK              COMPUTE AUTOPILOT GAIN AND TIME CONSTANT          
C         RDRCRS              CALCULATE RCS                                     
C         RMAEM               COMPUTE BLAST MEAN AREA OF EFFECTIVENESS          
C         ROLL                ROLL TRANSFORMATION                               
C         SLTGTM              SELECT GROUND TARGETS FROM DATABASE               
C         SOFFLM              AUTOPILOT SATURATION CHECKS                       
C         SRTGTM              SORT GROUND TARGET DATABASE                       
C         TGTMV               UPDATE TARGET POSITION AND VELOCITY               
C         TILT                TILT TRANSFORMATION                               
C         TIMCPR              COMPUTE TIME-TO-GO                                
C         TMCASA              COMPUTE TIME-TO-GO FOR SAMS                       
C         UPDAT               GENERIC UPDATE ROUTINE                            
C                                                                               
C     FILE VERSION:  05       MODIFICATION: 02                                  
C     DATE OF LAST CHANGE: 03/28/95                                             
C                                                                               
C     THIS MODULE CAME UNDER CONFIGURATION MANAGEMENT ON 2/6/85                 
C                                                                               
C     CHANGES MADE (IN REVERSE CHRONOLOGICAL ORDER):                            
C                                                                               
C     SCR  BY   DATE       CHANGE SUMMARY                                       
C     353  DLS  03/28/95   CHANGE TO IRSIGC, PWSMSL                             
C     240  DLS  06/01/92                                                        
C     228  DLS  02/12/91                                                        
C     188  MSB  09/15/89                                                        
C     183  WSP  06/06/88                                                        
C     174  RDS  03/02/88                                                        
C     172  DAS  02/05/88                                                        
C     148  DAS  08/15/87                                                        
C                                                                               
C***********************************************************************        
C                                                                               
C     MODULE: PWSMSL                                                            
C     MODULE CLASSIFICATION: UNCLASSIFIED                                       
C     MODULE TYPE: SUBROUTINE                                                   
C                                                                               
C     DESCRIPTION:  PWSMSL IS THE GENERIC (NON-MISSILE-PECULIAR)                
C                   SUBROUTINE FOR SIMULATION OF MISSILE TRAJECTORIES           
C                   BY THE FAACFAST METHOD. IT IS SET UP TO BE USED             
C                   REENTRANTLY.                                                
C                                                                               
C     CALLING MODULE: TRAINING ENVIRONMENT SYSTEM                               
C                                                                               
C     MODULES CALLED: ALL MISSILE SIMULATIONS                                   
C     SOURCE CODE CONTROL DATA:  
C                                               
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)pwsmsl.f        5.13',                                  
     2  RTVDATE  = '3/24/95 14:59:01',                                          
     3  CHGDATE  = '3/30/94 13:35:49',                                          
     4  FPATHN   = '/range/lib/msl/s.pwsmsl.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C     ORGANIZATION OF PWSMSL:                                                   
C                                                                               
C            1.0  INITIALIZATION AND RE-ENTRY                                   
C            2.0  TRAJECTORY LOOP                                               
C            3.0  END OF ITERATION                                              
C            4.0  POST FLIGHT                                                   
C            5.0  END OF RUN                                                    
C            6.0  RETURN                                                        
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON  I O    UNITS      DEFINITION                            
C                                                                               
C ACCMT   REAL  MSLIN   X -   FT/SEC**2  TARGET ACCL VECTOR IN ENU COORDS,      
C                                        (ARRAY DIMENSION OF 3)                 
C ATNF1   REAL   SV2    - X   FT/SEC**2  1ST COMP OF TARG ACCL IN NED COORDS,   
C                                        (IS DIFFERENTIAL ACCL IN PSTMNN)       
C ATNFI   REAL   SV2    - X   FT/SEC**2  IMAG COMP OF TARG ACCL, NED COORDS,    
C                                        (IS DIFFERENTIAL ACCL IN PSTMNN)       
C ATNFR   REAL   SV2    - X   FT/SEC**2  REAL COMP OF TARG ACCL, NED COORDS,    
C                                        (IS DIFFERENTIAL ACCL IN PSTMNN)       
C FTIME   REAL   SV2    X -      SEC     MISSILE FLIGHT TIME                    
C GENIDM  REAL  MSLOUT  - X      -       GENERIC SUBROUTINE IDENTIFICATION      
C I       INT      -    - -      -       INTEGER INDEX VARIABLE                 
C ICOUNT  INT      -    - -      -       MODE 3 LOOP COUNTER                    
C IERROR  INT   MSLOUT  - X      -       ERROR CODES (DEBUG)                    
C IFAIL   INT   MSLOUT  X X      -       MISSILE FAILURE CODE (0=NO FAILURE)    
C IIBASE  INT      -    - -      -       BASE OFFSET INTO INTEGER SAVE ARRAY    
C                                        FOR CURRENT MISSILE                    
C ILBASE  INT      -    - -      -       BASE OFFSET INTO LOGICAL SAVE ARRAY    
C                                        FOR CURRENT MISSILE                    
C IRBASE  INT      -    - -      -       BASE OFFSET INTO REAL SAVE ARRAY       
C                                        FOR CURRENT MISSILE                    
C IREENT  INT     SV    - -      -       INTEGER REENTRANCY ARRAY, HOLDS ALL    
C                                        SAVE VARIABLES FOR UP TO MXISLT        
C                                         MISSILES                              
C ISAVE   INT    SV2    - -      -       INTEGER SAVE ARRAY, INTEGERS TO BE     
C                                        SAVED ARE EQUIVALENCED TO THIS ARRAY   
C ISLOT   INT   SIMCON  X -      -       MISSILE TOKEN FOR REENTRANCY ARRAY     
C ITEMPA  INT      -    - -      -       INTEGER TEMPORARY WORKING VARIABLE     
C ITYPE   INT   SIMCON  X -      -       CODE FOR WEAPON TYPE (MSL VALUES       
C                                        ARE IN  THE RANGE 101-199)             
C LDRCOS  LOG   MSLOUT  - X      -       TRUE, IF DIRECTION COSINE MATRICES     
C                                        ARE TO BE UPDATED BY EXECUTIVE         
C LEWSIM  LOG    SV2    X -      -       TRUE, IF MISSILE SIMULATION IS         
C                                        REQUESTED BY THE EW SOFTWARE           
C LEWWDN  LOG   MSLOUT  - X      -       TRUE, IF SAM OR ARM SIMULATION HAS     
C                                        TERMINATED                             
C LINIT   LOG    SV2    X -      -       TRUE INDICATES INITIAL CALL; INIT      
C                                        SECTION MUST BE EXECUTED               
C LMODE3  LOG   SIMCON  X -      -       TRUE INDICATES FAST-TIME OR MODE 3     
C                                        SIMULATION REQUESTED                   
C LPOSTF  LOG    SV2    X -      -       TRUE INDICATES POST FLIGHT             
C                                        COMPUTATIONS ARE TO BE MADE            
C LREENT  LOG     SV    - -      -       LOGICAL REENTRANCY ARRAY, HOLDS ALL    
C                                        SAVE VARIABLES FOR UP TO MXISLT        
C                                        MISSILES                               
C LSAVE   LOG    SV2    - -      -       LOGICAL SAVE ARRAY, LOGICALS TO BE     
C                                        SAVED ARE EQUIVALENCED TO THIS ARRAY   
C LWDONE  LOG   MSLOUT  - X      -       TRUE, IF MISSILE FLIGHT HAS            
C                                        TERMINATED                             
C LXTERM  LOG   SIMCON  X -      -       TRUE INDICATES EXTERNAL TERMINATION    
C                                        REQUEST                                
C MSLTYP  INT      -    - -      -       LOCAL MISSILE TYPE FLAG                
C MXIERR  INT      -    X -      -       MISSILE ERROR CODE SLOTS               
C MXISLT  INT      -    X -      -       MISSILE SLOTS FOR REENTRANCY           
C MXISVI  INT      -    X -      -       MISSILE INTEGER SAVE VARIABLES         
C MXISVL  INT      -    X -      -       MISSILE LOGICAL SAVE VARIABLES         
C MXISVR  INT      -    X -      -       MISSILE REAL SAVE VARIABLES            
C NISAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR INTEGER         
C                                        SAVE VARIABLES                         
C NLOOPS  INT   SIMCON  X -      -       NUMBER OF LOOPS TO BE EXECUTED         
C NLSAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR LOGICAL         
C                                        SAVE VARIABLES                         
C NRSAVE  INT    SV2    X -      -       NUMBER OF MSL PECULIAR REAL            
C                                        SAVE VARIABLES                         
C OMETSQ  REAL   SV2    - X (RAD/SEC)**2 SQUARE OF ANGULAR RATE OF VELOCITY     
C PK      REAL  MSLOUT  X -      -       PROBABILITY OF KILL                    
C PKCHK   REAL  MSLIN   X -      -       PROBABILITY OF KILL THRESHOLD          
C REENT   REAL    SV    - -      -       REAL REENTRANCY ARRAY, HOLDS ALL       
C                                        SAVE VARIABLES FOR UP TO MXISLT        
C                                        MISSILES                               
C RSAVE   REAL   SV2    - -      -       REAL SAVE ARRAY, REALS TO BE SAVED     
C                                        ARE EQUIVALENCED TO THIS ARRAY         
C TEMPB   REAL     -    - -      -       TEMPORARY WORKING VARIABLE             
C TEMPC   REAL     -    - -      -       TEMPORARY WORKING VARIABLE             
C TOF     REAL  MSLOUT  - X      SEC     MISSILE TIME OF FLIGHT                 
C VELMT   REAL  MSLIN   X -     FT/SEC   TARGET VELOCITY VECTOR IN ENU COORDS   
C VTF1    REAL   SV2    - X     FT/SEC   1ST COMP OF TARGET VELOCITY IN         
C                                        FIXED COORDS                           
C VTFI    REAL   SV2    - X     FT/SEC   IMAG COMP OF TARGET VELOCITY IN        
C                                        FIXED COORDS                           
C VTFR    REAL   SV2    - X     FT/SEC   REAL COMP OF TARGET VELOCITY IN        
C                                        FIXED COORDS                           
C                                                                               
C***********************************************************************        
C                                                                               
      INCLUDE 'ECEWPN.PAR'                                                             
      INCLUDE 'MSLIN.PCM'                                                              
      INCLUDE 'MSLOUT.PCM'                                                             
      INCLUDE 'SIMCON.PCM'                                                             
      INCLUDE 'SIMSET.PCM'                                                             
      INCLUDE 'SV.PCM'                                                                 
      INCLUDE 'SV2.PCM'                                     
	
C                                                                               
C***********************************************************************        
C                                                                               
C                                                                               
C                        ***************                                        
C                        * PWSMSL  1.0 *                                        
C                        ***************                                        
C                                                                               
C                  INITIALIZATION AND RE-ENTRY                                  
C                                                                               
C     1.1 SIMULATION SETUP.                                                     
C                                                                               
C         SET ID VARIABLE.                                                      
C                                                                               
C***********************************************************************        
      GENIDM = 10502.                                                           
C                                                                               
C    1.1.1 IF ISLOT IS .LT. ZERO, EXECUTE MASTER RESET AND RETURN.              
C                                                                               
C***********************************************************************        
C      WRITE(*,*) ISLOT

      IF (ISLOT.LE.0) THEN                                                      
       DO 1110 I = 1, MXISLT                                                    
         ITEMPA = MXISVL * (I-1)                                                
         LREENT(ITEMPA+3) = .TRUE.                                              
         LWDONE(I) = .TRUE.                                                     
         LEWWDN(I) = .FALSE.                                                    
         LDRCOS(I) = .TRUE.                                                     
 1110   CONTINUE                                                                
       GO TO 6000                                                               
      END IF                                                                    
C                                                                               
C     1.1.2 IF ISLOT IS OUT OF BOUNDS, SET ERROR CODE AND RETURN.               
C                                                                               
C***********************************************************************        
      IF (ISLOT.GT.MXISLT) THEN                                                 
       IERROR(MXIERR) = 3                                                       
       GO TO 6000                                                               
      END IF                                                                    
C                                                                               
C     1.1.3 SET UP BASE OFFSET INTO EACH OF THE SAVE ARRAYS.                    
C           IF ITYPE IS OUT OF BOUNDS, SET ERROR CODE AND RETURN.               
C           IF LXTERM IS TRUE, SET ERROR CODE AND TERMINATE SIMULATION.         
C                                                                               
C***********************************************************************        
      IRBASE = MXISVR * (ISLOT-1)                                               
      IIBASE = MXISVI * (ISLOT-1)                                               
      ILBASE = MXISVL * (ISLOT-1)                                               
C                                                                               
      IF (ITYPE.GE.200.OR.ITYPE.LE.100) THEN                                    
       IERROR(ISLOT) = 2                                                        
       GO TO 5200                                                               
      END IF                                                                    
C                                                                               
      IF (LXTERM) THEN                                                          
       IERROR(ISLOT) = 5                                                        
       GO TO 5200                                                               
      END IF                                                                    
C                                                                               
C     1.1.4 NO ERROR UP TO THIS POINT, SET ERROR CODE TO ZERO AND               
C           SET MSLTYP.                                                         
C                                                                               
C***********************************************************************        
      IERROR(ISLOT) = 0                                                         
      MSLTYP = ITYPE - 100                                                      
C                                                                               
C     1.2 TARGET SETUP AND BRANCHING.                                           
C                                                                               
C     1.2.1 FOR MODE 5, INITIALIZE OR UPDATE TARGET VELOCITY.                   
C           BRANCH TO PROPER PART OF SUBROUTINE:                                
C                            1300 = INITIALIZATION                              
C                            2000 = TRAJECTORY LOOP                             
C                            4000 = POST FLIGHT                                 
C           IF NOT INITIALIZATION, RESTORE SAVED VARIABLES FROM                 
C           SAVE ARRAYS.                                                        
C                                                                               
C***********************************************************************        
      IF (LMODE3) GO TO 1220                                            ;MODE3  
      IF (LREENT(ILBASE+3)) GO TO 1300                                          
C                                                                               
 1210 ITEMPA = IREENT(IIBASE+3)                                                 
      DO 1212 I = 1, ITEMPA                                                     
 1212 RSAVE(I) = REENT(IRBASE+I)                                                
C                                                                               
      ITEMPA = IREENT(IIBASE+1)                                                 
      DO 1214 I = 1, ITEMPA                                                     
 1214 ISAVE(I) = IREENT(IIBASE+I)                                               
C                                                                               
      ITEMPA = IREENT(IIBASE+2)                                                 
      DO 1216 I = 1, ITEMPA                                                     
 1216 LSAVE(I) = LREENT(ILBASE+I)                                               
      IF (.NOT.LMODE3) THEN                                                     
          VTF1 = VELMT(2,ISLOT)                                                 
          VTFR = VELMT(1,ISLOT)                                                 
          VTFI = VELMT(3,ISLOT)                                                 
      END IF                                                                    
      IF (LPOSTF) GO TO 4000                                                    
      GO TO 2000                                                                
C                                                                               
C     1.2.2 FOR MODE 3, INITIALIZE ICOUNT.                                      
C           IF NUMBER OF LOOPS TO BE EXECUTED IS LESS THAN ZERO,                
C           RESET TO ONE AND SET ERROR CODE.                                    
C           BRANCH TO PROPER PART OF SUBROUTINE.                                
C                            1225 = INITIALIZATION                              
C                            2000 = TRAJECTORY LOOP                             
C                            4000 = POST FLIGHT                                 
C                                                                               
C***********************************************************************        
 1220 ICOUNT = 1                                                        ;MODE3  
      IF (NLOOPS.LE.0) THEN                                             ;MODE3  
          IERROR(ISLOT) = 4                                             ;MODE3  
          NLOOPS = 1                                                    ;MODE3  
      END IF                                                            ;MODE3  
      IF (.NOT.LREENT(ILBASE+3)) GO TO 1210                             ;MODE3  
C                                                                               
C     INITIALIZE MODE 3 TARGET VELOCITY, TARGET ACCELERATION NORMAL TO          
C     THE VELOCITY VECTOR AND TURNING RATE OF VELOCITY VECTOR SQUARED           
C                                                                               
      VTF1 = VELMT(2,ISLOT)                                             ;MODE3  
      VTFR = VELMT(1,ISLOT)                                             ;MODE3  
      VTFI = VELMT(3,ISLOT)                                             ;MODE3  
      TEMPB = VTF1 ** 2 + VTFR ** 2 + VTFI ** 2                         ;MODE3  
      ATNF1 = 0.                                                        ;MODE3  
      ATNFR = 0.                                                        ;MODE3  
      ATNFI = 0.                                                        ;MODE3  
      OMETSQ = 0.0                                                      ;MODE3  
      IF (TEMPB.GE.0.0001) THEN                                         ;MODE3  
          TEMPC = (VTF1*ACCMT(2,ISLOT)+VTFR*ACCMT(1,ISLOT) + VTFI *     ;MODE3  
     1      ACCMT(3,ISLOT))/TEMPB                                       ;MODE3  
          ATNF1 = ACCMT(2, ISLOT)-TEMPC*VTF1                            ;MODE3  
          ATNFR = ACCMT(1, ISLOT)-TEMPC*VTFR                            ;MODE3  
          ATNFI = ACCMT(3, ISLOT)-TEMPC*VTFI                            ;MODE3  
          OMETSQ = (ATNF1 ** 2 + ATNFR ** 2 + ATNFI ** 2)/TEMPB         ;MODE3  
      END IF                                                                    
C                                                                               
C     1.3 CALL MISSILE PECULIAR INITIALIZATION SUBROUTINE.                      
C                                                                               
C***********************************************************************        
 1300 VTF1 = VELMT(2, ISLOT)                                                    
      VTFR = VELMT(1, ISLOT)                                                    
      VTFI = VELMT(3, ISLOT)                                                    
      GO TO (1301, 1302, 1303, 1304, 1305, 1306, 1307, 1308, 1309, 1310,        
     1    1311, 1312, 1313, 1314, 1315, 1316, 1317, 1318, 1319, 1320,           
     2    1321, 1322, 1323, 1324, 1325, 1326, 1327, 1328, 1329, 1330,           
     3    1331, 1332, 1333, 1334, 1335, 1336, 1337, 1338, 1339, 1340,           
     4    1341, 1342, 1343, 1344, 1345, 1346, 1347, 1348, 1349, 1350,           
     5    1351, 1352, 1353, 1354, 1355, 1356, 1357, 1358, 1359, 1360,           
     6    1361, 1362, 1363, 1364, 1365, 1366, 1367, 1368, 1369, 1370,           
     7    1371, 1372, 1373, 1374, 1375, 1376, 1377, 1378, 1379, 1380,           
     8    1381, 1382, 1383, 1384, 1385, 1386, 1387, 1388, 1389, 1390,           
     9    1391, 1392, 1393, 1394, 1395, 1396, 1397, 1398, 1399),MSLTYP          
 1301 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1302 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1303 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1304 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1305 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1306 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1307 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1308 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1309 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1310 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1311 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1312 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1313 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1314 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1315 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1316 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1317 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1318 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1319 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1320 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1321 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1322 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1323 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1324 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1325 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1326 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1327 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1328 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1329 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1330 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1331 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1332 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1333 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1334 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1335 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1336 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1337 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1338 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1339 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1340 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1341 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1342 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1343 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1344 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1345 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1346 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1347 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1348 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1349 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1350 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1351 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1352 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1353 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1354 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1355 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1356 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1357 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1358 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1359 CONTINUE                                                                  
      CALL INTM02                                                             
      GO TO 13999                                                               
 1360 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1361 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1362 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1363 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1364 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1365 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1366 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1367 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1368 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1369 CONTINUE                                                                  
      CALL INTM02                                                             
      GO TO 13999                                                               
 1370 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1371 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1372 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1373 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1374 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1375 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1376 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1377 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1378 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1379 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1380 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1381 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1382 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1383 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1384 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1385 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1386 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1387 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1388 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1389 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1390 CONTINUE                                                                  
      CALL INTM02                                                             
      GO TO 13999                                                               
 1391 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1392 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1393 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1394 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1395 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1396 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1397 CONTINUE                                                                  
      CALL INTM02                                                               
      GO TO 13999                                                               
 1398 CONTINUE                                                                  
      CALL INTM02                                                              
      GO TO 13999                                                               
 1399 CONTINUE                                                                  
      CALL INTM02                                                               
13999 IF (IERROR(ISLOT) .NE. 0) GO TO 5200                                      
      IF (IFAIL(ISLOT) .NE. 0) GO TO 5100                                       
C                                                                               
C     1.4 CONCLUDE SECTION 1.                                                   
C                                                                               
C         BRANCH TO SECTION 3 TO -                                              
C                MODE 5 - SAVE REENTRANT VARIABLES AND RETURN TO                
C                         CALLING PROGRAM                                       
C                MODE 3 - INCREMENT ICOUNT AND CHECK FOR POSSIBLE               
C                         RETURN                                                
C                                                                               
C***********************************************************************        
      GO TO 3100                                                                
C                                                                               
C                                                                               
C                        ***************                                        
C                        * PWSMSL  2.0 *                                        
C                        ***************                                        
C                                                                               
C                        TRAJECTORY LOOP                                        
C                                                                               
C***********************************************************************        
 2000 CONTINUE                                                                  
C                                                                               
C     2.1 CALL MISSILE PECULIAR SUBROUTINE TO INCREMENT MISSILE                 
C         TRAJECTORY.                                                           
C                                                                               
C***********************************************************************        
      GO TO (2101, 2102, 2103, 2104, 2105, 2106, 2107, 2108, 2109, 2110,        
     1    2111, 2112, 2113, 2114, 2115, 2116, 2117, 2118, 2119, 2120,           
     2    2121, 2122, 2123, 2124, 2125, 2126, 2127, 2128, 2129, 2130,           
     3    2131, 2132, 2133, 2134, 2135, 2136, 2137, 2138, 2139, 2140,           
     4    2141, 2142, 2143, 2144, 2145, 2146, 2147, 2148, 2149, 2150,           
     5    2151, 2152, 2153, 2154, 2155, 2156, 2157, 2158, 2159, 2160,           
     6    2161, 2162, 2163, 2164, 2165, 2166, 2167, 2168, 2169, 2170,           
     7    2171, 2172, 2173, 2174, 2175, 2176, 2177, 2178, 2179, 2180,           
     8    2181, 2182, 2183, 2184, 2185, 2186, 2187, 2188, 2189, 2190,           
     9    2191, 2192, 2193, 2194, 2195, 2196, 2197, 2198, 2199),MSLTYP          
 2101 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2102 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2103 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2104 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2105 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2106 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2107 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2108 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2109 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2110 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2111 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2112 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2113 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2114 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2115 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2116 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2117 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2118 CONTINUE                                                                  
      CALL DYNM02
      GO TO 21999                                                               
 2119 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2120 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2121 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2122 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2123 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2124 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2125 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2126 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2127 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2128 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2129 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2130 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2131 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2132 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2133 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2134 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2135 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2136 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2137 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2138 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2139 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2140 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2141 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2142 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2143 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2144 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2145 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2146 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2147 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2148 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2149 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2150 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2151 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2152 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2153 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2154 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2155 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2156 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2157 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2158 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2159 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2160 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2161 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2162 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2163 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2164 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2165 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2166 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2167 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2168 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2169 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2170 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2171 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2172 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2173 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2174 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2175 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2176 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 13999                                                               
 2177 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2178 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2179 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2180 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2181 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2182 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2183 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2184 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2185 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2186 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2187 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2188 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2189 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2190 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2191 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2192 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2193 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2194 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2195 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2196 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2197 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2198 CONTINUE                                                                  
      CALL DYNM02                                                               
      GO TO 21999                                                               
 2199 CONTINUE                                                                  
      CALL DYNM02                                                               
21999 IF (IERROR(ISLOT) .NE. 0) GO TO 5200                                      
      IF (IFAIL(ISLOT) .NE. 0) GO TO 5100                                       
C                                                                               
C                                                                               
C                        ***************                                        
C                        * PWSMSL  3.0 *                                        
C                        ***************                                        
C                                                                               
C                       END OF ITERATION                                        
C                      (NOT END OF FLIGHT)                                      
C                                                                               
C     3.1 IF MODE 3, CHECK NO. OF ITERATIONS AGAINST NLOOPS.                    
C         IF NO. OF ITERATIONS IS GE NLOOPS, RETURN TO EXECUTIVE.               
C         OTHERWISE, CONTINUE SIMULATION BY BRANCHING TO PROPER                 
C         SECTION.                                                              
C                                                                               
C***********************************************************************        
 3100 IF (LMODE3) THEN                                                   ;MODE3 
          IF (ICOUNT .LT. NLOOPS) THEN                                   ;MODE3 
         IF (LPOSTF) GO TO 4000                                          ;MODE3 
         ICOUNT = ICOUNT+1                                               ;MODE3 
         GO TO 2000                                                      ;MODE3 
       END IF                                                                   
      END IF                                                                    
C                                                                               
C     3.2 SAVE VARIABLES SO THEY CAN BE RESTORED FOR REENTRANCY,                
C         AND RETURN TO EXECUTIVE.                                              
C                                                                               
C***********************************************************************        
      DO 3210 I = 1,NRSAVE                                                      
 3210 REENT(IRBASE + I) = RSAVE(I)                                              
C                                                                               
      DO 3220 I = 1,NISAVE                                                      
 3220 IREENT(IIBASE + I) = ISAVE(I)                                             
C                                                                               
      DO 3230 I = 1,NLSAVE                                                      
 3230 LREENT(ILBASE + I) = LSAVE(I)                                             
C                                                                               
      GO TO 6000                                                                
C                                                                               
C                                                                               
C                        ***************                                        
C                        * PWSMSL  4.0 *                                        
C                        ***************                                        
C                                                                               
C                          POST FLIGHT                                          
C                                                                               
C     4.1 CHECK ITYPE FOR PROPER INPUT VALUE AND                                
C         CALL MISSILE PECULIAR SUBROUTINE TO COMPUTE                           
C         PK VALUE.                                                             
C                                                                               
C***********************************************************************        
 4000 GO TO (4101, 4102, 4103, 4104, 4105, 4106, 4107, 4108, 4109, 4110,        
     1    4111, 4112, 4113, 4114, 4115, 4116, 4117, 4118, 4119, 4120,           
     2    4121, 4122, 4123, 4124, 4125, 4126, 4127, 4128, 4129, 4130,           
     3    4131, 4132, 4133, 4134, 4135, 4136, 4137, 4138, 4139, 4140,           
     4    4141, 4142, 4143, 4144, 4145, 4146, 4147, 4148, 4149, 4150,           
     5    4151, 4152, 4153, 4154, 4155, 4156, 4157, 4158, 4159, 4160,           
     6    4161, 4162, 4163, 4164, 4165, 4166, 4167, 4168, 4169, 4170,           
     7    4171, 4172, 4173, 4174, 4175, 4176, 4177, 4178, 4179, 4180,           
     8    4181, 4182, 4183, 4184, 4185, 4186, 4187, 4188, 4189, 4190,           
     9    4191, 4192, 4193, 4194, 4195, 4196, 4197, 4198, 4199),MSLTYP          
 4101 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4102 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4103 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4104 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4105 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4106 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4107 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4108 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4109 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4110 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4111 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4112 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4113 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4114 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4115 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4116 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4117 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4118 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4119 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4120 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4121 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4122 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4123 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4124 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4125 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4126 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4127 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4128 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4129 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4130 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4131 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4132 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4133 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4134 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4135 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4136 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4137 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4138 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4139 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4140 CONTINUE                                                                  
      CALL PSTM02                                                             
      GO TO 41999                                                               
 4141 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4142 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4143 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4144 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4145 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4146 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4147 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4148 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4149 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4150 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4151 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4152 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4153 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4154 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4155 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4156 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4157 CONTINUE                                                                  
      CALL PSTM02                                                              
      GO TO 41999                                                               
 4158 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4159 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4160 CONTINUE                                                                  
      CALL PSTM60                                                               
      GO TO 41999                                                               
 4161 CONTINUE                                                                  
      CALL PSTM61                                                               
      GO TO 41999                                                               
 4162 CONTINUE                                                                  
      CALL PSTM62                                                               
      GO TO 41999                                                               
 4163 CONTINUE                                                                  
      CALL PSTM63                                                               
      GO TO 41999                                                               
 4164 CONTINUE                                                                  
      CALL PSTM64                                                               
      GO TO 41999                                                               
 4165 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4166 CONTINUE                                                                  
      CALL PSTM66                                                               
      GO TO 41999                                                               
 4167 CONTINUE                                                                  
      CALL PSTM67                                                               
      GO TO 41999                                                               
 4168 CONTINUE                                                                  
      CALL PSTM68                                                               
      GO TO 41999                                                               
 4169 CONTINUE                                                                  
      CALL PSTM69                                                               
      GO TO 41999                                                               
 4170 CONTINUE                                                                  
      CALL PSTM70                                                               
      GO TO 41999                                                               
 4171 CONTINUE                                                                  
      CALL PSTM71                                                               
      GO TO 41999                                                               
 4172 CONTINUE                                                                  
      CALL PSTM72                                                               
      GO TO 41999                                                               
 4173 CONTINUE                                                                  
      CALL PSTM73                                                               
      GO TO 41999                                                               
 4174 CONTINUE                                                                  
      CALL PSTM74                                                               
      GO TO 41999                                                               
 4175 CONTINUE                                                                  
      CALL PSTM75                                                               
      GO TO 41999                                                               
 4176 CONTINUE                                                                  
      CALL PSTM76                                                               
      GO TO 13999                                                               
 4177 CONTINUE                                                                  
      CALL PSTM77                                                               
      GO TO 41999                                                               
 4178 CONTINUE                                                                  
      CALL PSTM78                                                               
      GO TO 41999                                                               
 4179 CONTINUE                                                                  
      CALL PSTM79                                                               
      GO TO 41999                                                               
 4180 CONTINUE                                                                  
      CALL PSTM80                                                               
      GO TO 41999                                                               
 4181 CONTINUE                                                                  
      CALL PSTM02                                                               
      GO TO 41999                                                               
 4182 CONTINUE                                                                  
      CALL PSTM82                                                               
      GO TO 41999                                                               
 4183 CONTINUE                                                                  
      CALL PSTM83                                                               
      GO TO 41999                                                               
 4184 CONTINUE                                                                  
      CALL PSTM84                                                               
      GO TO 41999                                                               
 4185 CONTINUE                                                                  
      CALL PSTM85                                                               
      GO TO 41999                                                               
 4186 CONTINUE                                                                  
      CALL PSTM86                                                               
      GO TO 41999                                                               
 4187 CONTINUE                                                                  
      CALL PSTM87                                                               
      GO TO 41999                                                               
 4188 CONTINUE                                                                  
      CALL PSTM88                                                               
      GO TO 41999                                                               
 4189 CONTINUE                                                                  
      CALL PSTM89                                                               
      GO TO 41999                                                               
 4190 CONTINUE                                                                  
      CALL PSTM90                                                               
      GO TO 41999                                                               
 4191 CONTINUE                                                                  
      CALL PSTM91                                                               
      GO TO 41999                                                               
 4192 CONTINUE                                                                  
      CALL PSTM92                                                               
      GO TO 41999                                                               
 4193 CONTINUE                                                                  
      CALL PSTM93                                                               
      GO TO 41999                                                               
 4194 CONTINUE                                                                  
      CALL PSTM94                                                               
      GO TO 41999                                                               
 4195 CONTINUE                                                                  
      CALL PSTM95                                                               
      GO TO 41999                                                               
 4196 CONTINUE                                                                  
      CALL PSTM96                                                               
      GO TO 41999                                                               
 4197 CONTINUE                                                                  
      CALL PSTM97                                                               
      GO TO 41999                                                               
 4198 CONTINUE                                                                  
      CALL PSTM98                                                               
      GO TO 41999                                                               
 4199 CONTINUE                                                                  
      CALL PSTM99                                                               
41999 CONTINUE                                                                  
C                                                                               
C     4.2 CHECK FOR PK LESS THAN REQUIRED VALUE.                                
C                                                                               
C***********************************************************************        
      IF (PK(ISLOT) .LT. PKCHK(ISLOT)) IFAIL(ISLOT) = 31                        
C                                                                               
C                                                                               
C                      **************                                           
C                      * PWSMSL 5.0 *                                           
C                      **************                                           
C                                                                               
C                      END OF RUN                                               
C                                                                               
C     5.1 ENTRY POINT FOR FAILURE OR POST FLIGHT TERMINATION.                   
C                                                                               
C***********************************************************************        
 5100 CONTINUE                                                                  
      TOF(ISLOT) = FTIME                                                        
C                                                                               
C     5.2 ENTRY POINT FOR LXTERM TERMINATION.                                   
C         REINITIALIZE FLAGS:                                                   
C                 LWDONE FOR NON-EW SIMULATIONS                                 
C                 LEWWDN FOR EW SIMULATIONS                                     
C                 LREENT(ILBASE+3) = LINIT = INTIALIZATION FLAG                 
C                 LDRCOS TO INDICATE DCML AND DCMT NEEDED UPON                  
C                    INITIALIZATION                                             
C                                                                               
C***********************************************************************        
 5200 CONTINUE                                                                  
      IF ( .NOT. LEWSIM) THEN                                                   
       LWDONE(ISLOT) = .TRUE.                                                   
      ELSE                                                                      
       LEWWDN(ISLOT) = .TRUE.                                                   
      END IF                                                                    
C                                                                               
      LREENT(ILBASE + 3) = .TRUE.                                               
      LDRCOS(ISLOT) = .TRUE.                                                    
C                                                                               
C                                                                               
C                        ***************                                        
C                        * PWSMSL  6.0 *                                        
C                        ***************                                        
C                                                                               
C                   RETURN TO CALLING PROGRAM                                   
C                                                                               
C***********************************************************************        
 6000 CONTINUE                                                                  
      RETURN                                                                    
C                                                                               
C     IFAIL ERROR CODES                                                         
C_______________________________________________________________________        
C                                                                               
C     0  SUCCESSFUL FLIGHT                                                      
C     1  EXCESSIVE LAG HEADING                                                  
C     2  EXCESSIVE LEAD HEADING                                                 
C     3  INSIDE MINIMUM RANGE                                                   
C     4  OUTSIDE MAXIMUM RANGE                                                  
C     5  INSUFFICIENT MISSILE VELOCITY                                          
C     6  GIMBAL LIMIT EXCEEDED                                                  
C     7  SEEKER LOST LOCK - EXCESSIVE LOS RATE                                  
C     8  EXCEEDED MISSILE MANUEVER CAPABILITY                                   
C     9  INTERCEPTOR RADAR NOT LOCKED AT LAUNCH                                 
C    10  INSUFFICIENT CLOSING VELOCITY AT LAUNCH                                
C    11  SEAM TONE ABSENT (TRAINING SIDEWINDER)                                 
C    12  SENSOR MASKED BY TERRAIN                                               
C    13  MISSILE ACQUIRED SUN                                                   
C    14  LAUNCHER RADAR BROKE LOCK                                              
C        LAUNCHER RADAR OUTSIDE GIMBAL LIMITS                                   
C    15  REPLICA SENSOR DEFEATED                                                
C    16  INTERCEPT TIME LESS THAN SAFE ARMING                                   
C    17  INADEQUATE MISSILE SETTLING TIME                                       
C    18  EXCEEDED ALLOWABLE MISS DISTANCE                                       
C    20  EXCEEDED MAXIMUM FLIGHT TIME                                           
C    23  SEAM ANGLE OR TONE NOT AVAILABLE/INCORRECT                             
C    24  IR SIGNAL STRENGTH ADVERSELY AFFECTED SEEKER PER-                      
C        FORMANCE AT LAUNCH                                                     
C    26  POSSIBLE CLUTTER                                                       
C    27  RATE OF CHANGE OF MISSILE CLOSING VELOCITY                             
C        TOO LARGE FOR MISSILE TO TRACK DOPPLER                                 
C    28  WIDE DOPPLER GATE SELECTED (RADAR MISSILES)                            
C    29  INSUFFICIENT CLOSING RATE                                              
C    30  DOGFIGHT MODE IMPROPERLY SET                                           
C    31  WEAPON PK < PKCHK                                                      
C    32  NO IR TARGET CAPABILITY IN FRONT HEMISPHERE                            
C    33  IR SIGNAL STRENGTH ADVERSELY AFFECTED SEEKER PER-                      
C        FORMANCE DURING FLIGHT                                                 
C    34  HIGH LAUNCHER ANGLE OF ATTACK/SIDESLIP ADVERSELY                       
C        AFFECTED MISSILE PERFORMANCE                                           
C    35  INCORRECT OR OUT OF RANGE INPUT                                        
C    36  OUTSIDE MISSILE SEEKER RANGE                                           
C    37  INSUFFICIENT LEAD HEADING                                              
C    38  SEEKER FOV EXCEEDED                                                    
C    39  EXCESSIVE ANGLE OFF TAIL                                               
C    41  EXCEED LAUNCHER G LIMIT                                                
C    42  CONTROL BURNT OUT                                                      
C    43  RADAR STATUS (RADAR TURNED OFF DURING FLIGHT)                          
C    44  MINIMUM ANGLE WITH HORIZON ATTAINED                                    
C    45  MISSILE INTERCEPTED GROUND                                             
C    47  MISSILE MODEL INVALID                                                  
C    48  SENSOR ELEVATION GIMBAL LOCK                                           
C    49  ROLL GYRO GIMBAL LOCK                                                  
C 50-60  RESERVED FOR FUTURE USE                                                
C    61  SENSOR KILLED BEFORE WEAPON INTERCEPT                                  
C    62  NO TARGET, NOT GENERATED IN WEAPON CPU                                 
C    63  SIMULATION NOT AVAILABLE                                               
C    64  MISSILE FAILED TO LEAVE RAIL                                           
C    65  OUT OF AIM7 MISSILES                                                   
C    66  OUT OF AIM9 MISSILES                                                   
C    67  TARGET AIRCRAFT HAS ALREADY BEEN SCORED DEAD                           
C        WHEN FIGHTER SHOOTS                                                    
C    68  TARGET IS SCORED DEAD AFTER FIGHTER SHOOTS                             
C        BUT BEFORE MISSILE INTERCEPTS                                          
C    69  AIM9 SHOT IS ATTEMPTED WHEN SYSTEM DETECTS                             
C        NO COOLANT HAS BEEN PRESENT                                            
C    70  AIM7 MISSILE TERMINATED WHEN TARGET CEASES TO BE                       
C        ILLUMINATED BECAUSE FIGHTER IS SUBSEQUENTLY SCORED                     
C        DEAD OR CHANGES ILLUMINATION MODE                                      
C    71  SUFFICIENT TONE PRESENT; BUT NO TARGET AIRCRAFT DETECTED               
C    72  TONE BELOW THRESHOLD WHEN TARGET AIRCRAFT AVAILABLE                    
C                                                                               
C***********************************************************************        
C                                                                               
C     IERROR CODES                                                              
C_______________________________________________________________________        
C                                                                               
C     0  NO ERROR                                                               
C     1  ATTEMPT TO RUN NON-LOADED MISSILE TYPE                                 
C     2  ATTEMPT TO RUN NON-EXISTENT MISSILE TYPE                               
C     3  ATTEMPT TO RUN ILLEGAL SLOT NUMBER                                     
C     4  WARNING : NLOOPS.LE.0. -- RESET TO 1                                   
C     5  EXTERNAL TERMINATION                                                   
C                                                                               
C***********************************************************************        
C                                                                               
C                                                                               
C     END OF MODULE PWSMSL      CLASSIFICATION: UNCLASSIFIED                    
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
C                                                                               
      END                                                                       
C ** $INSKIP ALL                                                                
      SUBROUTINE MPROLL(TR,TI,DSC,RR,RI,SVRR,SVRI)                              
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     SINGULARITY-PROTECTED TILT-INDUCED ROLL                                   
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)mproll.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:51',                                          
     3  CHGDATE  = '1/8/93 12:17:30',                                           
     4  FPATHN   = '/range/lib/msl/s.mproll.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O  UNITS   DEFINITION                                
C                                                                               
C DSC     REAL     -     X -    -    QUATERNION DISCRIMINANT                    
C RI      REAL     -     - X    -    QUATERNION IMAGINARY PIECE OF ROLL         
C RR      REAL     -     - X    -    QUATERNION REAL PIECE OF ROLL              
C SVRI    REAL     -     X X    -    SAVED VALUE OF RI                          
C SVRR    REAL     -     X X    -    SAVED VALUE OF RR                          
C TEMPA   REAL     -     - -    -    TEMPORARY WORKING VARIABLE                 
C TEMPB   REAL     -     - -    -    TEMPORARY WORKING VARIABLE                 
C TI      REAL     -     X -    -    QUATERNION IMAGINARY PIECE OF TILT         
C TR      REAL     -     X -    -    QUATERNION REAL PIECE OF TILT              
C                                                                               
C**********************************************************************         
C                                                                               
C     1.0 COMPUTES PATH ROLL WHILE PROTECTING AGAINST THE SINGULARITY.          
C         ROLL IS INDUCED BY TILT(TR,TI,DSC) AND OUTPUTS ARE REAL AND           
C         IMAGINARY PARTS OF ROLL(RR,RI) WHICH HAS MAGNITUDE OF 1.0             
C                                                                               
C************************************************************************       
      TEMPA = -DSC * TI                                                         
      IF (ABS(TEMPA).LE.0.9999995) THEN                                         
       TEMPB = SQRT(1.0-TEMPA**2)                                               
       RR = (1.0+TEMPA*TI) / TEMPB                                              
       RI = TEMPA * TR / TEMPB                                                  
       SVRR = RR                                                                
       SVRI = RI                                                                
       RETURN                                                                   
      END IF                                                                    
C                                                                               
C     2.0 IF IN SINGULARITY REGION, USE SAVED ROLL COMPONENTS                   
C                                                                               
C************************************************************************       
      RR = SVRR                                                                 
      RI = SVRI                                                                 
      RETURN                                                                    
C     END OF MODULE MPROLL                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE PCLAPR(TMTOGO,DLRF1,DLRFR,DLRFI,DLVF1,DLVFR,DLVFI,             
     1    ATNF1,ATNFR,ATNFI,R)                                                  
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     ROUTINE CALCULATES POINT-OF-CLOSEST-APPROACH BY EXTRAPOLATION             
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)pclapr.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:51',                                          
     3  CHGDATE  = '1/8/93 12:17:31',                                           
     4  FPATHN   = '/range/lib/msl/s.pclapr.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C ATNF1   REAL   SV2     X -   FT/SEC**2  1ST COMP OF DIFF ACCL, NED COORDS     
C ATNFI   REAL   SV2     X -   FT/SEC**2  IMAG COMP OF DIFF ACCL, NED COORDS    
C ATNFR   REAL   SV2     X -   FT/SEC**2  REAL COMP OF DIFF ACCL, NED COORDS,   
C DLRF1   REAL   SV2     X X      FT      1ST COMP OF DIF RANGE IN NED COORD    
C DLRFI   REAL   SV2     X X      FT      IMAG COMP OF DIF RANGE IN NED COORD   
C DLRFR   REAL   SV2     X X      FT      REAL COMP OF DIF RANGE IN NED COORD   
C DLVF1   REAL   SV2     X -    FT/SEC    1ST COMP OF DIF VELOCITY IN FIXED     
C                                         COORDINATES                           
C DLVFI   REAL   SV2     X -    FT/SEC    IMAG COMP OF DIF VELOCITY IN FIXED    
C                                         COORDINATES                           
C DLVFR   REAL   SV2     X -    FT/SEC    REAL COMP OF DIF VELOCITY IN FIXED    
C                                         COORDINATES                           
C R       REAL   SV2     - X      FT      RANGE BETWEEN TARGET AND MISSILE      
C TEMPA   REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C TEMPB   REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C TEMPC   REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C TMTOGO  REAL   SV2     X X      SEC     TIME-TO-GO TO CLOSEST APPROACH        
C WORKBI  REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C WORKBR  REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C                                                                               
C***********************************************************************        
C                                                                               
C   EXTRAPOLATE POSITION BY TIME TO GO.                                         
C                                                                               
C***********************************************************************        
      TEMPC = 0.5 * TMTOGO                                                      
      DLRF1 = DLRF1 + TMTOGO * (DLVF1+TEMPC*ATNF1)                              
      DLRFR = DLRFR + TMTOGO * (DLVFR+TEMPC*ATNFR)                              
      DLRFI = DLRFI + TMTOGO * (DLVFI+TEMPC*ATNFI)                              
C                                                                               
C      FIND NEW TIME-TO-GO (TEMPA) , CORRECT FINAL                              
C      POSITION AND FIND MISS DISTANCE                                          
C                                                                               
C***********************************************************************        
      TEMPB = DLVF1 + TMTOGO * ATNF1                                            
      WORKBR = DLVFR + TMTOGO * ATNFR                                           
      WORKBI = DLVFI + TMTOGO * ATNFI                                           
      TEMPC = TEMPB ** 2 + WORKBR ** 2 + WORKBI ** 2                            
      TEMPA = -(DLRF1*TEMPB+DLRFR*WORKBR+DLRFI*WORKBI) / TEMPC                  
      DLRF1 = DLRF1 + TEMPA * TEMPB                                             
      DLRFR = DLRFR + TEMPA * WORKBR                                            
      DLRFI = DLRFI + TEMPA * WORKBI                                            
      R = SQRT(DLRF1**2+DLRFR**2+DLRFI**2)                                      
      TMTOGO = TMTOGO + TEMPA                                                   
      RETURN                                                                    
C     END OF MODULE PCLAPR                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE POINTM(IBMB,DELTAX,DELTAY,THTIMP,VXIMPC,VYIMPC,ITGTYP,         
     1    SINTGT,COSTGT,SHLDAN,SHLDIS,LBLAST,IBMBCD,PKBOMB)                     
C ** $INLINE RMAEM,*                                                            
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C*****************************************************************************  
C                                                                               
C      THIS SUBROUTINE CALCULATES THE PROBABILITY OF KILL FOR A                 
C      POINT TARGET WITH POSSIBLE SHIELDING.                                    
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)pointm.f        5.4',                                   
     2  RTVDATE  = '3/24/95 14:58:52',                                          
     3  CHGDATE  = '1/8/93 12:17:32',                                           
     4  FPATHN   = '/range/lib/msl/s.pointm.f')                                 
C                                                                               
C************************************************************************       
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME    TYPE   COMMON   I/O     UNITS                      DEFINITION        
C                                                                               
C AMAE      R               -       RAD      MEAN AREA OF EFFECTIVENESS         
C                                            (BLAST OR FRAGMENTION)             
C ARATIO    R               -        -       SCALING VALUE FOR DAMAGE           
C                                            RADIUS                             
C ARGTP     R               -        1/FT    TEMPORARY ARGUMENT                 
C                                            IN PK CALCULATION                  
C COSPSI    R               -        -       COSINE BETWEEN TARGET TO           
C                                            IMPACT AND SHLDIR                  
C COSSHL    R               -        -       COSINE OF HALF ANGLE OF SHIELDING  
C COSTGT    R               -        -       COSINE OF SHLDIR                   
C DELR      R               -        FT      DISTANCE BETWEEN TARGET AND IMPACT 
C DELRSQ    R               -      FT**2     DELR**2                            
C DELTAX    R               I        FT      RELATIVE EAST DIMENSION OF         
C                                            TARGET TO BOMB IMPACT POINT        
C DELTAY    R               I        FT      RELATIVE NORTH DIMENSION OF        
C                                            TARGET TO BOMB IMPACT POINT        
C DELXSQ    R               -       FT**2    DELTAX SQUARED                     
C DELYSQ    R               -       FT**2    DELTAY SQUARED                     
C DENOM     R               -         -      TEMPORARY VARIABLE                 
C IBMB      I               I         -      BOMB CODE WORKING VARIABLE         
C IBMBCD    I               O         -      BOMB SCORING CODE                  
C ITGTYP    I               I         -      TARGET TYPE                        
C LBLAST    L               I         -      TRUE IF TARGET IS AFFECTED         
C                                            BY BLAST (NOT FRAGMENTATION)       
C PKBOMB    R               O         -      ACCUMULATED PROBABILITY OF         
C                                            KILL                               
C RPI       R               -        RAD     RECIPROCAL OF PI                   
C SHLDAN    R               I        DEG     HALF ANGLE OF THE SHIELDED         
C                                            SECTOR(0-180)                      
C SHLDIS    R               I        FT      DISTANCE FROM TARGET TO            
C                                            REVETMENT                          
C SINTGT    R               -         -      SINE OF SHLDIR                     
C THTIMP    R               I        DEG     IMPACT ANGLE BETWEEN BOMB          
C                                            TRAJECTORY AND THE LOCAL           
C                                            TERRAIN                            
C VXIMPC    R               I       FT/SEC   BOMB VELOCITY AT IMPACT, EAST      
C VYIMPC    R               I       FT/SEC   BOMB VELOCITY AT IMPACT, NORTH     
C WRRSQ     R               -       FT**2    WEAPON DAMAGE RADIUS IN RANGE      
C                                            DIRECTION SQUARED                  
C WRSQ      R               -       FT**2    WEAPON DAMAGE RADIUS SQUARED       
C                                                                               
C*****************************************************************************  
C                                                                               
      LOGICAL LBLAST                                                            
      INTEGER IBMBCD, IBMB, ITGTYP                                              
      REAL DEGRAD, RPI, SHLDAN, DELRSQ, DELTAX, DELTAY, SHLDIS, DELR,           
     &    SINTGT, COSPSI, COSTGT, COSSHL,  THTIMP, PKBOMB, DENOM,               
     &    VXIMPC, VYIMPC, WRRSQ, ARGTP, DELXSQ, DELYSQ, AMAE, ARATIO,           
     &    WRSQ                                                                  
C                                                                               
      DATA RPI /0.3183098/                                                      
      DATA DEGRAD /.01745329/                                                   
C                                                                               
C                    ***************                                            
C                    * POINTM  1.0 *                                            
C                    ***************                                            
C                                                                               
C      1.0  DETERMINE IF POINT TARGET SHIELDED, IF NOT GO TO 1300               
C                                                                               
C      1.1  DETERMINE IF IMPACT WITHIN SHIELDING                                
C                                                                               
C*************************************************************************      
      DELRSQ = DELTAX ** 2 + DELTAY ** 2                                        
      IF (SHLDAN.GE.1.0E-3) THEN                                                
       DELR = SQRT(DELRSQ)                                                      
       IF (DELR.GE.SHLDIS) THEN                                                 
C                                                                               
C***************************************************************************    
C      1.2  DETERMINE IF SHIELD PROTECTS TARGET FROM IMPACT POINT               
C NOTE:     THE SHIELD DIRECTION IS DEFINED AS THE ANGLE CLOCK-WISE             
C           FROM NORTH, TO THE LINE SEGMENT JOINING TARGET AND CENTER OF        
C           SHIELD (LINE FROM TARGET TO SHIELD).                                
C           THE COSPSI VALUE IS OBTAINED BY COORDINATE TRANSFORMATION           
C           FROM ENU TO SHLDIR                                                  
C*************************************************************************      
         COSPSI = (DELTAX*SINTGT + DELTAY*COSTGT) / DELR                        
         COSSHL = COS(SHLDAN*DEGRAD)                                            
         IF (COSPSI.GE.COSSHL) THEN                                             
C                                                                               
           IBMBCD = 10                                                          
           RETURN                                                               
         END IF                                                                 
       END IF                                                                   
      END IF                                                                    
C                                                                               
C     1.3  CALL FUNCTION RMAEM TO FIND THE MEAN AREA OF EFFECTIVENESS           
C          OF THE BOMB IMPACT AGAINST A PARTICULAR TARGET                       
C                                                                               
C                                                                               
C          IF AMAE = -1, NO DATA AVAILABLE:  PKBOMB = 2.0                       
C                                            IBMBCD = 7                         
C*************************************************************************      
      AMAE = RMAEM(IBMB,ITGTYP,THTIMP)                                          
      IF (AMAE.LE.-0.1) THEN                                                    
       IBMBCD = 7                                                               
       PKBOMB = 2.0                                                             
       RETURN                                                                   
      END IF                                                                    
C                                                                               
C     1.4 BRANCH IF BLAST AFFECTED TARGET.                                      
C                                                                               
C*************************************************************************      
      IF (.NOT.LBLAST) THEN                                                     
C                                                                               
C                    ***************                                            
C                    * POINTM  2.0 *                                            
C                    ***************                                            
C                                                                               
C     2.0  DETERMINE PROBABILITY OF KILL FOR FRAGMENTATION AFFECTED             
C          TARGETS.                                                             
C                                                                               
C     2.1  CALCULATIONS FOR FOR FRAGMENTATION AFFECTED TARGETS.                 
C                                                                               
C************************************************************************       
       IF (AMAE.LT.1.0E-5) RETURN                                               
       DENOM = VXIMPC ** 2 + VYIMPC ** 2                                        
       IF (DENOM.LE.1.0E-5) THEN                                                
         WRRSQ = AMAE * RPI                                                     
         ARGTP = DELRSQ / WRRSQ                                                 
       ELSE                                                                     
         DELXSQ = (DELTAX*VXIMPC + DELTAY*VYIMPC) ** 2 / DENOM                  
         DELYSQ = (DELTAY*VXIMPC - DELTAX*VYIMPC) ** 2 / DENOM                  
         ARATIO = 0.30                                                          
         IF (THTIMP.GT.29) ARATIO = 1.0 - 0.8 * COS(THTIMP*DEGRAD)              
         WRRSQ = AMAE * ARATIO * RPI                                            
         ARGTP = (DELXSQ + DELYSQ*ARATIO**2) / WRRSQ                            
       END IF                                                                   
C                                                                               
       IF (ARGTP.LT.5.116) THEN                                                 
         PKBOMB = EXP(-ARGTP)                                                   
         IBMBCD = 5                                                             
       ELSE                                                                     
          PKBOMB = 0.0                                                          
       END IF                                                                   
       RETURN                                                                   
      END IF                                                                    
C************************************************************************       
C                                                                               
C                    ***************                                            
C                    * POINTM  3.0 *                                            
C                    ***************                                            
C                                                                               
C     3.0  CALCUALATIONS FOR BLAST AFFECTED TARGETS                             
C                                                                               
C********************************************************************           
      WRSQ = (AMAE*RPI)                                                         
      IF (DELRSQ.GT.WRSQ) RETURN                                                
      PKBOMB = 1.0                                                              
      IBMBCD = 9                                                                
C                                                                               
      RETURN                                                                    
C     END OF MODULE POINTM                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      FUNCTION PRSRAT(H,DTH,VFI)                                                
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C**********************************************************************         
C                                                                               
C     CALCULATES ALT/SEA-LEVEL ATMOSPHERIC STATIC PRESSURE RATIO                
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)prsrat.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:52',                                          
     3  CHGDATE  = '1/8/93 12:17:33',                                           
     4  FPATHN   = '/range/lib/msl/s.prsrat.f')                                 
C                                                                               
C**********************************************************************         
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C DTH     REAL   SV2     X -      SEC     ONE HALF DT                           
C H       REAL   SV2     X -       FT     MISSILE ALTITUDE                      
C TEMPA   REAL    -      - -       -      TEMPORARY WORKING VARIABLE            
C TEMPB   REAL    -      - -       -      TEMPORARY WORKING VARIABLE            
C PRSRAT  REAL    -      - X       -      ATMOSPHERIC PRESSURE RATIO            
C                                         (PRESSURE AT ALTITUDE/                
C                                          PRESSURE AT SEA LEVEL)               
C VFI     REAL   SV2     X -     FT/SEC   IMAG COMP OF MSL VELOCITY IN          
C                                         FIXED COORDINATES                     
C                                                                               
C**********************************************************************         
C                                                                               
C     1.0 COMPUTE ATMOSPHERIC PRESSURE RATIO                                    
C                                                                               
C**********************************************************************         
      TEMPA = H + VFI * DTH                                                     
      IF (TEMPA.LE.50000.) THEN                                                 
       TEMPB = ((4.848465E-15*TEMPA+1.708091E-10)*TEMPA+1.835278E-5) *          
     1      TEMPA + 1.0                                                         
      ELSE                                                                      
       TEMPB = ((8.708569E-15*TEMPA-5.306787E-10)*TEMPA+5.883669E-5) *          
     1      TEMPA + 0.243958                                                    
      END IF                                                                    
      PRSRAT = (1.0/TEMPB) ** 2                                                 
      RETURN                                                                    
C     END OF MODULE PRSRAT                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      FUNCTION PWSTRK(K,X)                                                      
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C    PWSTRK IS USED TO COMPUTE AUTOPILOT GAIN AND TIME CONSTANT FOR             
C    MISSILE TYPES 102 AND 105.                                                 
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)pwstrk.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:53',                                          
     3  CHGDATE  = '1/8/93 12:17:37',                                           
     4  FPATHN   = '/range/lib/msl/s.pwstrk.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS     DEFINITION                            
C                                                                               
C AX      REAL     -     - -      -       CURVE FIT COEFFICIENT                 
C BX      REAL     -     - -      -       CURVE FIT COEFFICIENT                 
C CX      REAL     -     - -      -       CURVE FIT COEFFICIENT                 
C DX      REAL     -     - -      -       CURVE FIT COEFFICIENT                 
C EX      REAL     -     - -      -       CURVE FIT COEFFICIENT                 
C K       INT      -     X -      -       ARRAY INDEX                           
C X       REAL     -     X -      -       INDEPENDENT VARIABLE                  
C                                                                               
C***********************************************************************        
      DIMENSION AX(24), BX(24), CX(24), DX(24), EX(24)                          
C                                                                               
      DATA AX /1048., 806.4, 1753., 1534., 1260., 2110., -1120., -5387.,        
     1    -241.2, -3434., 1243., -1078., -324.9, -1095., -976.1, -1062.,        
     2    -503., 33.79, -1985., -3603., -1855., -2606., -531.5, -1047./         
C                                                                               
      DATA BX / -272.3, -231.8, -488.7, -443.5, -352.3, -594.7, 271.7,          
     1    1433., 2.554, 848.1, -390.2, 235.1, 84.07, 238.8, 292.9, 252.,        
     2    173.3, -15.8, 456.8, 900.5, 443., 612.8, 115.9, 222.7/                
C                                                                               
      DATA CX /28.66, 28.52, 51.76, 49.99, 37.93, 63.56, -17.59, -129.7,        
     1    10.65, -68.45, 46.32, -13.88, -8.569, -19.68, -32.24, -24.06,         
     2    -22.22, -2.063, -39.73, -85.07, -41.14, -55.38, -13.75,               
     3    -22.12/                                                               
C                                                                               
      DATA DX / -1.004, -1.061, -2.072, -2.013, -1.498, -2.559, 0.8094,         
     1    5.555, -0.4927, 2.789, -1.891, 0.7065, 1.292, 1.611, 2.307,           
     2    1.854, 1.887, 1.041, 2.423, 4.421, 2.517, 3.028, 1.495, 1.777/        
C                                                                               
      DATA EX /0.01671, 0.02038, 0.03414, 0.03593, 0.02565, 0.0444,             
     1    -0.006575, -0.07806, 0.01418, -0.03372, 0.03376, -0.005087,           
     2    -0.00485, -0.007658, -0.02112, -0.01281, -0.01522, -0.002121,         
     3    -0.01993, -0.05186, -0.02213, -0.02869, -0.008517, -0.01173/          
C                                                                               
      PWSTRK = ((((EX(K)*X+DX(K)) *X+CX(K)) *X+BX(K)) *X+AX(K)) / X**3          
C                                                                               
      RETURN                                                                    
C     END OF MODULE PWSTRK                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      REAL FUNCTION RMAEM(IBMB,ITGTYP,THTIMP)                                   
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C*****************************************************************************  
C                                                                               
C      THIS SUBROUTINE CALCULATES THE BOMB (OR MISSILE) BLAST'S MEAN            
C      AREA OF EFFECTIVENESS.                                                   
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)rmaem.f 5.5',                                           
     2  RTVDATE  = '3/24/95 14:59:03',                                          
     3  CHGDATE  = '1/8/93 12:17:40',                                           
     4  FPATHN   = '/range/lib/msl/s.rmaem.f')                                  
C                                                                               
C************************************************************************       
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME    TYPE   COMMON   I/O     UNITS      DEFINITION                        
C                                                                               
C BRKPT    R                -      FT**2     THE Y-INTERCEPT FOR A              
C                                            PARTICULAR IMPACT ANGLE BREAK      
C                                            POINT                              
C DELT     R                -        -       A RATIO BETWEEN THE LOWER          
C                                            BREAK POINT OF THE IMPACT          
C                                            ANGLE AND THE IMPACT ANGLE         
C                                            WITH THE TWO BREAK POINTS          
C IBMB     I                I        -       BOMB CODE WORKING VARIABLE         
C INDEX    I                -        -       BREAK POINT INDEX FOR THE          
C                                            IMPACT ANGLE                       
C ITGTYP   I                I        -       TARGET TYPE                        
C ITRGT    I                -        -       TARGET TYPE WORKING VARIABLE       
C RINDER   R                -        -       REAL VALUE FOR A BREAK POINT       
C RMAEM    R                O      FT**2     MEAN AREA OF EFFECTIVENESS         
C SLOPE    R                -    FT**2/DEG   THE SLOPE FOR A PARTICULAR         
C                                            IMPACT ANGLE BREAK POINT           
C STBL82   R                -    FT**2/DEG   SLOPE TABLE FOR AREA OF MEAN       
C                                            EFFEVTIVENESS DEPENDING ON         
C                                            BOMB TYPE, TARGET TYPE AND         
C                                            IMPACT ANGLE                       
C STBL83   R                -    FT**2/DEG   SLOPE TABLE FOR AREA OF MEAN       
C                                            EFFECTIVENESS DEPENDING ON         
C                                            BOMB TYPE, TARGET TYPE AND         
C                                            IMPACT ANGLE                       
C STBL84   R                -    FT**2/DEG   SLOPE TABLE FOR AREA OF MEAN       
C                                            EFFEVTIVENESS DEPENDING ON         
C                                            BOMB TYPE, TARGET TYPE AND         
C                                            IMPACT ANGLE                       
C STBL20   R                -    FT**2/DEG   SLOPE TABLE FOR AREA OF MEAN       
C                                            EFFEVTIVENESS DEPENDING ON         
C                                            BOMB TYPE, TARGET TYPE AND         
C                                            IMPACT ANGLE                       
C STBL24   R                -    FT**2/DEG   SLOPE TABLE FOR AREA OF MEAN       
C                                            EFFEVTIVENESS DEPENDING ON         
C                                            BOMB TYPE, TARGET TYPE AND         
C                                            IMPACT ANGLE                       
C TBL82    R                -      FT**2     Y-INTERCEPT TABLE FOR AREA OF      
C                                            MEAN EFFECTIVENESS DEPENDING       
C                                            ON BOMB TYPE, TARGET TYPE AND      
C                                            IMPACT ANGLE                       
C TBL83    R                -      FT**2     Y-INTERCEPT TABLE FOR AREA OF      
C                                            MEAN EFFECTIVENESS DEPENDING       
C                                            ON BOMB TYPE, TARGET TYPE AND      
C                                            IMPACT ANGLE                       
C TBL84    R                -      FT**2     Y-INTERCEPT TABLE FOR AREA OF      
C                                            MEAN EFFECTIVENESS DEPENDING       
C                                            ON BOMB TYPE, TARGET TYPE AND      
C                                            IMPACT ANGLE                       
C TBL20    R                -      FT**2     Y-INTERCEPT TABLE FOR AREA OF      
C                                            MEAN EFFECTIVENESS DEPENDING       
C                                            ON BOMB TYPE, TARGET TYPE AND      
C                                            IMPACT ANGLE                       
C TBL24    R                -      FT**2     Y-INTERCEPT TABLE FOR AREA OF      
C                                            MEAN EFFECTIVENESS DEPENDING       
C                                            ON BOMB TYPE, TARGET TYPE AND      
C                                            IMPACT ANGLE                       
C THTIMP   R                I       DEG      IMPACT ANGLE BETWEEN BOMB          
C                                            TRAJECTORY AND THE LOCAL           
C                                            TERRAIN                            
C                                                                               
C*****************************************************************************  
C                                                                               
      INCLUDE 'ECEWPN.PAR'                                                             
C                                                                               
      DIMENSION TBL82(6,MXTTYP - 4), STBL82(6,MXTTYP - 4)                       
      DIMENSION TBL83(6,MXTTYP - 4), STBL83(6,MXTTYP - 4)                       
      DIMENSION TBL84(6,MXTTYP - 4), STBL84(6,MXTTYP - 4)                       
      DIMENSION TBL20(6,MXTTYP - 4), STBL20(6,MXTTYP - 4)                       
      DIMENSION TBL24(6,MXTTYP - 4), STBL24(6,MXTTYP - 4)                       
C                                                                               
C     Y - INTERCEPT DATA FOR IBMB = 1                                           
C                                                                               
C            00        15        30        45        60        75               
C                                                                               
      DATA ((TBL82(J,I), J = 1,6), I = 1,19) /                                  
     1    50400.0,  46900.0,  50300.0,  59900.0,  75600.0, 118700.0,            
     2    57700.0,  57700.0,  62500.0,  65800.0,  86400.0, 126400.0,            
     3     1664.5,   1664.5,   2356.5,   2880.0,   3485.6,   3732.0,            
     5     6480.0,   6230.0,   6670.0,   7090.0,   9010.0,  13700.0,            
     6     4940.0,   4840.0,   4940.0,   5140.0,   6000.0,   8140.0,            
     7     2910.0,   2910.0,   2970.0,   3020.0,   3920.0,   6020.0,            
     8      774.0,    774.0,    515.0,    423.0,    366.0,    327.0,            
     9    63400.0,  59800.0,  64500.0,  67800.0,  90600.0, 137800.0,            
     A    47700.0,  47700.0,  52300.0,  55000.0,  72100.0, 103400.0,            
     B    26400.0,  25700.0,  30100.0,  33200.0,  47200.0,  72600.0,            
     C    23200.0,  23200.0,  25800.0,  28800.0,  35600.0,  48600.0,            
     F        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     G        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     H    51900.0,  51900.0,  53500.0,  55100.0,  56750.0,  58350.0,            
     I    27800.0,  27800.0,  30700.0,  34300.0,  38800.0,  44700.0,            
     J        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     K        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     L     1980.0,   1980.0,   2000.0,   2100.0,   2610.0,   2550.0,            
     M    11700.0,  11700.0,  11700.0,  11700.0,  11700.0,  11700.0/            
      DATA ((TBL82(J,I), J = 1,6), I = 20,MXTTYP - 4)/                          
     O     2680.0,   2850.0,   3130.0,   3770.0,   4740.0,   5570.0,            
     P     3130.0,   3400.0,   3510.0,   4280.0,   5370.0,   6490.0,            
     Q    26200.0,  25400.0,  26100.0,  30200.0,  39900.0,  63400.0,            
     R    19000.0,  18700.0,  19200.0,  21900.0,  28500.0,  40300.0,            
     S     5410.0,   5390.0,   5500.0,   5800.0,   6300.0,   5550.0/            
C                                                                               
C     SLOPE DATA FOR IBMB = 1                                                   
C                                                                               
      DATA ((STBL82(J,I), J = 1,6), I = 1,19) /                                 
     1    -233.33,   226.67,   640.00,  1046.67,  2873.33,   933.33,            
     2       0.00,   320.00,   220.00,  1373.33,  2666.67,  7360.00,            
     3       0.00,    46.13,    34.90,    40.37,    16.37,     0.00,            
     5     -16.67,    29.33,    28.00,   128.00,   312.67,   980.00,            
     6      -6.67,     6.67,    13.33,    57.33,   142.67,   450.67,            
     7       0.00,     4.00,     3.33,    60.00,   140.00,   598.67,            
     8       0.00,   -17.27,    -6.13,    -3.80,    -2.60,     -.87,            
     9    -240.00,   313.33,   220.00,  1520.00,  3146.67,  8866.67,            
     A       0.00,   306.67,   180.00,  1140.00,  2086.67,  6860.00,            
     B     -46.67,   293.33,   206.67,   933.33,  1693.33,  5713.33,            
     C       0.00,   173.33,   200.00,   453.33,   866.67,  1733.33,            
     F        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     G        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     H       0.00,   106.66,   106.66,   110.00,   106.66,   103.33,            
     I       0.00,   193.33,   240.00,   300.00,   393.33,   533.33,            
     J        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     K        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     L       0.00,     1.33,     6.66,    34.00,    -4.00,     0.00,            
     M       0.00,     0.00,     0.00,     0.00,     0.00,     0.00/            
      DATA ((STBL82(J,I), J = 1,6), I = 20,MXTTYP - 4)/                         
     O      11.33,    18.66,    42.66,    64.66,    55.33,   -85.33,            
     P      18.00,     7.33,    51.33,    72.66,    74.66,  -143.33,            
     Q     -53.33,    46.66,   273.33,   646.66,  1566.66,  -280.00,            
     R     -20.00,    33.33,   180.00,   440.00,   786.66,  -460.00,            
     S      -1.33,     7.33,    20.00,    33.33,   -50.00,   -27.33/            
C                                                                               
C    Y - INTERCEPT DATA FOR IBMB = 2                                            
C                                                                               
C            00        15        30        45        60        75               
C                                                                               
      DATA ((TBL83(J,I), J = 1,6), I = 1,19) /                                  
     1    73200.0,  71900.0,  77000.0,  89800.0, 113700.0, 188000.0,            
     2    85800.0,  85800.0,  91600.0, 112000.0, 126400.0, 187100.0,            
     3     2028.5,   2028.5,   2763.0,   3448.5,   4128.5,   4526.0,            
     5    11500.0,  11300.0,  12000.0,  14000.0,  16000.0,  23600.0,            
     6     8610.0,   8560.0,   8830.0,   9710.0,  10600.0,  14200.0,            
     7     4570.0,   4570.0,   4660.0,   5530.0,   6790.0,  10500.0,            
     8      804.0,    804.0,    539.0,    445.0,    394.0,    353.0,            
     9   100400.0,  95300.0, 100900.0, 124600.0, 141700.0, 216700.0,            
     A    76400.0,  76400.0,  82400.0,  97200.0, 116100.0, 171600.0,            
     B    44600.0,  44100.0,  50200.0,  63200.0,  79900.0, 126100.0,            
     C    41000.0,  41000.0,  44700.0,  52100.0,  64500.0,  87400.0,            
     F        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     G        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     H    63250.0,  63250.0,  67000.0,  70750.0,  74550.0,  78300.0,            
     I    33700.0,  33700.0,  37200.0,  41600.0,  47100.0,  54400.0,            
     J        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     K        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     L     3600.0,   3600.0,   3555.0,   3540.0,   4445.0,   5270.0,            
     M    17700.0,  17700.0,  17700.0,  17700.0,   17700.0,  17700.0/           
      DATA ((TBL83(J,I), J = 1,6), I = 20,MXTTYP - 4)/                          
     O     4580.0,   4690.0,   5170.0,   6140.0,   8390.0,  12200.0,            
     P     4370.0,   4860.0,   5390.0,   6620.0,   8300.0,  14800.0,            
     Q    44500.0,  42900.0,  45100.0,  50100.0,  63800.0, 111500.0,            
     R    32300.0,  31600.0,  33300.0,  36000.0,  45500.0,  73400.0,            
     S    10000.0,  10000.0,  10100.0,  10300.0,  11100.0,  11200.0/            
C                                                                               
C     SLOPE DATA FOR IBMB = 2                                                   
C                                                                               
      DATA ((STBL83(J,I), J = 1,6), I = 1,19) /                                 
     1     -86.67,   340.00,   853.33,  1593.33,  4953.33,  4226.67,            
     2       0.00,   386.67,  1360.00,   960.00,  4046.67,  9533.33,            
     3       0.00,    48.96,    45.70,    45.33,    26.50,     0.00,            
     5     -13.33,    46.67,   133.33,   973.33,   506.67,  1400.00,            
     6      -3.33,    18.00,    58.67,    59.33,   240.00,   626.67,            
     7       0.00,     6.00,    58.00,    84.00,   247.33,   806.67,            
     8       0.00,   -17.67,    -6.27,    -3.40,    -2.73,     -.47,            
     9    -340.00,   373.33,  1580.00,  1140.00,  5000.00, 11940.00,            
     A       0.00,   400.00,   986.67,  1260.00,  3700.00,  9606.67,            
     B     -33.33,   406.67,   866.67,  1113.33,  3080.00,  7693.33,            
     C       0.00,   246.67,   493.33,   826.67,  1526.67,  2380.00,            
     F        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     G        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     H       0.00,   250.00,   250.00,   253.33,   250.00,   126.67,            
     I       0.00,   233.33,   293.33,   366.67,   486.67,   653.33,            
     J        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     K        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     L       0.00,    -3.00,    -1.00,    60.33,    55.00,     0.00,            
     M        0.0,      0.0,      0.0,      0.0,      0.0,      0.0/            
      DATA ((STBL83(J,I), J = 1,6), I = 20,MXTTYP - 4)/                         
     O       7.33,    32.00,    64.66,   150.00,   254.00,     0.00,            
     P       8.66,    35.33,    82.00,   112.00,   433.33,  -126.66,            
     Q    -106.66,   146.66,   333.33,   913.33,  3180.00,  2800.00,            
     R     -46.66,   113.33,   180.00,   633.33,  1860.00,  1126.66,            
     S       0.00,     6.66,    13.33,    53.33,     6.66,   -60.00/            
C                                                                               
C    Y - INTERCEPT DATA FOR IBMB = 3                                            
C                                                                               
C            00        15        30        45        60        75               
C                                                                               
      DATA ((TBL84(J,I), J = 1,6), I = 1,19) /                                  
     1   119400.0, 100600.0, 107500.0, 124600.0, 160900.0, 274300.0,            
     2   106300.0, 106300.0, 112400.0, 127600.0, 157400.0, 256900.0,            
     3     2746.5,   2746.5,   3518.5,   4481.0,   5334.0,   5856.0,            
     5    19400.0,  17400.0,  18000.0,  19500.0,  22800.0,  35200.0,            
     6    16300.0,  15400.0,  15600.0,  16300.0,  17700.0,  23000.0,            
     7     6680.0,   6680.0,   6800.0,   7720.0,   9850.0,  17600.0,            
     8      845.0,    845.0,    581.0,    491.0,    437.0,    401.0,            
     9   133000.0, 110700.0, 117900.0, 136000.0, 170300.0, 286000.0,            
     A   101700.0, 101700.0, 106700.0, 121400.0, 150100.0, 243300.0,            
     B    66800.0,  55700.0,  62500.0,  78000.0, 102400.0, 180700.0,            
     C    49800.0,  49800.0,  50300.0,  59300.0,  74700.0, 120700.0,            
     F        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     G        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     H    84600.0,  84600.0,  86150.0,  87650.0,  89150.0,  90650.0,            
     I    36000.0,  36000.0,  43600.0,  51200.0,  58700.0,  66300.0,            
     J        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     K        -1.,      -1.,      -1.,      -1.,      -1.,      -1.,            
     L     4920.0,   4920.0,   5275.0,   5865.0,   6770.0,   6970.0,            
     M    26000.0,  26000.0,  26000.0,  26000.0,  26000.0,  26000.0/            
      DATA ((TBL84(J,I), J = 1,6), I = 20,MXTTYP - 4)/                          
     O     7020.0,   6470.0,   7050.0,   8570.0,  11700.0,  16900.0,            
     P    11500.0,   9790.0,  10800.0,  13400.0,  19100.0,  26900.0,            
     Q    54200.0,  48300.0,  50300.0,  54800.0,  73700.0, 120100.0,            
     R    41400.0,  38900.0,  40100.0,  42700.0,  53300.0,  78600.0,            
     S    18000.0,  18000.0,  18000.0,  18100.0,  18300.0,  18400.0/            
C                                                                               
C     SLOPE DATA FOR IBMB = 3                                                   
C                                                                               
      DATA ((STBL84(J,I), J = 1,6), I = 1,19) /                                 
     1   -1253.33,   460.00,  1140.00,  2420.00,  7560.00,  7566.67,            
     2       0.00,   406.67,  1013.33,  1986.67,  6633.33,  8500.00,            
     3        0.0,    51.46,    64.16,    55.36,    34.80,      0.0,            
     5    -133.33,    40.00,   100.00,   220.00,   826.67,  1266.67,            
     6     -60.00,    13.33,    46.67,    93.33,   353.33,   573.33,            
     7       0.00,     8.00,    61.33,   142.00,   516.67,   573.33,            
     8       0.00,   -17.60,    -6.00,    -3.60,    -2.40,     0.00,            
     9   -1486.67,   480.00,  1206.67,  2286.67,  7713.33, 11986.67,            
     A       0.00,   333.33,   980.00,  1913.33,  6213.33,  8326.67,            
     B    -740.00,   453.33,  1033.33,  1626.67,  5220.00,  7200.00,            
     C       0.00,    33.33,   600.00,  1026.67,  3066.67,  2186.67,            
     F        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     G        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     H       0.00,   103.33,   100.00,   100.00,   100.00,   100.00,            
     I       0.00,   506.67,   506.67,   500.00,   506.67,   506.67,            
     J        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     K        0.0,      0.0,      0.0,      0.0,      0.0,      0.0,            
     L       0.00,    23.67,    39.33,    60.33,    13.33,     0.00,            
     M       0.00,     0.00,     0.00,     0.00,     0.00,     0.00/            
      DATA ((STBL84(J,I), J = 1,6), I = 20,MXTTYP - 4)/                         
     O     -36.66,    38.66,   101.33,   208.66,   346.66,   120.00,            
     P    -114.00,    67.33,   173.33,   380.00,   520.00,   860.00,            
     Q    -393.33,   133.33,   300.00,  1260.00,  3093.33,  3700.00,            
     R    -166.66,    80.00,   173.33,   706.66,  1686.66,  1620.00,            
     S       0.00,     0.00,     6.66,    13.33,     6.66,   -33.33/            
C                                                                               
C     Y - INTERCEPT DATA FOR IBMB = 4                                           
C                                                                               
C            00        15        30        45        60        75               
C                                                                               
      DATA ((TBL20(J,I), J = 1,6), I = 1,19) /                                  
     1     5800.0,   5800.0,   5740.0,   5740.0,   5740.0,   5740.0,            
     2     8030.0,   8030.0,   7960.0,   7960.0,   7960.0,   7960.0,            
     3      374.0,    374.0,    575.0,   1027.0,   1533.0,   1796.0,            
     5     1650.0,   1650.0,   1490.0,   1490.0,   1490.0,   1490.0,            
     6     2000.0,   2000.0,   1710.0,   1690.0,   1690.0,   1690.0,            
     7     1100.0,   1100.0,    880.0,    804.0,    799.0,    799.0,            
     8      756.0,    756.0,    499.0,    404.0,    350.0,    310.0,            
     9     4140.0,   4140.0,   4140.0,   4140.0,   4140.0,   4140.0,            
     A     5920.0,   5920.0,   5920.0,   5920.0,   5920.0,   5920.0,            
     B      304.0,    621.0,   1240.0,   1520.0,   1670.0,   1870.0,            
     C       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     F       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     G       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     H       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     I       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     J       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     K       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     L       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     M       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0/            
      DATA ((TBL20(J,I), J = 1,6), I = 20,MXTTYP - 4)/                          
     O      187.0,    187.0,    187.0,    187.0,    187.0,     187.0,           
     P     1030.0,   1030.0,    763.0,    666.0,    611.0,     611.0,           
     Q     2330.0,   2330.0,   2330.0,   2330.0,   2330.0,    2330.0,           
     R     1780.0,   1780.0,   1780.0,   1780.0,   1780.0,    1780.0,           
     S     1780.0,   1780.0,   1780.0,   1780.0,   1780.0,    1780.0/           
C                                                                               
C     SLOPE DATA FOR IBMB = 4                                                   
C                                                                               
      DATA ((STBL20(J,I), J = 1,6), I = 1,19) /                                 
     1       0.00,    -4.00,     0.00,     0.00,     0.00,     0.00,            
     2       0.00,    -4.67,     0.00,     0.00,     0.00,     0.00,            
     3       0.00,    13.40,    30.13,    33.73,    17.53,     0.00,            
     5       0.00,   -10.67,     0.00,     0.00,     0.00,     0.00,            
     6       0.00,   -19.33,    -1.33,     0.00,     0.00,     0.00,            
     7       0.00,   -14.67,    -5.07,    -0.33,     0.00,     0.00,            
     8       0.00,   -17.13,    -6.33,   -54.00,    -2.66,    -1.47,            
     9       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     A       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     B      21.33,    41.27,    18.67,    10.00,    13.33,     0.00,            
     C       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     F       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     G       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     H       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     I       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     J       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     K       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     L       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     M       0.00,     0.00,     0.00,     0.00,     0.00,     0.00/            
      DATA ((STBL20(J,I), J = 1,6), I = 20,MXTTYP - 4)/                         
     O       0.00,     0.00,     0.00,     0.00,     0.00,      0.00,           
     P       0.00,   -17.80,    -6.47,    -3.67,     0.00,      0.00,           
     Q       0.00,     0.00,     0.00,     0.00,     0.00,      0.00,           
     R       0.00,     0.00,     0.00,     0.00,     0.00,      0.00,           
     S       0.00,     0.00,     0.00,     0.00,     0.00,      0.00/           
C                                                                               
C     Y - INTERCEPT DATA FOR IBMB = 5                                           
C                                                                               
C            00        15        30        45        60        75               
C                                                                               
      DATA ((TBL24(J,I), J = 1,6), I = 1,19) /                                  
     1    25500.0,  25100.0,  26400.0,  25300.0,  28000.0,  20400.0,            
     2    30000.0,  29500.0,  31000.0,  29800.0,  32700.0,  24500.0,            
     3       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     5     2610.0,   2630.0,   2530.0,   2310.0,   2590.0,   2200.0,            
     6     2130.0,   2140.0,   1880.0,   1670.0,   1800.0,   1630.0,            
     7     1430.0,   1430.0,   1320.0,   1260.0,   1440.0,   1070.0,            
     8      747.0,    747.0,    490.0,    396.0,    341.0,    301.0,            
     9       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     A       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     B    16400.0,  17200.0,  17600.0,  16700.0,  19800.0,  12200.0,            
     C       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     F       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     G       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     H       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     I       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     J       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     K       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     L       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0,            
     M       -1.0,     -1.0,     -1.0,     -1.0,     -1.0,     -1.0/            
      DATA ((TBL24(J,I), J = 1,6), I = 20,MXTTYP - 4)/                          
     O      750.0,    789.0,    787.0,    802.0,   1030.0,     591.0,           
     P     1560.0,   1500.0,   1380.0,   1550.0,   1860.0,     604.0,           
     Q     7790.0,   7900.0,   8160.0,   6940.0,   7600.0,    7560.0,           
     R     2950.0,   2940.0,   3290.0,   2870.0,   3090.0,    3550.0,           
     S     1110.0,   1110.0,   1110.0,   1110.0,   1110.0,    1110.0/           
C                                                                               
C     SLOPE DATA FOR IBMB = 5                                                   
C                                                                               
      DATA ((STBL24(J,I), J = 1,6), I = 1,19) /                                 
     1     -26.67,    86.67,   -73.33,   180.00,  -506.67,  -915.33,            
     2     -33.33,   100.00,   -80.00,   193.33,  -546.67, -1030.00,            
     3       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     5       1.33,    -6.67,   -14.67,    18.67,   -26.00,   -72.67,            
     6       0.67,   -17.33,   -14.00,     8.67,   -11.33,   -32.00,            
     7       0.00,    -7.33,    -4.00,    12.00,   -24.67,   -23.20,            
     8       0.00,   -17.13,   -94.00,    -3.67,    -2.67,    -1.60,            
     9       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     A       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     B      53.33,    26.67,   -60.00,   206.67,  -506.67,  -404.00,            
     C       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     F       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     G       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     H       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     I       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     J       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     K       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     L       0.00,     0.00,     0.00,     0.00,     0.00,     0.00,            
     M       0.00,     0.00,     0.00,     0.00,     0.00,     0.00/            
      DATA ((STBL24(J,I), J = 1,6), I = 20,MXTTYP - 4)/                         
     O       2.60,    -0.13,     1.00,    15.20,   -29.27,    -26.27,           
     P      -4.00,    -8.00,    11.33,    20.67,   -83.73,     -5.60,           
     Q       7.33,    17.33,   -81.33,    44.00,    -2.67,   -288.00,           
     R      -0.67,    23.33,   -28.00,    14.67,    30.67,    -16.67,           
     S       0.00,     0.00,     0.00,     0.00,     0.00,      0.00/           
C                                                                               
C     1.0 COMPUTATION OF EFFECTED BOMB AREA                                     
C                                                                               
C***********************************************************************        
C                                                                               
C     PROTECT FROM OUT-OF-RANGE DATA                                            
C                                                                               
      IF ((IBMB .LT. 1) .OR. (IBMB .GT. 5)) GO TO 210                           
      IF ((ITGTYP .LT. 1) .OR. (ITGTYP .GT. MXTTYP)) GO TO 210                  
C                                                                               
C     TARGET TYPES 4, 13, 14, 23 ARE NOT SCORED BY THIS ROUTINE                 
C                                                                               
      IF (ITGTYP .LE. 3) THEN                                                   
       ITRGT = ITGTYP                                                           
      ELSE IF (ITGTYP .LE. 12) THEN                                             
       ITRGT = ITGTYP - 1                                                       
      ELSE IF (ITGTYP .LE. 22) THEN                                             
       ITRGT = ITGTYP - 3                                                       
      ELSE                                                                      
       ITRGT = ITGTYP - 4                                                       
      END IF                                                                    
C                                                                               
C    COMPUTATION OF EFFECTIVE AREAS                                             
C                                                                               
C     RINDER = THTIMP/15.0                                                      
      RINDER = AMIN1(5.0,THTIMP/15.0)                                           
      INDEX = INT(RINDER) + 1                                                   
      DELT = RINDER - FLOAT(INDEX) + 1.0                                        
C                                                                               
      GO TO (10, 20, 30, 40, 50) IBMB                                           
C                                                                               
   10 BRKPT = TBL82(INDEX,ITRGT)                                                
      SLOPE = STBL82(INDEX,ITRGT)                                               
      GO TO 200                                                                 
   20 BRKPT = TBL83(INDEX,ITRGT)                                                
      SLOPE = STBL83(INDEX,ITRGT)                                               
      GO TO 200                                                                 
   30 BRKPT = TBL84(INDEX,ITRGT)                                                
      SLOPE = STBL84(INDEX,ITRGT)                                               
      GO TO 200                                                                 
   40 BRKPT = TBL20(INDEX,ITRGT)                                                
      SLOPE = STBL20(INDEX,ITRGT)                                               
      GO TO 200                                                                 
   50 BRKPT = TBL24(INDEX,ITRGT)                                                
      SLOPE = STBL24(INDEX,ITRGT)                                               
C                                                                               
  200 RMAEM = BRKPT + SLOPE*DELT*15.                                            
      GO TO 9999                                                                
  210 RMAEM = -1.0                                                              
C                                                                               
 9999 RETURN                                                                    
                                                                                
C     END OF MODULE RMAEM                                                       
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE ROLL(RR,RI,XR,XI,YR,YI)                                        
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     THIS SUBROUTINE ROLLS THE X COORD. SYSTEM TO THE Y COORD. SYSTEM          
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)roll.f  5.1',                                           
     2  RTVDATE  = '3/24/95 14:58:53',                                          
     3  CHGDATE  = '1/8/93 12:17:41',                                           
     4  FPATHN   = '/range/lib/msl/s.roll.f')                                   
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O     UNITS     DEFINITION                           
C                                                                               
C RI      REAL     -     X -       -      QUATERNION IMAGINARY PIECE OF ROLL    
C RR      REAL     -     X -       -      QUATERNION REAL PIECE OF ROLL         
C XI      REAL     -     X -       -      IMAGINARY PIECE OF VECTOR             
C XR      REAL     -     X -       -      REAL PIECE OF VECTOR                  
C YI      REAL     -     - X       -      IMAGINARY PIECE OF TRANSFORMED        
C                                         VECTOR                                
C YR      REAL     -     - X       -      REAL PIECE OF TRANSFORMED VECTOR      
C                                                                               
C***********************************************************************        
C                                                                               
      YR = RR * XR - RI * XI                                                    
      YI = RI * XR + RR * XI                                                    
C                                                                               
C  NOTE: FOR A BACKWARDS ROLL, PASS IN A -RI INSTEAD OF AN RI                   
C                                                                               
      RETURN                                                                    
C     END OF MODULE ROLL                                                        
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE SLTGTM(RADIUS)                                                 
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C      THIS SUBROUTINE SELECTS ALL TARGETS WITH THE PROPER MISSION TYPE         
C      WITHIN THE WEAPONS EFFECTIVENESS AREA                                    
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)sltgtm.f        5.2',                                   
     2  RTVDATE  = '3/24/95 14:59:03',                                          
     3  CHGDATE  = '2/18/93 12:31:57',                                          
     4  FPATHN   = '/range/lib/msl/s.sltgtm.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON  I/O    UNITS     DEFINITION                             
C                                                                               
C BNORTH  REAL     -    - -      FT     NORTH BOUNDARY OF WEAPON                
C                                       EFFECTIVENESS AREA                      
C BOUNDE  REAL  TGTLST  X -      FT     EAST COORD OF MOST EASTERLY TARGET      
C BOUNDN  REAL  TGTLST  X -      FT     NORTH COORD OF MOST NORTHERLY           
C                                       TARGET                                  
C BOUNDS  REAL  TGTLST  X -      FT     SOUTH COORD OF MOST SOUTHERLY           
C                                       TARGET                                  
C BOUNDW  REAL  TGTLST  X -      FT     WEST COORD OF MOST WESTERLY TARGET      
C COLWTH  REAL  TGTLST  X -      FT     EAST-WEST (COLUMN) DIMENSION OF         
C                                       RANGE SECTORS                           
C EAST    REAL     -    - -      FT     EAST BOUNDARY OF WEAPON                 
C                                       EFFECTIVENESS AREA                      
C I       INT      -    - -      -      INTEGER INDEX                           
C ICOLS   INT   TGTLST  X -      -      NUMBER OF COLUMNS IN TARGET GRID        
C IECOL   INT      -    - -      -      EAST COLUMN ON NUMBER TARGET            
C                                       GRID OF WEAPON EFFECTIVENESS            
C IFAIL3  INT   MSLOUT  - X      -      ADVISORY FAILURE CODE                   
C IMSLMN  INT   GNDTGT  X -      -      MISSION CODE OF WEAPON                  
C INROW   INT      -    - -      -      NORTH ROW ON TARGET GRID OF             
C                                       WEAPON EFFECTIVENESS                    
C ISECTF  INT   TGTLST  X -      -      INDEX OF 1ST TARGET IN SECTOR           
C ISECTL  INT   TGTLST  X -      -      INDEX OF LAST TARGET IN SECTOR          
C ISLOT   INT   SIMCON  X -      -      MSL TOKEN FOR REENTRANCY ARRAY          
C ISROW   INT      -    - -      -      SOUTH ROW ON TARGET GRID OF             
C ITEMP   INT      -    - -      -      INTEGER TEMPORARY WORKING VARIABLE      
C                                       WEAPON EFFECTIVENESS                    
C ITEMPF  INT      -    - -      -      INTEGER TEMPORARY WORKING VARIABLE      
C ITEMPL  INT      -    - -      -      INTEGER TEMPORARY WORKING VARIABLE      
C ITGSRT  INT   TGTLST  X -      -      SORT TARGET INDICES, SORTED ALONG       
C                                       N-S ROW POSITION                        
C ITLSTM  INT   TGTSLM  - X      -      LIST OF EFFECTED TARGET'S INDICES       
C ITMSSN  INT   GNDTGT  X -      -      TARGET MISSION CODE                     
C IWCOL   INT      -    - -      -      WEST COLOMN NUMBER ON TARGET            
C                                       GRID OF WEAPON EFFECTIVENESS            
C J       INT      -    - -      -      INTEGER INDEX                           
C M       INT      -    - -      -      INTEGER INDEX                           
C MXTGSL  INT      -    X -      -      MAX NUMBER OF GROUND TARGETS            
C                                       CONSIDERED FOR MSL SCORING              
C NBTGTS  INT   GNDTGT  X -      -      NUMBER OF TGTS AVAILABLE FOR            
C                                       SCORING                                 
C NMSELM  INT   TGTSLM  - X      -      NUMBER OF TARGETS SELECTED              
C POSME   REAL  MSLOUT  X -      FT     EAST COMP MSL POSITION, ENU             
C POSMN   REAL  MSLOUT  X -      FT     NORTH COMP MSL POSITION, ENU            
C RADIUS  REAL     -    X -      FT     RADIUS OF WEAPON EFFECTIVENESS          
C ROWWTH  REAL  TGTLST  X -      -      N-S (ROW) DIMENSION OF RANGE            
C                                       SECTORS                                 
C SOUTH   REAL     -    - -      FT     SOUTH BOUNDARY OF WEAPON                
C                                       EFFECTIVENESS AREA                      
C WEST    REAL     -    - -      FT     WEST BOUNDARY OF WEAPON                 
C                                       EFFECTIVENESS AREA                      
C                                                                               
C***********************************************************************        
      INCLUDE 'ECEWPN.PAR'                                                             
      INCLUDE 'GNDTGT.PCM'                                                             
      INCLUDE 'MSLOUT.PCM'                                                             
      INCLUDE 'SIMCON.PCM'                                                             
      INCLUDE 'TGTLST.PCM'                                                             
      INCLUDE 'TGTSLM.PCM'                                                             
C                                                                               
C     LOCALLY DECLARED VARIABLES                                                
C                                                                               
C***********************************************************************        
      INTEGER I, IECOL, INROW, ISROW, ITEMP, ITEMPF, ITEMPL, IWCOL,             
     1        J, M                                                              
      REAL BNORTH, EAST, SOUTH, WEST                                            
C                                                                               
C     DUMMY ARGUMENT VARIABLES                                                  
C                                                                               
C***********************************************************************        
      REAL RADIUS                                                               
C                                                                               
C                        ***************                                        
C                        * SLTGTM  1.0 *                                        
C                        ***************                                        
C                                                                               
C     1.0  CHECK TO SEE IF THERE ARE ANY TARGETS IN THE GROUND TARGET           
C          DATA BASE AND IF THE WEAPON EFFECTIVNESS AREA IS WITHIN              
C          THE RANGE OF TARGETS.                                                
C                                                                               
C***********************************************************************        
      IF (NBTGTS .LT. 1) THEN                                                   
       NMSELM(ISLOT) = 0                                                        
       RETURN                                                                   
      ENDIF                                                                     
C                                                                               
C     1.1 CALCULATE WEAPON EFFECTIVENESS AREA.                                  
C                                                                               
C***********************************************************************        
      EAST = POSME(ISLOT) + RADIUS                                              
      WEST = POSME(ISLOT) - RADIUS                                              
      BNORTH = POSMN(ISLOT) + RADIUS                                            
      SOUTH = POSMN(ISLOT) - RADIUS                                             
C                                                                               
C     1.2 CHECK TO SEE IF WEAPON EFFECTIVNESS AREA IS WITHIN TARGET             
C         RANGE.                                                                
C                                                                               
C***********************************************************************        
      IF ((EAST.LE.BOUNDW).OR.(WEST.GE.BOUNDE).OR.(BNORTH.LE.BOUNDS).OR.        
     1    (SOUTH.GE.BOUNDN)) THEN                                               
       NMSELM(ISLOT) = 0                                                        
       RETURN                                                                   
      END IF                                                                    
C                                                                               
C                        ***************                                        
C                        * SLTGTM  2.0 *                                        
C                        ***************                                        
C                                                                               
C     2.0 LIMIT BOUNDARIES OF WEAPON EFFECTIVENESS AREA TO BOUNDARY             
C         OF TARGET RANGE.                                                      
C                                                                               
C***********************************************************************        
      IF (EAST.GT.BOUNDE) EAST = BOUNDE                                         
      IF (WEST.LT.BOUNDW) WEST = BOUNDW                                         
      IF (BNORTH.GT.BOUNDN) BNORTH = BOUNDN                                     
      IF (SOUTH.LT.BOUNDS) SOUTH = BOUNDS                                       
C                                                                               
C                        ***************                                        
C                        * SLTGTM  3.0 *                                        
C                        ***************                                        
C                                                                               
C     3.0 DETERMINE ROW AND COLUMN BOUNDARIES OF WEAPON EFFECTIVENESS           
C         AREA ON TARGET GRID.                                                  
C                                                                               
C***********************************************************************        
      INROW = INT((BOUNDN-BNORTH)/ROWWTH) + 1                                   
      ISROW = INT((BOUNDN-SOUTH)/ROWWTH) + 1                                    
      IECOL = INT((EAST-BOUNDW)/COLWTH) + 1                                     
      IWCOL = INT((WEST-BOUNDW)/COLWTH) + 1                                     
C                                                                               
C                        ***************                                        
C                        * SLTGTM  4.0 *                                        
C                        ***************                                        
C                                                                               
C     4.0 SELECT UP TO THE MAXIMUM NUMBER OF TARGETS (MXTGSL) FROM              
C         SECTORS WITHIN WEAPON EFFECTIVENESS AREA.                             
C                                                                               
C     4.1 LOOP THROUGH THE APPROPRIATE ROWS IN THE PRESORTED GROUND             
C         TARGET DATA BASE.                                                     
C                                                                               
C***********************************************************************        
      M = 0                                                                     
      DO 4209 I = INROW, ISROW                                                  
       ITEMPF = ISECTF((I-1)*ICOLS+IWCOL)                                       
       ITEMPL = ISECTL((I-1)*ICOLS+IECOL)                                       
       ITEMP = ITEMPL - ITEMPF                                                  
C                                                                               
C      4.2 LIMIT NUMBER OF TARGETS SELECTED TO MXTGSL.                          
C          LOOP TRHOUGH ALL TARGETS IN CURRENT ROW AND DETERMINE                
C          IF TARGET SHOULD BE INCLUDED IN SELECTED LIST.                       
C                                                                               
C***********************************************************************        
       IF ((M+ITEMP).GT.MXTGSL) ITEMPL = ITEMPF + (MXTGSL-M-1)                  
       DO 4209 J = ITEMPF, ITEMPL                                               
         IF ((ITMSSN(ITGSRT(J)).NE.IMSLMN(ISLOT)).AND.                          
     1        (ITMSSN(ITGSRT(J)) .NE. 4)) GO TO 4209                            
         M = M+1                                                                
         ITLSTM(ISLOT,M) = ITGSRT(J)                                            
 4209 CONTINUE                                                                  
C                                                                               
C                                                                               
C      4.3 SET THE NUMBER OF TARGETS SELECTED.                                  
C                                                                               
C***********************************************************************        
      NMSELM(ISLOT) = M                                                         
C                                                                               
C                        ***************                                        
C                        * SLTGTM  5.0 *                                        
C                        ***************                                        
C                                                                               
C                                                                               
C     5.0 IF NEEDED, SET IFAIL3 TO 91 TO INDICATE TAGET OVERFLOW.               
C                                                                               
C***********************************************************************        
      IF (M.GE.MXTGSL) IFAIL3(ISLOT) = 91                                       
C                                                                               
      RETURN                                                                    
C     END OF MODULE SLTGTM                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE SOFFLM(AMR,AMI,LPSNG,LPOSR,LPOSI,LNEGR,LNEGI,LOFFLM,           
     1    LLIMAC,LBNOFF,LAPSAT,LENDGM,FTIME,TIMEOF,TIMOFF)                      
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     MAKES AUTOPILOT SATURATION CHECKS                                         
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)sofflm.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:54',                                          
     3  CHGDATE  = '1/8/93 12:17:44',                                           
     4  FPATHN   = '/range/lib/msl/s.sofflm.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C AMI     REAL     -     X -   FT/SEC**2  IMAG COMP OF MSL ACCL IN MSL COORDS   
C AMR     REAL     -     X -   FT/SEC**2  REAL COMP OF MSL ACCL IN MSL COORDS   
C FTIME   REAL   SV2     X -      SEC     MISSILE FLIGHT TIME                   
C LAPSAT  LOG    SV2     X -      -       TRUE, IF AUTOPILOT SATURATION TESTS   
C                                         ARE TO BE MADE                        
C LBNOFF  LOG    SV2     X X      -       TRUE, IF BOTH AUTOPILOT CHANNELS      
C                                         HAVE BEEN OFF LIMIT                   
C LENDGM  LOG    SV2     X -      -       TRUE, IF MISSILE IN END GAME          
C LLIMAC  LOG      -     X -      -       TRUE, IF EITHER GUICANCE CHANNEL IS   
C                                         LIMITED BY TRIM OR COMMAND LIMIT      
C LNEGI   LOG    SV2     X X      -       TRUE, IF AMI IS LESS THAN ZERO,       
C                                         USED IN AUTOPILOT SATURATION TEST     
C LNEGR   LOG    SV2     X X      -       TRUE, IF AMR IS LESS THAN ZERO,       
C                                         USED IN AUTOPILOT SATURATION TEST     
C LOFFLM  LOG    SV2     X X      -       TRUE, IF BOTH AUTOPILOT CHANNELS ARE  
C                                         UNSATURATED FOR AT LEAST .2 SEC       
C LPOSI   LOG    SV2     X X      -       TRUE, IF AMI IS GREATER THAN ZERO,    
C                                         USED IN AUTOPILOT SATURATION LOGIC    
C LPOSR   LOG    SV2     X X      -       TRUE, IF AMR IS GREATER THAN ZERO,    
C                                         USED IN AUTOPILOT SATURATION LOGIC    
C LPSNG   LOG    SV2     X X      -       TRUE, IF ACCELERATION CHANNELS HAVE   
C                                         BEEN POSITIVE AND NEGATIVE            
C TIMEOF  REAL     -     X -      SEC     TIME AUTOPILOT MUST BE UNSATURATED    
C                                         TO BE TAKEN OFF OF LIMITS (.2 SEC)    
C TIMOFF  REAL   SV2     X X      SEC     TIME AT WHICH LOFFLM CAN BE SET TRUE  
C                                                                               
C***********************************************************************        
C                                                                               
      LOGICAL LAPSAT, LBNOFF, LENDGM, LLIMAC, LNEGI                             
      LOGICAL LNEGR, LOFFLM, LPOSI, LPOSR, LPSNG                                
C                                                                               
C          MAKE AUTOPILOT SATURATION CHECKS.  LOFFLM IS TRUE IF                 
C          BOTH CHANNELS ARE UNSATURATED FOR AT LEAST TIMEOF SECONDS            
C          SOMETIME DURING FLIGHT.  LPSNG IS TRUE IF BOTH ACCELERATION          
C          COMPONENTS HAVE BEEN NEGATIVE AND POSITIVE.  LBNOFF                  
C          INDICATES BOTH CHANNELS HAVE BEEN OFF LIMITS AND TIME                
C          SHOULD BE CHECKED.                                                   
C                                                                               
C************************************************************************       
      IF (.NOT.LOFFLM) THEN                                                     
       IF (.NOT.(.NOT.LAPSAT.OR.LENDGM)) THEN                                   
         IF (.NOT.LPSNG) THEN                                                   
           IF (.NOT.LPOSR.AND.AMR.GT.0.) LPOSR = .TRUE.                         
           IF (.NOT.LPOSI.AND.AMI.GT.0.) LPOSI = .TRUE.                         
           IF (.NOT.LNEGR.AND.AMR.LT.0.) LNEGR = .TRUE.                         
           IF (.NOT.LNEGI.AND.AMI.LT.0.) LNEGI = .TRUE.                         
           IF (LPOSR.AND.LPOSI.AND.LNEGR.AND.LNEGI) LPSNG = .TRUE.              
         END IF                                                                 
         IF (.NOT.LLIMAC) THEN                                                  
           IF (.NOT.LBNOFF) THEN                                                
             LBNOFF = .TRUE.                                                    
             TIMOFF = FTIME + TIMEOF                                            
             GO TO 40                                                           
           END IF                                                               
           IF (FTIME.GT.TIMOFF) LOFFLM = .TRUE.                                 
         ELSE                                                                   
           LBNOFF = .FALSE.                                                     
         END IF                                                                 
       END IF                                                                   
      END IF                                                                    
   40 CONTINUE                                                                  
      RETURN                                                                    
C     END OF MODULE SOFFLM                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE SRTGTM                                                         
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C      THIS SUBROUTINE SELECTS THE MXSCRB CLOSEST TARGETS TO THE                
C      WEAPON IMPACT POINT AND ORDERS THEM FROM SMALLEST TO                     
C      LARGEST MISS DISTANCE.                                                   
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)srtgtm.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:54',                                          
     3  CHGDATE  = '2/18/93 12:36:06',                                          
     4  FPATHN   = '/range/lib/msl/s.srtgtm.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON  I/O    UNITS     DEFINITION                             
C                                                                               
C COSANG  REAL  GNDTGT  X -      -      COSINE OF TARGET ANGLE                  
C DELTAL  REAL     -    - -      FT     MISS DISTANCE WITH RESPECT              
C                                       TO TARGET LENGTH AXIS                   
C DELTAW  REAL     -    - -      FT     MISS DISTANCE WITH RESPECT              
C                                       TO TARGET WIDTH AXIS                    
C DELTAX  REAL     -    - -      FT     X MISS DISTANCE TO TARGET               
C DELTAY  REAL     -    - -      FT     Y MISS DISTANCE TO TARGET               
C I       INT      -    - -      -      DO LOOP COUNTER                         
C IND     INT      -    - -      -      INDEX OF TARGET IN DATABASE             
C ISLOT   INT   SIMCON  X -      -      TOKEN FOR MSL REENTRANCY BLOCK          
C ITEMPA  INT      -    - -      -      INTEGER TEMPORARY WORKING VARIABLE      
C ITGTYP  INT   GNDTGT  X -      -      TARGET TYPE CODE                        
C ITLSTM  INT   TGTSLM  X X      -      TARGET INDEX LIST CONSIDERED            
C                                       FOR SCORING                             
C K       INT      -    - -      -      COUNTER USED IN INSERTION SORT          
C LINSRT  LOG      -    - -      -      TRUE, IF TARGET IS TO BE INSERTED       
C                                       INTO THE SELECTED TARGET LIST           
C MXSCRB  INT      -    X -      -      MAX NUMBER OF TARGETS SCORED/BOMB       
C NMSELM  INT   TGTSLM  X X      -      NUMBER OF TARGETS SELECTED              
C                                       FOR SCORING CONSIDERATION               
C POSME   REAL  MSLOUT  X -      FT     EAST COMP OF MISSILE POSITION           
C POSMN   REAL  MSLOUT  X -      FT     NORTH COMP OF MISSILE POSITION          
C POSTGE  REAL  GNDTGT  X -      FT     EAST TARGET LOCATION                    
C POSTGN  REAL  GNDTGT  X -      FT     NORTH TARGET LOCATION                   
C RANGSQ  REAL     -    - -    FT**2    ORDERED ARRAY OF MISS DISTANCES         
C                                       SQUARED                                 
C RNGTMP  REAL     -    - -    FT**2    MISS DISTANCE SQUARED FOR CURRENT       
C                                       TARGET IN SELECTION LOOP                
C SINANG  REAL  GNDTGT  X -      -      SINE OF TARGET ANGLE                    
C TEMPA   REAL     -    - -      -      TEMPORARY WORKING VARIABLE              
C TEMPB   REAL     -    - -      -      TEMPORARY WORKING VARIABLE              
C TGTLEN  REAL  GNDTGT  X -      FT     DIMENSIONAL TARGET LENGTH               
C TGTWID  REAL  GNDTGT  X -      FT     DIMENSIONAL TARGET WIDTH                
C                                                                               
C***********************************************************************        
      INCLUDE 'ECEWPN.PAR'                                                             
      INCLUDE 'GNDTGT.PCM'                                                             
      INCLUDE 'MSLOUT.PCM'                                                             
      INCLUDE 'SIMCON.PCM'                                                             
      INCLUDE 'TGTSLM.PCM'                                                             
C                                                                               
C     LOCALLY DECLARED VARIABLES                                                
C                                                                               
C***********************************************************************        
      INTEGER I, IND, ITEMPA, K                                                 
      LOGICAL LINSRT                                                            
      REAL DELTAL, DELTAW, DELTAX, DELTAY, RANGSQ, RNGTMP, TEMPA, TEMPB         
C                                                                               
      DIMENSION RANGSQ(MXSCRB)                                                  
C                                                                               
C                        ***************                                        
C                        * SRTGTM  1.0 *                                        
C                        ***************                                        
C                                                                               
C     1.0 LOOP OVER SELECTED TARGETS.                                           
C         CALCULATE HORIZONTAL MISS DISTANCE SQUARED TO EACH TARGET             
C         IN THE SELECTED TARGET ARRAY.                                         
C                                                                               
C***********************************************************************        
      DO 1399 I = 1,NMSELM(ISLOT)                                               
        IND = ITLSTM(ISLOT,I)                                                   
        DELTAX = POSME(ISLOT) - POSTGE(IND)                                     
        DELTAY = POSMN(ISLOT) - POSTGN(IND)                                     
        ITEMPA = ITGTYP(IND)                                                    
C                                                                               
C     1.1 FOR DIMENSIONAL TARGETS, MISS DISTANCE IS DEFINED AS                  
C         THE DISTANCE FROM THE WEAPON IMPACT POINT TO THE CLOSEST              
C         EDGE OR CORNER OF THE TARGET, AND IT IS ZERO IF THE WEAPON            
C         IMPACT POINT FALLS WITHIN THE BOUNDARIES OF THE TARGET.               
C         FOR POINT TARGETS, THE CONVENTIONAL DEFINITION OF MISS                
C         DISTANCE APPLIES.                                                     
C                                                                               
C***********************************************************************        
        IF (ITEMPA .EQ.  4 .OR. ITEMPA .EQ. 13 .OR.                             
     1       ITEMPA .EQ. 14 .OR. ITEMPA .EQ. 23) THEN                           
C                                                                               
C     1.2 TRANSFORM MISS DISTANCE COMPONENTS TO A TARGET ORIENTED               
C         AXIS SYSTEM.  CALCULATE DIFFERENTIAL RANGE TO THE EDGES OF            
C         THE TARGET, WITH A BOTTOM LIMIT OF ZERO (NEGATIVE VALUES              
C         INDICATE THE MISS DISTANCE COMPONENT WAS LESS THAN THE                
C         DIMENSION OF THE TARGET).                                             
C                                                                               
C***********************************************************************        
           DELTAL = DELTAX*SINANG(IND) + DELTAY*COSANG(IND)                     
           DELTAW = DELTAX*COSANG(IND) - DELTAY*SINANG(IND)                     
           TEMPA = ABS(DELTAL) - TGTLEN(IND)/2.                                 
           IF (TEMPA .LT. 0.0) TEMPA = 0.0                                      
           TEMPB = ABS(DELTAW) - TGTWID(IND)/2.                                 
           IF (TEMPB .LT. 0.0) TEMPB = 0.0                                      
           RNGTMP = TEMPA**2 + TEMPB**2                                         
        ELSE                                                                    
           RNGTMP = DELTAX**2 + DELTAY**2                                       
        END IF                                                                  
C                                                                               
C     1.3 USE INSERTION SORT TO ORDER TARGETS BY MISS DISTANCE                  
C         SQUARED. AT MOST, MXSCRB TARGETS WILL BE SORTED AND STORED            
C         IN THE SELECTED TARGET ARRAY.                                         
C                                                                               
C***********************************************************************        
        IF (I .LE. MXSCRB) THEN                                                 
           K = I                                                                
           LINSRT = .TRUE.                                                      
        ELSE                                                                    
           K = MXSCRB + 1                                                       
           LINSRT = .FALSE.                                                     
        END IF                                                                  
 1319    IF (K .EQ. 1) GO TO 1329                                               
        IF (RNGTMP .LT. RANGSQ(K-1)) THEN                                       
           IF (LINSRT) THEN                                                     
              RANGSQ(K) = RANGSQ(K-1)                                           
              ITLSTM(ISLOT,K) = ITLSTM(ISLOT,K-1)                               
           ELSE                                                                 
              LINSRT = .TRUE.                                                   
           END IF                                                               
           K = K - 1                                                            
           GO TO 1319                                                           
        END IF                                                                  
 1329    IF (LINSRT) THEN                                                       
           RANGSQ(K) = RNGTMP                                                   
           ITLSTM(ISLOT,K) = IND                                                
        END IF                                                                  
 1399 CONTINUE                                                                  
C                                                                               
C     1.4 LIMIT THE NUMBER OF SELECTED TARGETS TO THE MAXIMUM                   
C         NUMBER OF TARGETS THAT CAN BE SCORED.                                 
C                                                                               
C***********************************************************************        
      IF (NMSELM(ISLOT) .GT. MXSCRB) NMSELM(ISLOT) = MXSCRB                     
C                                                                               
      RETURN                                                                    
C     END OF MODULE SRTGTM                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE TGTMV(VTF1,VTFR,VTFI,DT,ATNF1,ATNFR,ATNFI,OMETSQ)              
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     FOR MODE3, UPDATE TARGET VELOCITY AND ACCELERATION                        
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)tgtmv.f 5.1',                                           
     2  RTVDATE  = '3/24/95 14:58:55',                                          
     3  CHGDATE  = '1/8/93 12:17:46',                                           
     4  FPATHN   = '/range/lib/msl/s.tgtmv.f')                                  
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C ATNF1   REAL   SV2     X X   FT/SEC**2  1ST COMP OF TARG ACCL IN NED COORDS,  
C                                         (IS DIFFERENTIAL ACCL IN PSTM01)      
C ATNFI   REAL   SV2     X X   FT/SEC**2  IMAG COMP OF TARG ACCL, NED COORDS,   
C                                         (IS DIFFERENTIAL ACCL IN PSTM01)      
C ATNFR   REAL   SV2     X X   FT/SEC**2  REAL COMP OF TARG ACCL, NED COORDS,   
C                                         (IS DIFFERENTIAL ACCL IN PSTM01)      
C DT      REAL   SV2     X -      SEC     TIME STEP                             
C OMETSQ  REAL   SV2     X - (RAD/SEC)**2 SQUARE OF ANGULAR RATE OF VELOCITY    
C VTF1    REAL   SV2     X X    FT/SEC    1ST COMP OF TARGET VELOCITY IN        
C                                         FIXED COORDS                          
C VTFI    REAL   SV2     X X    FT/SEC    IMAG COMP OF TARGET VELOCITY IN       
C                                         FIXED COORDS                          
C VTFR    REAL   SV2     X X    FT/SEC    REAL COMP OF TARGET VELOCITY IN       
C                                         FIXED COORDS                          
C                                                                               
C***********************************************************************        
C                                                                               
      VTF1 = VTF1 + ATNF1 * DT                                                  
      VTFR = VTFR + ATNFR * DT                                                  
      VTFI = VTFI + ATNFI * DT                                                  
      ATNF1 = ATNF1 - OMETSQ * VTF1 * DT                                        
      ATNFR = ATNFR - OMETSQ * VTFR * DT                                        
      ATNFI = ATNFI - OMETSQ * VTFI * DT                                        
      RETURN                                                                    
C     END OF MODULE TGTMV                                                       
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE TILT(TR,TI,DSC,X1,XR,XI,Y1,YR,YI)                              
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C    THIS SUBROUTINE TILTS THE X COORD. SYSTEM TO THE Y COORD. SYSTEM           
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)tilt.f  5.1',                                           
     2  RTVDATE  = '3/24/95 14:58:55',                                          
     3  CHGDATE  = '1/8/93 12:17:47',                                           
     4  FPATHN   = '/range/lib/msl/s.tilt.f')                                   
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C DSC     REAL     -     X -      -       QUATERNION DISCRIMINANT               
C TEMPB   REAL     -     - -      -       TEMPORARY WORKING VARIABLE            
C TI      REAL     -     X -      -       QUATERNION IMAGINARY PIECE OF TILT    
C TR      REAL     -     X -      -       QUATERNION REAL PIECE OF TILT         
C X1      REAL     -     X -      -       1ST PIECE OF VECTOR                   
C XI      REAL     -     X -      -       IMAGINARY PIECE OF VECTOR             
C XR      REAL     -     X -      -       REAL PIECE OF VECTOR                  
C Y1      REAL     -     - X      -       1ST PIECE OF TRANSFORMED VECTOR       
C YI      REAL     -     - X      -       IMAGINARY PIECE OF TRANSFORMED        
C                                         VECTOR                                
C YR      REAL     -     - X      -       REAL PIECE OF TRANSFORMED VECTOR      
C                                                                               
C***********************************************************************        
C                                                                               
      TEMPB = DSC * (X1+XR*TR+XI*TI)                                            
      Y1 = TEMPB - X1                                                           
      YR = XR - TEMPB * TR                                                      
      YI = XI - TEMPB * TI                                                      
C                                                                               
C  NOTE: FOR A BACKWARDS TILT, PASS IN A -TI INSTEAD OF A TI                    
C        AND -TR INSTEAD OF TR                                                  
C                                                                               
      RETURN                                                                    
C     END OF MODULE TILT                                                        
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE TIMCPR(LCLOSE,R,RD,DLVF1,DLVFR,DLVFI,RRD,TMTOGO)               
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C  THIS ROUTINE SETS LCLOSE, THEN COMPUTES TMTOGO AS A FUNCTION OF LCLOSE       
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)timcpr.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:56',                                          
     3  CHGDATE  = '1/8/93 12:17:48',                                           
     4  FPATHN   = '/range/lib/msl/s.timcpr.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C DLVF1   REAL   SV2     X -    FT/SEC    1ST COMP OF DIF VELOC IN NED COORD    
C DLVFI   REAL   SV2     X -    FT/SEC    IMAG COMP OF DIF VELOC IN NED COORD   
C DLVFR   REAL   SV2     X -    FT/SEC    REAL COMP OF DIF VELOC IN NED COORD   
C LCLOSE  LOG    SV2     X X      -       TRUE, IF TMTOGO IS LESS THAN 2 SEC    
C R       REAL   SV2     X -      FT      RANGE BETWEEN TARGET AND MISSILE      
C RD      REAL   SV2     X -    FT/SEC    RANGE RATE, NEGATIVE IF CLOSING       
C RRD     REAL     -     X -   FT**2/SEC  RANGE TIMES RANGE RATE                
C TMTOGO  REAL   SV2     - X      SEC     TIME-TO-GO TO CLOSEST APPROACH        
C                                                                               
C***********************************************************************        
C                                                                               
      LOGICAL LCLOSE                                                            
C                                                                               
      IF (.NOT.LCLOSE) THEN                                                     
       TMTOGO = -R / RD                                                         
       IF (TMTOGO.GT.2.0) RETURN                                                
       LCLOSE = .TRUE.                                                          
      END IF                                                                    
      TMTOGO = -RRD / (DLVF1**2+DLVFR**2+DLVFI**2)                              
      RETURN                                                                    
C     END OF MODULE TIMCPR                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE TMCASA(PSMT1,PSMT2,PSMT3,PSME,PSMN,PSMU,VF1,VFR,VFI,           
     1    VTF1,VTFR,VTFI,TMTOGO)                                                
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     THIS ROUTINE COMPUTES TMTOGO                                              
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)tmcasa.f        5.1',                                   
     2  RTVDATE  = '3/24/95 14:58:56',                                          
     3  CHGDATE  = '1/8/93 12:17:49',                                           
     4  FPATHN   = '/range/lib/msl/s.tmcasa.f')                                 
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O     UNITS      DEFINITION                          
C                                                                               
C DVSQ    REAL     -     - -  (FT/SEC)**2  THE SUM OF THE DIFFERENTIAL          
C                                          VELOCITY COMPONENTS SQUARED          
C PSME    REAL  MSLOUT   X -       FT      EAST COMP MISSILE POSITION, ENU      
C PSMN    REAL  MSLOUT   X -       FT      NORTH COMP MISSILE POSITION, ENU     
C PSMU    REAL  MSLOUT   X -       FT      UP COMP MISSILE POSITION, ENU        
C PSMT    REAL  MSLIN    X -       FT      TARGET POSITIONS, ENU ORDER          
C RRD     REAL     -     X -   FT**2/SEC   RANGE TIMES RANGE RATE               
C TEMP    REAL     -     - -       -       TEMPORARY WORKING VARIABLE (A-F)     
C TMTOGO  REAL    SV2    - X      SEC      TIME-TO-GO TO CLOSEST APPROACH       
C VF1     REAL    SV2    X -       FT      1ST COMP OF MSL VELOCITY IN          
C                                          FIXED COORDS                         
C VFI     REAL    SV2    X -       FT      IMAG COMP OF MSL VELOCITY IN         
C                                          FIXED COORDS                         
C VFR     REAL    SV2    X -       FT      REAL COMP OF MSL VELOCITY IN         
C                                          FIXED COORDS                         
C VTF1    REAL    SV2    X -       FT      1ST COMP OF TARGET VELOCITY IN       
C                                          FIXED COORDS                         
C VTFI    REAL    SV2    X -       FT      IMAG COMP OF TARGET VELOCITY IN      
C                                          FIXED COORDS                         
C VTFR    REAL    SV2    X -       FT      REAL COMP OF TARGET VELOCITY IN      
C                                          FIXED COORDS                         
C                                                                               
C***********************************************************************        
C                                                                               
C     1.0 COMPUTE DIFFERENTIAL RANGE COMPONENTS.  TEMPA, TEMPB, AND             
C         TEMPC ARE THE EAST, NORTH, AND UP COMPONENTS RESPECTIVELY             
C                                                                               
C***********************************************************************        
      TEMPA = PSMT1 - PSME                                                      
      TEMPB = PSMT2 - PSMN                                                      
      TEMPC = PSMT3 - PSMU                                                      
C                                                                               
C     2.0 COMPUTE DIFFERENTIAL VELOCITY COMPONENTS.  TEMPD, TEMPE, AND          
C         TEMPF ARE THE EAST, NORTH, AND UP COMPONENTS RESPECTIVELY             
C                                                                               
C***********************************************************************        
      TEMPD = VTFR - VFR                                                        
      TEMPE = VTF1 - VF1                                                        
      TEMPF = VTFI - VFI                                                        
C                                                                               
C     3.0 COMPUTE TIME-TO-GO (TMTOGO) TO CLOSEST APPROACH                       
C                                                                               
C***********************************************************************        
      RRD = TEMPA * TEMPD + TEMPB * TEMPE + TEMPC * TEMPF                       
      DVSQ = TEMPD**2 + TEMPE**2 + TEMPF**2                                     
      IF (ABS(RRD).LT.DVSQ*1.0E-10) RETURN                                      
      TMTOGO = -(RRD) / DVSQ                                                    
      RETURN                                                                    
C     END OF MODULE TMCASA                                                      
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
      SUBROUTINE UPDAT(DLRF1,DLRFR,DLRFI,TMTOGO,V)                              
C*******************************************************************************
C                                                                              *
C                THE FOLLOWING ROUTINE IS UNCLASSIFIED:                        *
C                                                                              *
C         O   O   NN  N   CCCCC   L        AAA     SSSSS   SSSSS               *
C         O   O   N N N   C       L       A   A    S       S                   *
C         O   O   N  NN   C       L       AAAAA    SSSSS   SSSSS               *
C         O   O   N  NN   C       L       A   A        S       S               *
C         OOOOO   N   N   CCCCC   LLLLL   A   A    SSSSS   SSSSS               *
C                                                                              *
C*******************************************************************************
C***********************************************************************        
C                                                                               
C     THIS ROUTINE UPDATES MISSILE POSITION, SPEED AND TIME-TO-GO               
C                                                                               
C     SOURCE CODE CONTROL DATA:                                                 
       CHARACTER*(*) MODVERS, RTVDATE, CHGDATE, FPATHN                          
       PARAMETER                                                                
     1 (MODVERS  = '@(#)updat.f 5.1',                                           
     2  RTVDATE  = '3/24/95 14:59:05',                                          
     3  CHGDATE  = '1/8/93 12:17:50',                                           
     4  FPATHN   = '/range/lib/msl/s.updat.f')                                  
C                                                                               
C***********************************************************************        
C                                                                               
C   DICTIONARY                                                                  
C                                                                               
C  NAME   TYPE  COMMON   I/O    UNITS      DEFINITION                           
C                                                                               
C DLRF1   REAL   SV2     X -      FT      1ST COMP OF DIF RANGE IN NED COORD    
C DLRFI   REAL   SV2     X -      FT      IMAG COMP OF DIF RANGE IN NED COORD   
C DLRFR   REAL   SV2     X -      FT      REAL COMP OF DIF RANGE IN NED COORD   
C ISLOT   INT   SIMCON   X -      -       MISSILE TOKEN FOR REENTRANCY ARRAY    
C POSME   REAL  MSLOUT   - X      FT      MISSILE POSITION, EAST                
C POSMN   REAL  MSLOUT   - X      FT      MISSILE POSITION, NORTH               
C POSMU   REAL  MSLOUT   - X      FT      MISSILE POSITION, UP                  
C POSMT   REAL  MSLIN    X -      FT      TARGET POSITION VECTOR, ENU           
C TIMTGO  REAL  MSLOUT   - X      SEC     OUT TIME-TO-GO TO INTERCEPT           
C TMTOGO  REAL   SV2     X -      SEC     TIME-TO-GO TO CLOSEST APPROACH        
C V       REAL   SV2     X -     FT/SEC   MISSILE SPEED                         
C WEPSPD  REAL  MSLOUT   - X     FT/SEC   OUTPUT MISSILE SPEED                  
C                                                                               
C***********************************************************************        
      INCLUDE 'ECEWPN.PAR'                                                             
      INCLUDE 'MSLIN.PCM'                                                              
      INCLUDE 'MSLOUT.PCM'                                                             
      INCLUDE 'SIMCON.PCM'                                                             
      INCLUDE 'SIMSET.PCM'                                                             
      INCLUDE 'SV.PCM'                                                                 
c      INCLUDE 'SV2.PCM'                                                                
C***********************************************************************        
C                                                                               
      POSME(ISLOT) = POSMT(1,ISLOT) - DLRFR                                     
      POSMN(ISLOT) = POSMT(2,ISLOT) - DLRF1                                     
      POSMU(ISLOT) = POSMT(3,ISLOT) - DLRFI                                     
      TIMTGO(ISLOT) = TMTOGO                                                    
      WEPSPD(ISLOT) = V                                                         
      RETURN                                                                    
C     END OF MODULE UPDAT                                                       
C*******************************************************************************
C                                                                              *
C             THE ABOVE ROUTINE IS UNCLASSIFIED                                 
C                                                                              *
C*******************************************************************************
      END                                                                       
