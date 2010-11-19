# Microsoft Developer Studio Project File - Name="JPEConfigure" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=JPEConfigure - Win32 DebugU
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "JPEConfigure.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "JPEConfigure.mak" CFG="JPEConfigure - Win32 DebugU"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "JPEConfigure - Win32 ReleaseA" (based on "Win32 (x86) Application")
!MESSAGE "JPEConfigure - Win32 DebugA" (based on "Win32 (x86) Application")
!MESSAGE "JPEConfigure - Win32 ReleaseU" (based on "Win32 (x86) Application")
!MESSAGE "JPEConfigure - Win32 DebugU" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "JPEConfigure - Win32 ReleaseA"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseA"
# PROP BASE Intermediate_Dir "ReleaseA"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseA"
# PROP Intermediate_Dir "ReleaseA"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEConfigure - Win32 DebugA"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugA"
# PROP BASE Intermediate_Dir "DebugA"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugA"
# PROP Intermediate_Dir "DebugA"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ELSEIF  "$(CFG)" == "JPEConfigure - Win32 ReleaseU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JPEConfigure___Win32_ReleaseU"
# PROP BASE Intermediate_Dir "JPEConfigure___Win32_ReleaseU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseU"
# PROP Intermediate_Dir "ReleaseU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEConfigure - Win32 DebugU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "JPEConfigure___Win32_DebugU"
# PROP BASE Intermediate_Dir "JPEConfigure___Win32_DebugU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugU"
# PROP Intermediate_Dir "DebugU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FD /GZ /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEConfigure\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ENDIF 

# Begin Target

# Name "JPEConfigure - Win32 ReleaseA"
# Name "JPEConfigure - Win32 DebugA"
# Name "JPEConfigure - Win32 ReleaseU"
# Name "JPEConfigure - Win32 DebugU"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\dialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\genlDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\help.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\helpDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\main.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\Resource\main.rc
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\mainDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\path.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\persDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\string.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\dialog.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\frameWork.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\genlDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\help.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\helpDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\main.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\mainDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\path.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\persDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\Resource\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\string.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\Resource\main.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEConfigure\Resource\manifest.bin
# End Source File
# End Group
# End Target
# End Project
