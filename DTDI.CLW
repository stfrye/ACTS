; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=DTDIoptions
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "dtdi.h"

ClassCount=12
Class1=CDtdiApp
Class2=CDtdiDlg
Class3=CAboutDlg

ResourceCount=14
Resource1=IDD_DTDI_DIALOG (_POLYGONE)
Resource2=IDR_MAINFRAME
Class4=DataCopyAnimation
Resource3=IDD_CLEARING_DATA
Class5=UnloadData
Resource4=IDD_MERGE_PROGRESS
Class6=ClearData
Class7=Question
Resource5=IDD_CREATING_FILE
Class8=DTDIoptions
Resource6=IDD_SELECTSIZE
Class9=ProgressBar
Resource7=IDD_DTDI_DIALOG (_ACTS)
Class10=SelectSize
Resource8=IDD_UNLOAD_DATA
Class11=createfile
Resource9=IDD_OPTIONS_DIALOG
Class12=SelectTime
Resource10=IDD_SELECTTIME
Resource11=IDD_ABOUTBOX
Resource12="IDD_DTDI_DIALOG$(_POLYGONE)$(_POLYGONE)"
Resource13=IDD_DTDI_DIALOG
Resource14=IDD_OPTIONS_DIALOG (_JORDAN)

[CLS:CDtdiApp]
Type=0
HeaderFile=dtdi.h
ImplementationFile=dtdi.cpp
Filter=N

[CLS:CDtdiDlg]
Type=0
HeaderFile=dtdiDlg.h
ImplementationFile=dtdiDlg.cpp
Filter=D
LastObject=IDC_OPTIONS
BaseClass=CDialog
VirtualFilter=dWC

[CLS:CAboutDlg]
Type=0
HeaderFile=dtdiDlg.h
ImplementationFile=dtdiDlg.cpp
Filter=D
LastObject=CAboutDlg

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=13
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889
Control5=IDC_VERSION,edit,1342179332
Control6=IDC_APPNAME,edit,1342179332
Control7=IDC_COMPANY,edit,1342179332
Control8=IDC_ADDRESS,edit,1342179332
Control9=IDC_CITY,edit,1342179332
Control10=IDC_ZIPCODE,edit,1342179332
Control11=IDC_PHONE,edit,1342179332
Control12=IDC_WEBSITE,edit,1342179332
Control13=IDC_AUTHOR,edit,1342179332

[CLS:DataCopyAnimation]
Type=0
HeaderFile=DataCopyAnimation.h
ImplementationFile=DataCopyAnimation.cpp
BaseClass=CDialog
Filter=D
LastObject=DataCopyAnimation
VirtualFilter=dWC

[DLG:IDD_UNLOAD_DATA]
Type=1
Class=UnloadData
ControlCount=1
Control1=IDC_ANIMATE1,SysAnimate32,1350631424

[CLS:UnloadData]
Type=0
HeaderFile=UnloadData.h
ImplementationFile=UnloadData.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDC_ANIMATE1

[DLG:IDD_CLEARING_DATA]
Type=1
Class=ClearData
ControlCount=1
Control1=IDC_ANIMATE1,SysAnimate32,1350565889

[CLS:ClearData]
Type=0
HeaderFile=cleardata.h
ImplementationFile=cleardata.cpp
BaseClass=CDialog
LastObject=ClearData

[CLS:Question]
Type=0
HeaderFile=Question.h
ImplementationFile=Question.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDOK

[DLG:IDD_OPTIONS_DIALOG]
Type=1
Class=DTDIoptions
ControlCount=6
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_MSNFILE,button,1342181379
Control4=IDC_ResimAll,button,1342181379
Control5=IDC_ResimMiss,button,1342181379
Control6=IDC_NoResim,button,1342181379

[CLS:DTDIoptions]
Type=0
HeaderFile=DTDIoptions.h
ImplementationFile=DTDIoptions.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDOK

[DLG:IDD_MERGE_PROGRESS]
Type=1
Class=ProgressBar
ControlCount=2
Control1=IDC_MERGEPROGRESS,msctls_progress32,1350565889
Control2=IDC_ProgressPercent,edit,1342179329

[CLS:ProgressBar]
Type=0
HeaderFile=ProgressBar.h
ImplementationFile=ProgressBar.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_ProgressPercent
VirtualFilter=dWC

[CLS:SelectSize]
Type=0
HeaderFile=SelectSize.h
ImplementationFile=SelectSize.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_SIZECOMBO
VirtualFilter=dWC

[DLG:IDD_SELECTSIZE]
Type=1
Class=SelectSize
ControlCount=2
Control1=IDCANCEL,button,1342242816
Control2=IDC_SIZECOMBO,combobox,1344274434

[DLG:IDD_CREATING_FILE]
Type=1
Class=createfile
ControlCount=1
Control1=IDC_ANIMATE1,SysAnimate32,1350565889

[CLS:createfile]
Type=0
HeaderFile=createfile.h
ImplementationFile=createfile.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=createfile

[DLG:IDD_SELECTTIME]
Type=1
Class=SelectTime
ControlCount=13
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308352
Control5=IDC_STATIC,static,1342308352
Control6=IDC_STATIC,static,1342308352
Control7=IDC_DATA_START_TIME,edit,1350568064
Control8=IDC_DATA_END_TIME,edit,1350568064
Control9=IDC_MSN_START_TIME,edit,1350631552
Control10=IDC_MSN_END_TIME,edit,1350631552
Control11=IDC_STATIC,static,1342308352
Control12=IDC_STATIC,static,1342308352
Control13=IDC_MSNLEN,edit,1350568064

[CLS:SelectTime]
Type=0
HeaderFile=SelectTime.h
ImplementationFile=SelectTime.cpp
BaseClass=CDialog
Filter=D
VirtualFilter=dWC
LastObject=IDC_MSN_START_TIME

[DLG:IDD_DTDI_DIALOG (_POLYGONE)]
Type=1
Class=CDtdiDlg
ControlCount=26
Control1=IDC_UNLOAD_1,button,1342242816
Control2=IDC_CLEAR_1,button,1342242816
Control3=IDC_STATIC,button,1342177287
Control4=IDC_UNLOAD_2,button,1342242816
Control5=IDC_CLEAR_2,button,1342242816
Control6=IDC_STATIC,button,1342177287
Control7=IDC_UNLOAD_3,button,1342242816
Control8=IDC_CLEAR_3,button,1342242816
Control9=IDC_STATIC,button,1342177287
Control10=IDC_UNLOAD_4,button,1342242816
Control11=IDC_CLEAR_4,button,1342242816
Control12=IDC_STATIC,button,1342177287
Control13=IDC_CLEAR_ALL_SLOTS,button,1342242816
Control14=IDC_UNLOAD_ALL_SLOTS,button,1342242816
Control15=IDC_MERGE_FILES,button,1342177280
Control16=IDC_StatusMsg1,edit,1350568004
Control17=IDC_StatusMsg2,edit,1350567940
Control18=IDC_StatusMsg3,edit,1350567940
Control19=IDC_StatusMsg4,edit,1350567940
Control20=IDC_REFRESH,button,1342177280
Control21=IDC_OPTIONS,button,1342177280
Control22=IDC_CREATE_1,button,1342242816
Control23=IDC_CREATE_2,button,1342242816
Control24=IDC_CREATE_3,button,1342242816
Control25=IDC_CREATE_4,button,1342242816
Control26=IDC_UNLOAD_POLYGONE,button,1342177280

[DLG:IDD_DTDI_DIALOG (_ACTS)]
Type=1
Class=CDtdiDlg
ControlCount=25
Control1=IDC_UNLOAD_1,button,1342242816
Control2=IDC_CLEAR_1,button,1342242816
Control3=IDC_STATIC,button,1342177287
Control4=IDC_UNLOAD_2,button,1342242816
Control5=IDC_CLEAR_2,button,1342242816
Control6=IDC_STATIC,button,1342177287
Control7=IDC_UNLOAD_3,button,1342242816
Control8=IDC_CLEAR_3,button,1342242816
Control9=IDC_STATIC,button,1342177287
Control10=IDC_UNLOAD_4,button,1342242816
Control11=IDC_CLEAR_4,button,1342242816
Control12=IDC_STATIC,button,1342177287
Control13=IDC_CLEAR_ALL_SLOTS,button,1342242816
Control14=IDC_UNLOAD_ALL_SLOTS,button,1342242816
Control15=IDC_MERGE_FILES,button,1342177280
Control16=IDC_StatusMsg1,edit,1350568004
Control17=IDC_StatusMsg2,edit,1350567940
Control18=IDC_StatusMsg3,edit,1350567940
Control19=IDC_StatusMsg4,edit,1350567940
Control20=IDC_REFRESH,button,1342177280
Control21=IDC_OPTIONS,button,1342177280
Control22=IDC_CREATE_1,button,1342242816
Control23=IDC_CREATE_2,button,1342242816
Control24=IDC_CREATE_3,button,1342242816
Control25=IDC_CREATE_4,button,1342242816

[DLG:IDD_DTDI_DIALOG]
Type=1
Class=?
ControlCount=29
Control1=IDC_UNLOAD_1,button,1342242816
Control2=IDC_CLEAR_1,button,1342242816
Control3=IDC_STATIC,button,1342177287
Control4=IDC_UNLOAD_2,button,1342242816
Control5=IDC_CLEAR_2,button,1342242816
Control6=IDC_STATIC,button,1342177287
Control7=IDC_UNLOAD_3,button,1342242816
Control8=IDC_CLEAR_3,button,1342242816
Control9=IDC_STATIC,button,1342177287
Control10=IDC_UNLOAD_4,button,1342242816
Control11=IDC_CLEAR_4,button,1342242816
Control12=IDC_STATIC,button,1342177287
Control13=IDC_CLEAR_ALL_SLOTS,button,1342242816
Control14=IDC_UNLOAD_ALL_SLOTS,button,1342242816
Control15=IDC_MERGE_FILES,button,1342177280
Control16=IDC_StatusMsg1,edit,1350568004
Control17=IDC_StatusMsg2,edit,1350567940
Control18=IDC_StatusMsg3,edit,1350567940
Control19=IDC_StatusMsg4,edit,1350567940
Control20=IDC_REFRESH,button,1342177280
Control21=IDC_OPTIONS,button,1342177280
Control22=IDC_CREATE_1,button,1342242816
Control23=IDC_CREATE_2,button,1342242816
Control24=IDC_CREATE_3,button,1342242816
Control25=IDC_CREATE_4,button,1342242816
Control26=IDC_LIST1,listbox,1352753408
Control27=IDC_LIST2,listbox,1352745216
Control28=IDC_LIST3,listbox,1352745216
Control29=IDC_LIST4,listbox,1352745216

[DLG:"IDD_DTDI_DIALOG$(_POLYGONE)$(_POLYGONE)"]
Type=1
Class=?
ControlCount=30
Control1=IDC_UNLOAD_1,button,1342242816
Control2=IDC_CLEAR_1,button,1342242816
Control3=IDC_STATIC,button,1342177287
Control4=IDC_UNLOAD_2,button,1342242816
Control5=IDC_CLEAR_2,button,1342242816
Control6=IDC_STATIC,button,1342177287
Control7=IDC_UNLOAD_3,button,1342242816
Control8=IDC_CLEAR_3,button,1342242816
Control9=IDC_STATIC,button,1342177287
Control10=IDC_UNLOAD_4,button,1342242816
Control11=IDC_CLEAR_4,button,1342242816
Control12=IDC_STATIC,button,1342177287
Control13=IDC_CLEAR_ALL_SLOTS,button,1342242816
Control14=IDC_UNLOAD_ALL_SLOTS,button,1342242816
Control15=IDC_MERGE_FILES,button,1342177280
Control16=IDC_StatusMsg1,edit,1350568004
Control17=IDC_StatusMsg2,edit,1350567940
Control18=IDC_StatusMsg3,edit,1350567940
Control19=IDC_StatusMsg4,edit,1350567940
Control20=IDC_REFRESH,button,1342177280
Control21=IDC_OPTIONS,button,1342177280
Control22=IDC_CREATE_1,button,1342242816
Control23=IDC_CREATE_2,button,1342242816
Control24=IDC_CREATE_3,button,1342242816
Control25=IDC_CREATE_4,button,1342242816
Control26=IDC_LIST1,listbox,1352753408
Control27=IDC_LIST2,listbox,1352745216
Control28=IDC_LIST3,listbox,1352745216
Control29=IDC_LIST4,listbox,1352745216
Control30=IDC_UNLOAD_POLYGONE,button,1342177280

[DLG:IDD_OPTIONS_DIALOG (_JORDAN)]
Type=1
Class=?
ControlCount=6
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_MSNFILE,button,1342181379
Control4=IDC_ResimAll,button,1476399107
Control5=IDC_ResimMiss,button,1476399107
Control6=IDC_NoResim,button,1342181379

