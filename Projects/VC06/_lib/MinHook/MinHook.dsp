# Microsoft Developer Studio Project File - Name="MinHook" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=MinHook - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MinHook.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MinHook.mak" CFG="MinHook - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MinHook - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "MinHook - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MinHook - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G6 /MD /W3 /GX- /O1 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\MinHook32.lib"

!ELSEIF  "$(CFG)" == "MinHook - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ  /c
# ADD CPP /nologo /G6 /MDd /W3 /Gm- /GX- /Zi /Od /Gf /Gy /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /FD /GZ  /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\MinHook32d.lib"

!ENDIF 

# Begin Target

# Name "MinHook - Win32 Release"
# Name "MinHook - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\buffer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\export.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE32\hde32.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE64\src\hde64.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\hook.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\thread.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\trampoline.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\buffer.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE32\hde32.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE64\include\hde64.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\hook.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\MinHook.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\pstdint.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE32\table32.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\HDE64\src\table64.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\thread.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\MinHook\trampoline.h
# End Source File
# End Group
# End Target
# End Project
