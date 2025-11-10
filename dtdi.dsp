# Microsoft Developer Studio Project File - Name="dtdi" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=dtdi - Win32 Jordan
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "dtdi.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "dtdi.mak" CFG="dtdi - Win32 Jordan"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "dtdi - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "dtdi - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "dtdi - Win32 Polygone" (based on "Win32 (x86) Application")
!MESSAGE "dtdi - Win32 Jordan" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 1
# PROP Scc_ProjName ""$/ACTS/dtdi", DGJBAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "dtdi - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
F90=df.exe
# ADD BASE F90 /include:"Release/"
# ADD F90 /include:"Release/"
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 wsock32.lib /nologo /subsystem:windows /machine:I386

!ELSEIF  "$(CFG)" == "dtdi - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
F90=df.exe
# ADD BASE F90 /check:bounds /compile_only /debug:full /include:"Debug/" /nologo /traceback /warn:argument_checking /warn:nofileopt /winapp
# ADD F90 /alignment:commons /compile_only /dbglibs /debug:full /fpscomp:nolibs /include:"Debug/" /libs:dll /nologo /nopdbfile /warn:argument_checking /warn:nofileopt
# SUBTRACT F90 /browser /check:bounds /libdir:noauto /threads /traceback /winapp
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MT /W3 /Gm /GX /Zi /Od /I "\ACTS\include\\" /I "\ACTS\include\SimBuilder\\" /D "_CSIMS" /D "_SIMBLD" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_JORDAN" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 /nologo /subsystem:windows /incremental:no /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libcmt.lib" /pdbtype:sept
# SUBTRACT LINK32 /nodefaultlib

!ELSEIF  "$(CFG)" == "dtdi - Win32 Polygone"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "dtdi___Win32_Polygone"
# PROP BASE Intermediate_Dir "dtdi___Win32_Polygone"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "dtdi___Win32_Polygone"
# PROP Intermediate_Dir "dtdi___Win32_Polygone"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
F90=df.exe
# ADD BASE F90 /include:"dtdi___Win32_Polygone/"
# SUBTRACT BASE F90 /browser
# ADD F90 /include:"dtdi___Win32_Polygone/"
# SUBTRACT F90 /browser
# ADD BASE CPP /nologo /Zp4 /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_POLYGONE" /D "_CSIMS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_POLYGONE"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# SUBTRACT LINK32 /profile

!ELSEIF  "$(CFG)" == "dtdi - Win32 Jordan"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "dtdi___Win32_Jordan"
# PROP BASE Intermediate_Dir "dtdi___Win32_Jordan"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "dtdi___Win32_Jordan"
# PROP Intermediate_Dir "dtdi___Win32_Jordan"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
F90=df.exe
# ADD BASE F90 /alignment:commons /compile_only /dbglibs /debug:full /fpscomp:nolibs /include:"Debug/" /libs:dll /nologo /nopdbfile /warn:argument_checking /warn:nofileopt
# SUBTRACT BASE F90 /browser /check:bounds /libdir:noauto /threads /traceback /winapp
# ADD F90 /alignment:commons /compile_only /dbglibs /debug:full /fpscomp:nolibs /include:"Debug/" /libs:dll /nologo /nopdbfile /warn:argument_checking /warn:nofileopt
# SUBTRACT F90 /browser /check:bounds /libdir:noauto /threads /traceback /winapp
# ADD BASE CPP /nologo /MT /W3 /Gm /GX /Zi /Od /I "\ACTS\include\\" /I "\ACTS\include\SimBuilder\\" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_CSIMS" /D "_SIMBLD" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MT /W3 /Gm /GX /Zi /Od /I "\ACTS\include\\" /I "\ACTS\include\SimBuilder\\" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_CSIMS" /D "_SIMBLD" /D "_JORDAN" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /incremental:no /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libcmt.lib" /pdbtype:sept
# SUBTRACT BASE LINK32 /nodefaultlib
# ADD LINK32 /nologo /subsystem:windows /incremental:no /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libcmt.lib" /pdbtype:sept
# SUBTRACT LINK32 /nodefaultlib

!ENDIF 

# Begin Target

# Name "dtdi - Win32 Release"
# Name "dtdi - Win32 Debug"
# Name "dtdi - Win32 Polygone"
# Name "dtdi - Win32 Jordan"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\include\cfgFunctions.cpp
# End Source File
# Begin Source File

SOURCE=.\ClearData.cpp
# End Source File
# Begin Source File

SOURCE=..\include\CommonFunctions.cpp
# End Source File
# Begin Source File

SOURCE=.\ConvertACMI_IDDS.cpp
# End Source File
# Begin Source File

SOURCE=.\ConvertDAT_IDDS.cpp
# End Source File
# Begin Source File

SOURCE=.\createfile.cpp
# End Source File
# Begin Source File

SOURCE=.\data_file.cpp
# End Source File
# Begin Source File

SOURCE=.\DataFileOps.cpp
# End Source File
# Begin Source File

SOURCE=.\ds_teq.cpp
# End Source File
# Begin Source File

SOURCE=.\dtdi.cpp
# End Source File
# Begin Source File

SOURCE=.\dtdi.rc

!IF  "$(CFG)" == "dtdi - Win32 Release"

!ELSEIF  "$(CFG)" == "dtdi - Win32 Debug"

!ELSEIF  "$(CFG)" == "dtdi - Win32 Polygone"

!ELSEIF  "$(CFG)" == "dtdi - Win32 Jordan"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\dtdiDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DTDIoptions.cpp
# End Source File
# Begin Source File

SOURCE=.\Eceflib.cpp
# End Source File
# Begin Source File

SOURCE=.\faacsims.cpp
# End Source File
# Begin Source File

SOURCE=.\GenUtil.cpp
# End Source File
# Begin Source File

SOURCE=.\ProgressBar.cpp
# End Source File
# Begin Source File

SOURCE=.\PWSTHT.cpp
# End Source File
# Begin Source File

SOURCE=.\ReadCards.cpp
# End Source File
# Begin Source File

SOURCE=.\SelectSize.cpp
# End Source File
# Begin Source File

SOURCE=.\SelectTime.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\UnloadData.cpp
# End Source File
# Begin Source File

SOURCE=.\write_IDDS.cpp
# End Source File
# Begin Source File

SOURCE=.\Wsisim.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\INCLUDE\Acsv.h
# End Source File
# Begin Source File

SOURCE=..\include\cfgFunctions.h
# End Source File
# Begin Source File

SOURCE=.\ClearData.h
# End Source File
# Begin Source File

SOURCE=..\include\CommonFunctions.h
# End Source File
# Begin Source File

SOURCE=.\ConvertACMI_IDDS.h
# End Source File
# Begin Source File

SOURCE=.\ConvertDAT_IDDS.h
# End Source File
# Begin Source File

SOURCE=.\createfile.h
# End Source File
# Begin Source File

SOURCE=.\data_file.h
# End Source File
# Begin Source File

SOURCE=.\DataFileOps.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Dbmsl.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\dlp_msg_types.h
# End Source File
# Begin Source File

SOURCE=.\DS_RPT.H
# End Source File
# Begin Source File

SOURCE=.\DS_TEQ.H
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\DS_TYPES.H
# End Source File
# Begin Source File

SOURCE=.\dtdi.h
# End Source File
# Begin Source File

SOURCE=.\dtdiDlg.h
# End Source File
# Begin Source File

SOURCE=.\DTDIoptions.h
# End Source File
# Begin Source File

SOURCE=.\Eceflib.h
# End Source File
# Begin Source File

SOURCE=..\include\ECEWPN.H
# End Source File
# Begin Source File

SOURCE=.\F10TYPES.H
# End Source File
# Begin Source File

SOURCE=.\Faac_bas.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Faac_bas.h
# End Source File
# Begin Source File

SOURCE=..\include\faac_base_types.h
# End Source File
# Begin Source File

SOURCE=..\include\FAAC_GEN.H
# End Source File
# Begin Source File

SOURCE=.\faacsims.h
# End Source File
# Begin Source File

SOURCE=..\include\SimBuilder\fcdata.h
# End Source File
# Begin Source File

SOURCE="..\..\Program Files\Microsoft Visual Studio\VC98\Include\FSTREAM.H"
# End Source File
# Begin Source File

SOURCE=.\GenUtil.h
# End Source File
# Begin Source File

SOURCE=.\Globals.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Initdata.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\M29types.h
# End Source File
# Begin Source File

SOURCE=.\mission_data.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Msgtypes.h
# End Source File
# Begin Source File

SOURCE=..\include\MSLDATA.H
# End Source File
# Begin Source File

SOURCE=..\include\MSLEQU.H
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Mslin.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Mslout.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Parms.h
# End Source File
# Begin Source File

SOURCE=.\polygone_types.h
# End Source File
# Begin Source File

SOURCE=.\ProgressBar.h
# End Source File
# Begin Source File

SOURCE=.\pwsmsl.h
# End Source File
# Begin Source File

SOURCE=.\PWSTHT.h
# End Source File
# Begin Source File

SOURCE=.\ReadCards.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\SelectSize.h
# End Source File
# Begin Source File

SOURCE=.\SelectTime.h
# End Source File
# Begin Source File

SOURCE=.\SHM_TEQ.H
# End Source File
# Begin Source File

SOURCE=.\Shmem.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Simcon.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=..\include\sun.h
# End Source File
# Begin Source File

SOURCE=..\include\SV.H
# End Source File
# Begin Source File

SOURCE=..\include\SV2.H
# End Source File
# Begin Source File

SOURCE=..\include\SV2_EQUI.H
# End Source File
# Begin Source File

SOURCE=.\sw_vers.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Typenums.h
# End Source File
# Begin Source File

SOURCE=.\UnloadData.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\URMSN.H
# End Source File
# Begin Source File

SOURCE=.\VersionNo.h
# End Source File
# Begin Source File

SOURCE=.\WPARMS.H
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Wpnpar.h
# End Source File
# Begin Source File

SOURCE=.\write_IDDS.h
# End Source File
# Begin Source File

SOURCE=..\INCLUDE\Wsimcds.h
# End Source File
# Begin Source File

SOURCE=.\Wsisim.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\RES\Build.avi
# End Source File
# Begin Source File

SOURCE=.\res\DOWNLOAD.AVI
# End Source File
# Begin Source File

SOURCE=.\res\dtdi.ico
# End Source File
# Begin Source File

SOURCE=.\res\dtdi.rc2
# End Source File
# Begin Source File

SOURCE=.\res\FILEDELR.AVI
# End Source File
# Begin Source File

SOURCE=.\res\icon_bla.ico
# End Source File
# Begin Source File

SOURCE=.\resource.fd
# End Source File
# Begin Source File

SOURCE=.\resource.hm
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
