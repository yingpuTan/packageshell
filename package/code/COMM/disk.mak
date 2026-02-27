# Microsoft Visual C++ generated build script - Do not modify

PROJ = DISK
DEBUG = 1
PROGTYPE = 1
CALLER = yyy.exe
ARGS = 
DLLS = 
D_RCDEFINES = /d_DEBUG 
R_RCDEFINES = /dNDEBUG 
ORIGIN = MSVC
ORIGIN_VER = 1.00
PROJPATH = E:\SOURCE\DISK\DEBUG\
USEMFC = 1
CC = cl
CPP = cl
CXX = cl
CCREATEPCHFLAG = 
CPPCREATEPCHFLAG = /YcSTDAFX.H
CUSEPCHFLAG = 
CPPUSEPCHFLAG = /YuSTDAFX.H
FIRSTC =             
FIRSTCPP = STDAFX.CPP  
RC = rc
CFLAGS_D_WDLL = /nologo /G2 /Zp1 /Gy /W3 /Zi /ALw /Gx- /Od /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_MBCS" /D "_USRDLL" /FR /GD /GEf /Fd"DISK.PDB" 
CFLAGS_R_WDLL = /nologo /Zp1 /W3 /ALw /Gx- /O1 /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_MBCS" /D "_USRDLL" /FR /GD /GEf 
LFLAGS_D_WDLL = /NOLOGO /NOD /NOE /PACKC:61440 /ALIGN:16 /ONERROR:NOEXE /CO /MAP:FULL
LFLAGS_R_WDLL = /NOLOGO /NOD /NOE /PACKC:61440 /ALIGN:16 /ONERROR:NOEXE /MAP:FULL
LIBS_D_WDLL = lafxdwd oldnames libw ldllcew winsock commdlg.lib olecli.lib olesvr.lib shell.lib 
LIBS_R_WDLL = lafxdw oldnames libw ldllcew winsock commdlg.lib olecli.lib olesvr.lib shell.lib 
RCFLAGS = /i.. 
RESFLAGS = 
RUNFLAGS = 
DEFFILE = ..\DISK.DEF
OBJS_EXT = 
LIBS_EXT = 
!if "$(DEBUG)" == "1"
CFLAGS = $(CFLAGS_D_WDLL)
LFLAGS = $(LFLAGS_D_WDLL)
LIBS = $(LIBS_D_WDLL)
MAPFILE = nul
RCDEFINES = $(D_RCDEFINES)
!else
CFLAGS = $(CFLAGS_R_WDLL)
LFLAGS = $(LFLAGS_R_WDLL)
LIBS = $(LIBS_R_WDLL)
MAPFILE = nul
RCDEFINES = $(R_RCDEFINES)
!endif
!if [if exist MSVC.BND del MSVC.BND]
!endif
SBRS = STDAFX.SBR \
		DISK.SBR \
		MSGWND.SBR \
		COMMIMPL.SBR \
		READHQ.SBR


STDAFX_DEP = e:\source\disk\stdafx.h \
	e:\source\comm\sscomm.h \
	e:\source\comm\struct.h \
	e:\source\comm\readhq.h \
	e:\source\comm\phcomm.h


DISK_DEP = e:\source\disk\stdafx.h \
	e:\source\comm\sscomm.h \
	e:\source\comm\struct.h \
	e:\source\comm\readhq.h \
	e:\source\comm\phcomm.h \
	e:\source\disk\disk.h \
	e:\source\disk\commimpl.h


MSGWND_DEP = e:\source\disk\stdafx.h \
	e:\source\comm\sscomm.h \
	e:\source\comm\struct.h \
	e:\source\comm\readhq.h \
	e:\source\comm\phcomm.h \
	e:\source\disk\disk.h \
	e:\source\disk\msgwnd.h \
	e:\source\disk\commimpl.h


COMMIMPL_DEP = e:\source\disk\stdafx.h \
	e:\source\comm\sscomm.h \
	e:\source\comm\struct.h \
	e:\source\comm\readhq.h \
	e:\source\comm\phcomm.h \
	e:\source\disk\disk.h \
	e:\source\disk\commimpl.h \
	e:\source\disk\msgwnd.h


READHQ_DEP = e:\source\comm\readhq.h \
	e:\source\comm\sscomm.h \
	e:\source\comm\phcomm.h \
	e:\source\comm\struct.h


DISK_RCDEP = e:\source\disk\res\disk.rc2


all:	$(PROJ).DLL $(PROJ).BSC

STDAFX.OBJ:	..\STDAFX.CPP $(STDAFX_DEP)
	$(CPP) $(CFLAGS) $(CPPCREATEPCHFLAG) /c ..\STDAFX.CPP

DISK.OBJ:	..\DISK.CPP $(DISK_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c ..\DISK.CPP

MSGWND.OBJ:	..\MSGWND.CPP $(MSGWND_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c ..\MSGWND.CPP

COMMIMPL.OBJ:	..\COMMIMPL.CPP $(COMMIMPL_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c ..\COMMIMPL.CPP

READHQ.OBJ:	..\..\COMM\READHQ.CPP $(READHQ_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c ..\..\COMM\READHQ.CPP

DISK.RES:	..\DISK.RC $(DISK_RCDEP)
	$(RC) $(RCFLAGS) $(RCDEFINES) -r -FoE:\SOURCE\DISK\DEBUG\DISK.RES ..\DISK.RC


$(PROJ).DLL::	DISK.RES

$(PROJ).DLL::	STDAFX.OBJ DISK.OBJ MSGWND.OBJ COMMIMPL.OBJ READHQ.OBJ $(OBJS_EXT) $(DEFFILE)
	echo >NUL @<<$(PROJ).CRF
STDAFX.OBJ +
DISK.OBJ +
MSGWND.OBJ +
COMMIMPL.OBJ +
READHQ.OBJ +
$(OBJS_EXT)
$(PROJ).DLL
$(MAPFILE)
c:\msvc\lib\+
c:\msvc\mfc\lib\+
$(LIBS)
$(DEFFILE);
<<
	link $(LFLAGS) @$(PROJ).CRF
	$(RC) $(RESFLAGS) DISK.RES $@
	@copy $(PROJ).CRF MSVC.BND
	implib /nowep $(PROJ).LIB $(PROJ).DLL

$(PROJ).DLL::	DISK.RES
	if not exist MSVC.BND 	$(RC) $(RESFLAGS) DISK.RES $@

run: $(PROJ).DLL
	$(PROJ) $(RUNFLAGS)


$(PROJ).BSC: $(SBRS)
	bscmake @<<
/o$@ $(SBRS)
<<
