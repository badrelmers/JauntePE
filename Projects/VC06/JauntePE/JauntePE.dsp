# Microsoft Developer Studio Project File - Name="JauntePE" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=JauntePE - Win32 DebugA
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "JauntePE.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "JauntePE.mak" CFG="JauntePE - Win32 DebugA"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "JauntePE - Win32 DebugA" (based on "Win32 (x86) Application")
!MESSAGE "JauntePE - Win32 DebugU" (based on "Win32 (x86) Application")
!MESSAGE "JauntePE - Win32 ReleaseA" (based on "Win32 (x86) Application")
!MESSAGE "JauntePE - Win32 ReleaseU" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "JauntePE - Win32 DebugA"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "DebugA"
# PROP BASE Intermediate_Dir "DebugA"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "DebugA"
# PROP Intermediate_Dir "DebugA"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "VER060" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "VER060"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 DebugU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JauntePE___Win32_DebugU"
# PROP BASE Intermediate_Dir "JauntePE___Win32_DebugU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "DebugU"
# PROP Intermediate_Dir "DebugU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /Od /Gf /Gy /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "VER030" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /D "VER060" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "VER030"
# ADD RSC /l 0x409 /d "_DEBUG" /d "VER060"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"..\_lib"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseA"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JauntePE___Win32_ReleaseA"
# PROP BASE Intermediate_Dir "JauntePE___Win32_ReleaseA"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseA"
# PROP Intermediate_Dir "ReleaseA"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /Od /Gf /Gy /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "VER030" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "VER060" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "VER030"
# ADD RSC /l 0x409 /d "_DEBUG" /d "VER060"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseU"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JauntePE___Win32_ReleaseU"
# PROP BASE Intermediate_Dir "JauntePE___Win32_ReleaseU"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseU"
# PROP Intermediate_Dir "ReleaseU"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /Od /Gf /Gy /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /D "VER030" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\JauntePE\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_UNICODE" /D "UNICODE" /D "VER060" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "VER030"
# ADD RSC /l 0x409 /d "_DEBUG" /d "VER060"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"..\_lib" /opt:nowin98

!ENDIF 

# Begin Target

# Name "JauntePE - Win32 DebugA"
# Name "JauntePE - Win32 DebugU"
# Name "JauntePE - Win32 ReleaseA"
# Name "JauntePE - Win32 ReleaseU"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\about.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\cabX.cpp

!IF  "$(CFG)" == "JauntePE - Win32 DebugA"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 DebugU"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseA"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseU"

# ADD CPP /O1 /Ob1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\commands.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\dialog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\discovery.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\eresource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\graphics.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\help.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\hexEdit.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\launchEdit.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\locale.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\main.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\main.rc
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\msgDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\msiX.cpp

!IF  "$(CFG)" == "JauntePE - Win32 DebugA"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 DebugU"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseA"

!ELSEIF  "$(CFG)" == "JauntePE - Win32 ReleaseU"

# ADD CPP /O1 /Ob1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\path.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pfsTabDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgEdit.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgMake.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgsList.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\prefsEdit.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\regEdit.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\registry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\regTabDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\shell.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\string.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\support.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\syncDirs.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\treeView.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\version.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\waitDlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\zip.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\about.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\cabX.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\commctrlx.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\config.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\dialog.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\discovery.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\eresource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\frameWork.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\graphics.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\help.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\hexEdit.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\launchEdit.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\listView.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\locale.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\main.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\msgDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\msiX.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\path.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgEdit.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgMake.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\pkgsList.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\prefsEdit.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\regEdit.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\registry.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\shell.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\string.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\support.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\syncDirs.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\treeView.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\version.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\waitDlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\zip.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\back.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\excluded.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\included.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\install.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\main.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\manifest.bin
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\mergedexc.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\mergedinc.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\new.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\newfolder.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\open.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\pkgedtadv.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\run.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\save.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\stlport_powered_red.bmp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typebinary.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typedword.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typeexpandsz.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typelink.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typemultisz.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typenone.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typeresourcelist.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\typesz.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\viewchoose.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JauntePE\Resource\wizhead.bmp
# End Source File
# End Group
# End Target
# End Project
