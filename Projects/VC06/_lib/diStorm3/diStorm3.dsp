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
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe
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
# Begin Target

# Name "diStorm3 - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Source\decoder.c
# End Source File
# Begin Source File

SOURCE=.\Source\distorm.c
# End Source File
# Begin Source File

SOURCE=.\Source\instructions.c
# End Source File
# Begin Source File

SOURCE=.\Source\insts.c
# End Source File
# Begin Source File

SOURCE=.\Source\mnemonics.c
# End Source File
# Begin Source File

SOURCE=.\Source\operands.c
# End Source File
# Begin Source File

SOURCE=.\Source\prefix.c
# End Source File
# Begin Source File

SOURCE=.\Source\textdefs.c
# End Source File
# Begin Source File

SOURCE=.\Source\wstring.c
# End Source File
# Begin Source File

SOURCE=.\Source\x86defs.c
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Source\config.h
# End Source File
# Begin Source File

SOURCE=.\Source\decoder.h
# End Source File
# Begin Source File

SOURCE=.\Source\distorm.h
# End Source File
# Begin Source File

SOURCE=.\Source\instructions.h
# End Source File
# Begin Source File

SOURCE=.\Source\insts.h
# End Source File
# Begin Source File

SOURCE=.\Source\mnemonics.h
# End Source File
# Begin Source File

SOURCE=.\Source\operands.h
# End Source File
# Begin Source File

SOURCE=.\Source\prefix.h
# End Source File
# Begin Source File

SOURCE=.\Source\textdefs.h
# End Source File
# Begin Source File

SOURCE=.\Source\wstring.h
# End Source File
# Begin Source File

SOURCE=.\Source\x86defs.h
# End Source File
# End Group
# End Target
# End Project
