# Microsoft Developer Studio Project File - Name="JPECmdline" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=JPECmdline - Win32 DebugU
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "JPECmdline.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "JPECmdline.mak" CFG="JPECmdline - Win32 DebugU"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "JPECmdline - Win32 ReleaseA" (based on "Win32 (x86) Application")
!MESSAGE "JPECmdline - Win32 DebugA" (based on "Win32 (x86) Application")
!MESSAGE "JPECmdline - Win32 ReleaseU" (based on "Win32 (x86) Application")
!MESSAGE "JPECmdline - Win32 DebugU" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "JPECmdline - Win32 ReleaseA"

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
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPELaunchers\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "CMDLINE" /d "CMDL_MBCS"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPECmdline - Win32 DebugA"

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
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPELaunchers\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "CMDLINE" /d "CMDL_MBCS"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ELSEIF  "$(CFG)" == "JPECmdline - Win32 ReleaseU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JPECmdline___Win32_ReleaseU"
# PROP BASE Intermediate_Dir "JPECmdline___Win32_ReleaseU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseU"
# PROP Intermediate_Dir "ReleaseU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPECmdline\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JPELaunchers\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "CMDLINE" /d "CMDL_UC"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPECmdline - Win32 DebugU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "JPECmdline___Win32_DebugU"
# PROP BASE Intermediate_Dir "JPECmdline___Win32_DebugU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugU"
# PROP Intermediate_Dir "DebugU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPECmdline\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FD /GZ /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPELaunchers\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "CMDLINE" /d "CMDL_UC"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ENDIF 

# Begin Target

# Name "JPECmdline - Win32 ReleaseA"
# Name "JPECmdline - Win32 DebugA"
# Name "JPECmdline - Win32 ReleaseU"
# Name "JPECmdline - Win32 DebugU"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\apiHooks.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\app.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\eresource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\launchPad.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\main.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\main.rc
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\profile.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\settings.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\sstring.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\system.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\version.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\apiHooks.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\app.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\eresource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\frameWork.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\pipeData.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\profile.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\settings.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\sstring.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\standAlone.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\system.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\version.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\winstream.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\about.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\build.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\discover.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\group.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\help.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\main.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\mainCmd.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\mainMin.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\manifest.bin
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\manifest64.bin
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPELaunchers\Resource\settings.ico
# End Source File
# End Group
# End Target
# End Project
