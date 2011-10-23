# Microsoft Developer Studio Project File - Name="jauntePErt" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=jauntePErt - Win32 ReleaseDef
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "jauntePErt.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "jauntePErt.mak" CFG="jauntePErt - Win32 ReleaseDef"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "jauntePErt - Win32 ReleaseDef" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseLog" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseLrg" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseMin" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseReg" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseWFS" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseShl" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseDrv" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseNTO" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "jauntePErt - Win32 ReleaseDbg" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDef"
# PROP BASE Intermediate_Dir "ReleaseDef"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDef"
# PROP Intermediate_Dir "ReleaseDef"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_DEFBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "_FULBUILD" /d "_DEFBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseDef/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseLog"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseLog"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLog"
# PROP Intermediate_Dir "ReleaseLog"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_DEFBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LOGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_DEFBUILD" /d "_PWDBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_FULBUILD" /d "_LOGBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseDef/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseLog/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseLrg"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseLrg"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLrg"
# PROP Intermediate_Dir "ReleaseLrg"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LOGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LRGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_LOGBUILD" /d "_PWDBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_FULBUILD" /d "_LRGBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseLog/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseLrg/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseMin"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseMin"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMin"
# PROP Intermediate_Dir "ReleaseMin"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LRGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /Ob1 /Gf /Gy /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_LRGBUILD" /d "_PWDBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_MINBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseLrg/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseReg"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseReg"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseReg"
# PROP Intermediate_Dir "ReleaseReg"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_REGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_MINBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_REGBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseReg/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseWFS"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseWFS"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseWFS"
# PROP Intermediate_Dir "ReleaseWFS"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_WFSBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_MINBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_WFSBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseWFS/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseShl"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseShl"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseShl"
# PROP Intermediate_Dir "ReleaseShl"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_SHLBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_MINBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_SHLBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseShl/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseDrv"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseDrv"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDrv"
# PROP Intermediate_Dir "ReleaseDrv"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_DRVBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_MINBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_DRVBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseDrv/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseNTO"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseNTO"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseNTO"
# PROP Intermediate_Dir "ReleaseNTO"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_MINBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_NTOBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_MINBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_FULBUILD" /d "_NTOBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseMin/jauntePE.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseNTO/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "jauntePErt___Win32_ReleaseDbg"
# PROP BASE Intermediate_Dir "jauntePErt___Win32_ReleaseDbg"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDbg"
# PROP Intermediate_Dir "ReleaseDbg"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LOGBUILD" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /G6 /MD /W3 /O1 /I "..\_lib" /I "..\..\..\Source\jauntePErt\Resource" /D "_FULBUILD" /D "_LOGBUILD" /D "_LOGDEBUG" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "JAUNTEPERT_EXPORTS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_FULBUILD" /d "_LOGBUILD" /d "_PWDBUILD" /d "NDEBUG"
# ADD RSC /l 0x409 /d "_FULBUILD" /d "_DBGBUILD" /d "_PWDBUILD" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseLog/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2
# ADD LINK32 kernel32.lib user32.lib /nologo /base:"0x4A500000" /version:0.5 /dll /pdb:none /map /machine:I386 /out:"ReleaseDbg/jauntePE32.dll" /libpath:"..\_lib" /release /opt:nowin98 /opt:ref /opt:icf,2

!ENDIF 

# Begin Target

# Name "jauntePErt - Win32 ReleaseDef"
# Name "jauntePErt - Win32 ReleaseLog"
# Name "jauntePErt - Win32 ReleaseLrg"
# Name "jauntePErt - Win32 ReleaseMin"
# Name "jauntePErt - Win32 ReleaseReg"
# Name "jauntePErt - Win32 ReleaseWFS"
# Name "jauntePErt - Win32 ReleaseShl"
# Name "jauntePErt - Win32 ReleaseDrv"
# Name "jauntePErt - Win32 ReleaseNTO"
# Name "jauntePErt - Win32 ReleaseDbg"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\apiHooks.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\appLog.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\discovery.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\fakeDir.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\fakeDrvs.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\ipcData.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\main.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\main.def
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\main.rc
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\md5.c

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\memIni.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaPrc.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaReg.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegHook.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegHookNt.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegLvl1.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegLvl3.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegLvl4.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegLvl5.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegMisc.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaWFS.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaWFSHook.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaWFSHookNt.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\rijndael.c

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\rsa_rc4.c

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\shellMod.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\stopAnnoy.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\utility.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\win32.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\winIdent.cpp

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\defines.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\discovery.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\fakeDir.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\fakeDrvs.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\frameWork.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\ipcData.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\md5.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\pipeData.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaReg.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaRegHookNt.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\portaWFSHookNt.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\resource.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\rijndael.h

!IF  "$(CFG)" == "jauntePErt - Win32 ReleaseDef"

# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLog"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseLrg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseMin"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseReg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseWFS"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseShl"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDrv"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseNTO"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ELSEIF  "$(CFG)" == "jauntePErt - Win32 ReleaseDbg"

# PROP BASE Exclude_From_Build 1
# PROP Exclude_From_Build 1

!ENDIF 

# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\discon.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\fakehdd.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\filesys.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\main.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\manifest.bin
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\manifest64.bin
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\registry.ico
# End Source File
# Begin Source File

SOURCE=..\..\..\Source\jauntePErt\Resource\usb.ico
# End Source File
# End Group
# End Target
# End Project
