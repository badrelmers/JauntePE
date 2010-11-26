# Microsoft Developer Studio Project File - Name="diStorm3" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=diStorm3 - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "diStorm3.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "diStorm3.mak" CFG="diStorm3 - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "diStorm3 - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "diStorm3 - Win32 ReleaseFull" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "diStorm3 - Win32 Release"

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
# ADD CPP /nologo /G6 /MD /w /W0 /O1 /Ob2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "LIBDISTORM" /D "SUPPORT_64BIT_OFFSET" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\diStorm.lib"

!ELSEIF  "$(CFG)" == "diStorm3 - Win32 ReleaseFull"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "diStorm3___Win32_ReleaseFull"
# PROP BASE Intermediate_Dir "diStorm3___Win32_ReleaseFull"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseFull"
# PROP Intermediate_Dir "ReleaseFull"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /w /W0 /O1 /Ob2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "LIBDISTORM" /D "SUPPORT_64BIT_OFFSET" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /w /W0 /O1 /Ob2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "LIBDISTORM" /D "SUPPORT_64BIT_OFFSET" /D "GIVE_DECODE_STRS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\diStorm.lib"
# ADD LIB32 /nologo /out:"..\diStormFull.lib"

!ENDIF 

# Begin Target

# Name "diStorm3 - Win32 Release"
# Name "diStorm3 - Win32 ReleaseFull"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\decoder.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\distorm.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\instructions.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\insts.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\mnemonics.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\operands.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\prefix.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\textdefs.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\wstring.c
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\x86defs.c
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\config.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\decoder.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\distorm.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\instructions.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\insts.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\mnemonics.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\operands.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\prefix.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\textdefs.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\wstring.h
# End Source File
# Begin Source File

SOURCE=..\..\..\..\SourceForLibs\diStorm3\x86defs.h
# End Source File
# End Group
# End Target
# End Project
