# Microsoft Developer Studio Project File - Name="JPEIsoApp" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=JPEIsoApp - Win32 DebugCleanup
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "JPEIsoApp.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "JPEIsoApp.mak" CFG="JPEIsoApp - Win32 DebugCleanup"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "JPEIsoApp - Win32 DebugMaker" (based on "Win32 (x86) Application")
!MESSAGE "JPEIsoApp - Win32 ReleaseMaker" (based on "Win32 (x86) Application")
!MESSAGE "JPEIsoApp - Win32 DebugLoader" (based on "Win32 (x86) Application")
!MESSAGE "JPEIsoApp - Win32 ReleaseLoader" (based on "Win32 (x86) Application")
!MESSAGE "JPEIsoApp - Win32 DebugCleanup" (based on "Win32 (x86) Application")
!MESSAGE "JPEIsoApp - Win32 ReleaseCleanup" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "JPEIsoApp - Win32 DebugMaker"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "JPEIsoApp___Win32_DebugMaker"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_DebugMaker"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMaker"
# PROP Intermediate_Dir "DebugMaker"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "Lib" /I "Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /GZ /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_MAKER" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_BUILD_MAKER"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"Lib"
# ADD LINK32 kernel32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /out:"Debug/JPEMaker.exe" /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEIsoApp - Win32 ReleaseMaker"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JPEIsoApp___Win32_ReleaseMaker"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_ReleaseMaker"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMaker"
# PROP Intermediate_Dir "ReleaseMaker"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "Lib" /I "Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_MAKER" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_BUILD_MAKER"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"Lib"
# ADD LINK32 kernel32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /out:"Release/JPEMaker.exe" /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEIsoApp - Win32 DebugLoader"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "JPEIsoApp___Win32_DebugLoader"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_DebugLoader"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLoader"
# PROP Intermediate_Dir "DebugLoader"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "Lib" /I "Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /GZ /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_BUILD_LOADER"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /libpath:"Lib"
# ADD LINK32 kernel32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /out:"Debug/JPELoader.exe" /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEIsoApp - Win32 ReleaseLoader"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JPEIsoApp___Win32_ReleaseLoader"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_ReleaseLoader"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLoader"
# PROP Intermediate_Dir "ReleaseLoader"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "Lib" /I "Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_BUILD_LOADER"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /libpath:"Lib"
# ADD LINK32 kernel32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /out:"Release/JPELoader.exe" /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEIsoApp - Win32 DebugCleanup"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "JPEIsoApp___Win32_DebugCleanup"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_DebugCleanup"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugCleanup"
# PROP Intermediate_Dir "DebugCleanup"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "Lib" /I "Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /GZ /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MDd /W3 /Zi /Od /Gf /Gy /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_CLEANUP" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_BUILD_CLEANUP"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /debug /machine:I386 /out:"Builds\Debug/JPELoader.exe" /libpath:"Lib" /opt:nowin98
# ADD LINK32 kernel32.lib /nologo /subsystem:console /pdb:none /debug /machine:I386 /out:"Debug/JPECleanup.exe" /libpath:"..\_lib" /opt:nowin98

!ELSEIF  "$(CFG)" == "JPEIsoApp - Win32 ReleaseCleanup"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "JPEIsoApp___Win32_ReleaseCleanup"
# PROP BASE Intermediate_Dir "JPEIsoApp___Win32_ReleaseCleanup"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseCleanup"
# PROP Intermediate_Dir "ReleaseCleanup"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "Lib" /I "Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_LOADER" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /Ob2 /I "..\_lib" /I "..\..\..\Source\JPEIsoApp\Resource" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_BUILD_CLEANUP" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_BUILD_LOADER"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_BUILD_LOADER"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:windows /pdb:none /machine:I386 /out:"Builds\Release/JPELoader.exe" /libpath:"Lib" /opt:nowin98
# ADD LINK32 kernel32.lib /nologo /subsystem:console /pdb:none /machine:I386 /out:"Release/JPECleanup.exe" /libpath:"..\_lib" /opt:nowin98

!ENDIF 

# Begin Target

# Name "JPEIsoApp - Win32 DebugMaker"
# Name "JPEIsoApp - Win32 ReleaseMaker"
# Name "JPEIsoApp - Win32 DebugLoader"
# Name "JPEIsoApp - Win32 ReleaseLoader"
# Name "JPEIsoApp - Win32 DebugCleanup"
# Name "JPEIsoApp - Win32 ReleaseCleanup"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\eresource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\Resource\JPEIsoApp.rc
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\main.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\version.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\eresource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\frameWork.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\Resource\resource.h
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\version.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\Resource\main.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\JPEIsoApp\Resource\manifest.bin
# End Source File
# End Group
# Begin Group "lzma"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzFind.c
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzFind.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzFindMt.c
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzFindMt.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzHash.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzmaDec.c
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzmaDec.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzmaEnc.c
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\LzmaEnc.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\Threads.c
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\Threads.h
# End Source File
# Begin Source File

SOURCE=..\..\..\SourceForLibs\lzma\Types.h
# End Source File
# End Group
# End Target
# End Project
