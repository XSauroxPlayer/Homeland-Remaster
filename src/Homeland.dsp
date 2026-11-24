# Microsoft Developer Studio Project File - Name="Homeland" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=Homeland - Win32 Debug_MemCheck
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Homeland.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Homeland.mak" CFG="Homeland - Win32 Debug_MemCheck"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Homeland - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Homeland - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "Homeland - Win32 ReleaseDebug" (based on "Win32 (x86) Application")
!MESSAGE "Homeland - Win32 Debug_MemCheck" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=xicl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Homeland - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\Release"
# PROP BASE Intermediate_Dir ".\Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\Release"
# PROP Intermediate_Dir ".\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD -Qwr653 /c
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 DDraw.lib dxguid.lib WinMM.lib DSound.lib DInput.lib /nologo /version:56 /subsystem:windows /map /debug /debugtype:both /machine:I386
# SUBTRACT LINK32 /incremental:yes

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\Debug"
# PROP BASE Intermediate_Dir ".\Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\Debug"
# PROP Intermediate_Dir ".\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 Ddraw.lib dxguid.lib WinMM.lib DSound.lib DInput.lib /nologo /version:0.60 /subsystem:windows /incremental:no /map /debug /debugtype:both /machine:I386
# SUBTRACT LINK32 /verbose /profile /nodefaultlib

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Homeland"
# PROP BASE Intermediate_Dir "Homeland"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Homeland"
# PROP Intermediate_Dir "Homeland"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /D "DEBUG_ASSERT" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink.exe
# ADD BASE LINK32 DDraw.lib dxguid.lib WinMM.lib DSound.lib /nologo /version:56 /subsystem:windows /incremental:yes /machine:I386
# SUBTRACT BASE LINK32 /map /debug
# ADD LINK32 DDraw.lib dxguid.lib WinMM.lib DSound.lib DInput.lib /nologo /version:56 /subsystem:windows /incremental:yes /machine:I386
# SUBTRACT LINK32 /map /debug

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Homelan0"
# PROP BASE Intermediate_Dir "Homelan0"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Homelan0"
# PROP Intermediate_Dir "Homelan0"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=xilink.exe
# ADD BASE LINK32 Ddraw.lib dxguid.lib WinMM.lib DSound.lib DInput.lib /nologo /version:0.60 /subsystem:windows /incremental:no /map /debug /debugtype:both /machine:I386
# SUBTRACT BASE LINK32 /verbose /profile /nodefaultlib
# ADD LINK32 Ddraw.lib dxguid.lib WinMM.lib DSound.lib DInput.lib /nologo /version:0.60 /subsystem:windows /incremental:no /map /debug /debugtype:both /machine:I386
# SUBTRACT LINK32 /verbose /profile /nodefaultlib

!ENDIF 

# Begin Target

# Name "Homeland - Win32 Release"
# Name "Homeland - Win32 Debug"
# Name "Homeland - Win32 ReleaseDebug"
# Name "Homeland - Win32 Debug_MemCheck"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;hpj;bat;for;f90"
# Begin Source File

SOURCE=.\AboutDlg.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\AddKey.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\AddWorld.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Armour.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ArmourProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\assert.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\AStar.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\avisurface.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Bag.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Bitmap.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\BookProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\BuildWorld.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\CaltropProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Caltrops.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ChoosePlayerImage.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Combat.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\CombatButtons.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\CombatPref.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Container.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ContainerProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ControlPanel.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\CrashPath.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\CreateCharacter.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Credits.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDEdit.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\dderrmsg.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDialog.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDListBox.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDObjects.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDProgress.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDRectTracker.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDScrollBar.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DDString.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dibitmap.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dibpal.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DirectDraw.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DirectDrawButton.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DirectSound.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DMouse.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DrawBridgeProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DSound.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EquipWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventListDialog.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPreviewWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPage.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageGeneral.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageGive.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageJoin.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageLearnSpell.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageSleep.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\EventPropertySheet.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Explosion.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\FileErrors.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\FileIO.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\FireBomb.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\FloorChangeProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GameEvent.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Globals.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Group.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupAttack.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupControls.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupFormation.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupName.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupOrdering.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupTree.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\GroupTreeCtrl.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Hdr.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Homeland.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Homeland.rc

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\HotKey.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\HumanColor.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Inventory.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Items.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Junk.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\KeyList.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\KeyProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Keys.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\KeySelection.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Land.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LandInfo.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LeverProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LightSource.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LightSourceDlg.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LightSourceProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\List.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ListDragBox.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Lists.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\LoadGame.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Magic.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MagicProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MagicProperties.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Map.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Mapcell.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MapCellEdit.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MapDraw.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Mapio.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MapLight.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Member.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MenuFlipWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Message.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MessageBox.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Midistrm.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Missile.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MissileProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Mmio.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ModifyLand.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ModifyWorld.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Money.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MoneyDlg.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MonGenProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MonsterGenerator.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MoveLand.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\NewGame.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\NewWorld.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Obj_hold.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Object.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ObjProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\OptionsSave.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PalAnim.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Point3D.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PointDialog.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Potions.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PowerCube.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Progress.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PropDragon.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PropUndead.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Randdev.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\RandList.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\RandomMessage.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\Recycle.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Rename.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SaveGame.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Scenery.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Scroll.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SelectObject.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SetupWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Sign.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Skill.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Spells.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpellsAir.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpellsEarth.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpellsFire.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpellsWater.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Splash.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpriteInfo.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\SpriteTest.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StairsProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StateButton.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StateMachinceProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StatusWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

# ADD CPP /Yc"stdafx.h"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

# ADD CPP /Yc"stdafx.h"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Store.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StoreList.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Story.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\TalkWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Teleport.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\TimeOfDay.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\TimeOfDayDlg.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\TradeWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Traps.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\UnusedNumber.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Useable.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\WallProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Walls.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Wave.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Weapon.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\WeaponProp.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\WeaponUse.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\World.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Wwmap.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\XferWnd.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\AboutDlg.h
# End Source File
# Begin Source File

SOURCE=.\AddKey.h
# End Source File
# Begin Source File

SOURCE=.\AddPlayer.h
# End Source File
# Begin Source File

SOURCE=.\AddWorld.h
# End Source File
# Begin Source File

SOURCE=.\Armour.h
# End Source File
# Begin Source File

SOURCE=.\ArmourProp.h
# End Source File
# Begin Source File

SOURCE=.\assert.h
# End Source File
# Begin Source File

SOURCE=.\AStar.h
# End Source File
# Begin Source File

SOURCE=.\avisurface.h
# End Source File
# Begin Source File

SOURCE=.\Bag.h
# End Source File
# Begin Source File

SOURCE=.\Bitmap.h
# End Source File
# Begin Source File

SOURCE=.\BMInfo.h
# End Source File
# Begin Source File

SOURCE=.\BookProp.h
# End Source File
# Begin Source File

SOURCE=.\BuildWorld.h
# End Source File
# Begin Source File

SOURCE=.\CaltropProp.h
# End Source File
# Begin Source File

SOURCE=.\Caltrops.h
# End Source File
# Begin Source File

SOURCE=.\CastWnd.h
# End Source File
# Begin Source File

SOURCE=.\ChoosePlayerImage.h
# End Source File
# Begin Source File

SOURCE=.\Colors.h
# End Source File
# Begin Source File

SOURCE=.\Combat.h
# End Source File
# Begin Source File

SOURCE=.\CombatButtons.h
# End Source File
# Begin Source File

SOURCE=.\CombatDefs.h
# End Source File
# Begin Source File

SOURCE=.\CombatOptions.h
# End Source File
# Begin Source File

SOURCE=.\CombatPref.h
# End Source File
# Begin Source File

SOURCE=.\CombatWnd.h
# End Source File
# Begin Source File

SOURCE=.\Container.h
# End Source File
# Begin Source File

SOURCE=.\ContainerProp.h
# End Source File
# Begin Source File

SOURCE=.\ControlPanel.h
# End Source File
# Begin Source File

SOURCE=.\CrashPath.h
# End Source File
# Begin Source File

SOURCE=.\CreateCharacter.h
# End Source File
# Begin Source File

SOURCE=.\CreateDungeon.h
# End Source File
# Begin Source File

SOURCE=.\Credits.h
# End Source File
# Begin Source File

SOURCE=.\DDEdit.h
# End Source File
# Begin Source File

SOURCE=.\dderrmsg.h
# End Source File
# Begin Source File

SOURCE=.\DDialog.h
# End Source File
# Begin Source File

SOURCE=.\DDListBox.h
# End Source File
# Begin Source File

SOURCE=.\DDProgress.h
# End Source File
# Begin Source File

SOURCE=.\DDRectTracker.h
# End Source File
# Begin Source File

SOURCE=.\DDScrollBar.h
# End Source File
# Begin Source File

SOURCE=.\DDString.h
# End Source File
# Begin Source File

SOURCE=.\Defs.h
# End Source File
# Begin Source File

SOURCE=.\Diagnose.h
# End Source File
# Begin Source File

SOURCE=.\Dibitmap.h
# End Source File
# Begin Source File

SOURCE=.\DIBPal.h
# End Source File
# Begin Source File

SOURCE=.\DirectDrawButton.h
# End Source File
# Begin Source File

SOURCE=.\DMouse.h
# End Source File
# Begin Source File

SOURCE=.\DrawBridgeProp.h
# End Source File
# Begin Source File

SOURCE=.\DSound.h
# End Source File
# Begin Source File

SOURCE=.\EquipWnd.h
# End Source File
# Begin Source File

SOURCE=.\EventListDialog.h
# End Source File
# Begin Source File

SOURCE=.\EventPreviewWnd.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPage.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageGeneral.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageGive.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageJoin.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageLearnSpell.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertyPageSleep.h
# End Source File
# Begin Source File

SOURCE=.\EventPropertySheet.h
# End Source File
# Begin Source File

SOURCE=.\Explosion.h
# End Source File
# Begin Source File

SOURCE=.\FileErrors.h
# End Source File
# Begin Source File

SOURCE=.\FileIO.h
# End Source File
# Begin Source File

SOURCE=.\FireBomb.h
# End Source File
# Begin Source File

SOURCE=.\FloorChangeProp.h
# End Source File
# Begin Source File

SOURCE=.\Fskill.h
# End Source File
# Begin Source File

SOURCE=.\Fsm.h
# End Source File
# Begin Source File

SOURCE=.\FSMDialog.h
# End Source File
# Begin Source File

SOURCE=.\FSMInfoDlg.h
# End Source File
# Begin Source File

SOURCE=.\gameevent.h
# End Source File
# Begin Source File

SOURCE=.\Globals.h
# End Source File
# Begin Source File

SOURCE=.\Group.h
# End Source File
# Begin Source File

SOURCE=.\GroupControls.h
# End Source File
# Begin Source File

SOURCE=.\GroupFormation.h
# End Source File
# Begin Source File

SOURCE=.\GroupName.h
# End Source File
# Begin Source File

SOURCE=.\GroupOrdering.h
# End Source File
# Begin Source File

SOURCE=.\GroupTree.h
# End Source File
# Begin Source File

SOURCE=.\GroupTreeCtrl.h
# End Source File
# Begin Source File

SOURCE=.\Homeland.h
# End Source File
# Begin Source File

SOURCE=.\HotKey.h
# End Source File
# Begin Source File

SOURCE=.\HumanColor.h
# End Source File
# Begin Source File

SOURCE=.\Inventory.h
# End Source File
# Begin Source File

SOURCE=.\ItemLists.h
# End Source File
# Begin Source File

SOURCE=.\Items.h
# End Source File
# Begin Source File

SOURCE=.\Junk.h
# End Source File
# Begin Source File

SOURCE=.\KeyList.h
# End Source File
# Begin Source File

SOURCE=.\KeyProp.h
# End Source File
# Begin Source File

SOURCE=.\Keys.h
# End Source File
# Begin Source File

SOURCE=.\KeySelection.h
# End Source File
# Begin Source File

SOURCE=.\Land.h
# End Source File
# Begin Source File

SOURCE=.\LeverProp.h
# End Source File
# Begin Source File

SOURCE=.\LightSource.h
# End Source File
# Begin Source File

SOURCE=.\LightSourceDlg.h
# End Source File
# Begin Source File

SOURCE=.\LightSourceProp.h
# End Source File
# Begin Source File

SOURCE=.\Line.h
# End Source File
# Begin Source File

SOURCE=.\List.h
# End Source File
# Begin Source File

SOURCE=.\ListDragBox.h
# End Source File
# Begin Source File

SOURCE=.\LoadGame.h
# End Source File
# Begin Source File

SOURCE=.\Magic.h
# End Source File
# Begin Source File

SOURCE=.\MagicItems.h
# End Source File
# Begin Source File

SOURCE=.\MagicProp.h
# End Source File
# Begin Source File

SOURCE=.\MagicProperties.h
# End Source File
# Begin Source File

SOURCE=.\MainFrmDialog.h
# End Source File
# Begin Source File

SOURCE=.\Manip.h
# End Source File
# Begin Source File

SOURCE=.\Map.h
# End Source File
# Begin Source File

SOURCE=.\Mapcell.h
# End Source File
# Begin Source File

SOURCE=.\MapCellEdit.h
# End Source File
# Begin Source File

SOURCE=.\Member.h
# End Source File
# Begin Source File

SOURCE=.\MenuFlipWnd.h
# End Source File
# Begin Source File

SOURCE=.\Message.h
# End Source File
# Begin Source File

SOURCE=.\MessageBox.h
# End Source File
# Begin Source File

SOURCE=.\Midasdll.h
# End Source File
# Begin Source File

SOURCE=.\Midistrm.h
# End Source File
# Begin Source File

SOURCE=.\Missile.h
# End Source File
# Begin Source File

SOURCE=.\MissileProp.h
# End Source File
# Begin Source File

SOURCE=.\Mmio.h
# End Source File
# Begin Source File

SOURCE=.\modifyland.h
# End Source File
# Begin Source File

SOURCE=.\ModifyWorld.h
# End Source File
# Begin Source File

SOURCE=.\Money.h
# End Source File
# Begin Source File

SOURCE=.\MoneyDlg.h
# End Source File
# Begin Source File

SOURCE=.\MonGenProp.h
# End Source File
# Begin Source File

SOURCE=.\MonsterGenerator.h
# End Source File
# Begin Source File

SOURCE=.\MoveLand.h
# End Source File
# Begin Source File

SOURCE=.\NewGame.h
# End Source File
# Begin Source File

SOURCE=.\NewWorld.h
# End Source File
# Begin Source File

SOURCE=.\NPC.h
# End Source File
# Begin Source File

SOURCE=.\Obj_hold.h
# End Source File
# Begin Source File

SOURCE=.\Object.h
# End Source File
# Begin Source File

SOURCE=.\Objects.h
# End Source File
# Begin Source File

SOURCE=.\ObjProp.h
# End Source File
# Begin Source File

SOURCE=.\OptionsSave.h
# End Source File
# Begin Source File

SOURCE=.\PalAnim.h
# End Source File
# Begin Source File

SOURCE=.\Pevent.h
# End Source File
# Begin Source File

SOURCE=.\Point3D.h
# End Source File
# Begin Source File

SOURCE=.\PointDialog.h
# End Source File
# Begin Source File

SOURCE=.\Potions.h
# End Source File
# Begin Source File

SOURCE=.\PowerCube.h
# End Source File
# Begin Source File

SOURCE=.\Progress.h
# End Source File
# Begin Source File

SOURCE=.\PropDragon.h
# End Source File
# Begin Source File

SOURCE=.\PropUndead.h
# End Source File
# Begin Source File

SOURCE=.\Randdev.h
# End Source File
# Begin Source File

SOURCE=.\RandList.h
# End Source File
# Begin Source File

SOURCE=.\RandomMessage.h
# End Source File
# Begin Source File

SOURCE=.\Recycle.h
# End Source File
# Begin Source File

SOURCE=.\Rename.h
# End Source File
# Begin Source File

SOURCE=.\RGB.h
# End Source File
# Begin Source File

SOURCE=.\Roulette.h
# End Source File
# Begin Source File

SOURCE=.\SaveGame.h
# End Source File
# Begin Source File

SOURCE=.\Scroll.h
# End Source File
# Begin Source File

SOURCE=.\SelectObject.h
# End Source File
# Begin Source File

SOURCE=.\SetupWnd.h
# End Source File
# Begin Source File

SOURCE=.\Sign.h
# End Source File
# Begin Source File

SOURCE=.\Skill.h
# End Source File
# Begin Source File

SOURCE=.\Spells.h
# End Source File
# Begin Source File

SOURCE=.\Splash.h
# End Source File
# Begin Source File

SOURCE=.\SpriteInfo.h
# End Source File
# Begin Source File

SOURCE=.\SpriteTest.h
# End Source File
# Begin Source File

SOURCE=.\StairsProp.h
# End Source File
# Begin Source File

SOURCE=.\StateButton.h
# End Source File
# Begin Source File

SOURCE=.\StateMachinceProp.h
# End Source File
# Begin Source File

SOURCE=.\StatusWnd.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\Store.h
# End Source File
# Begin Source File

SOURCE=.\StoreList.h
# End Source File
# Begin Source File

SOURCE=.\Story.h
# End Source File
# Begin Source File

SOURCE=.\Talk.h
# End Source File
# Begin Source File

SOURCE=.\TalkWnd.h
# End Source File
# Begin Source File

SOURCE=.\Teleport.h
# End Source File
# Begin Source File

SOURCE=.\TimeOfDay.h
# End Source File
# Begin Source File

SOURCE=.\TimeOfDayDlg.h
# End Source File
# Begin Source File

SOURCE=.\Trade.h
# End Source File
# Begin Source File

SOURCE=.\TradeWnd.h
# End Source File
# Begin Source File

SOURCE=.\Traps.h
# End Source File
# Begin Source File

SOURCE=.\UnusedNumber.h
# End Source File
# Begin Source File

SOURCE=.\Useable.h
# End Source File
# Begin Source File

SOURCE=.\Useables.h
# End Source File
# Begin Source File

SOURCE=.\Var.h
# End Source File
# Begin Source File

SOURCE=.\WallProp.h
# End Source File
# Begin Source File

SOURCE=.\walls.h
# End Source File
# Begin Source File

SOURCE=.\Wave.h
# End Source File
# Begin Source File

SOURCE=.\Weapon.h
# End Source File
# Begin Source File

SOURCE=.\WeaponProp.h
# End Source File
# Begin Source File

SOURCE=.\world.h
# End Source File
# Begin Source File

SOURCE=.\XferWnd.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\AddDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AddInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AddUp.bmp
# End Source File
# Begin Source File

SOURCE=".\res\alphabet(13_14).bmp"
# End Source File
# Begin Source File

SOURCE=.\res\alphabet.bmp
# End Source File
# Begin Source File

SOURCE=.\res\alphabet1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\alphabet2.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Alphabet_13x13_Bold_Ariel.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Alphabet_13x13_Bold_Ariel.BMP
# End Source File
# Begin Source File

SOURCE=.\res\altar_lo.bmp
# End Source File
# Begin Source File

SOURCE=.\Altar_LOL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Altar_LOL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Altar_LOL_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AltarDead.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Anvil.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Archer.bmp
# End Source File
# Begin Source File

SOURCE=.\res\arrow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\arrow1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AttribTxt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\AttribWindows.bmp
# End Source File
# Begin Source File

SOURCE=.\res\axe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Axe2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\axe_batt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Axe_Battle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Axeor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\backgrou.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Background.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Background2.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Background3.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background_Equipment_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background_Inventory_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background_Skills_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background_Spells_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Background_Status_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundDim.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundLoad.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundMenuClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundOptions.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundSave.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundStatus.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BackgroundTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Backpack.bmp
# End Source File
# Begin Source File

SOURCE=.\res\backpack.BMP
# End Source File
# Begin Source File

SOURCE=.\res\backpack2.BMP
# End Source File
# Begin Source File

SOURCE=.\res\bag.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bandaid.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bang.wav
# End Source File
# Begin Source File

SOURCE=.\res\Bar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bark_att.bin
# End Source File
# Begin Source File

SOURCE=.\res\barrel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BarrelObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BasicDlg.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bbuild0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bbuild1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bbuild3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bed_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bench.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bfight.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bfight1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bfight2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bfight3.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Big_Pouch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bin00001.bin
# End Source File
# Begin Source File

SOURCE=.\res\bitemsu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bitmap6.bmp
# End Source File
# Begin Source File

SOURCE=.\res\blank.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Blink.bmp
# End Source File
# Begin Source File

SOURCE=.\res\blocks.bmp
# End Source File
# Begin Source File

SOURCE=.\res\blow2.wav
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Bluestone.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Bluestone.BMP
# End Source File
# Begin Source File

SOURCE=.\res\BluestoneInv.BMP
# End Source File
# Begin Source File

SOURCE=.\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00002.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00003.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00004.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00005.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00006.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00007.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00008.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00009.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00010.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00011.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00012.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bmp00013.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bmusic0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bmusic1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bmusic2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bmusic3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewbld0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewbld1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewbld2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewbld3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewlnd0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bnewlnd1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bones.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bones2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bonus.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Book.bmp
# End Source File
# Begin Source File

SOURCE=.\res\book.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Book1.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Book2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Book2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\book_sta.bmp
# End Source File
# Begin Source File

SOURCE=.\res\book_tal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bookcase.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bookcase_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bookshelf.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BookStanding.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Boots.bmp
# End Source File
# Begin Source File

SOURCE=.\res\boots.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BootsChain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BootsCloth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BootsLeather.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BootsPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BootsSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\boptions.bmp
# End Source File
# Begin Source File

SOURCE=.\res\boptions1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\boptions2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\boptions3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bow_long.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bowfire.wav
# End Source File
# Begin Source File

SOURCE=.\res\Bpause0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bpause1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bpause3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bplayerd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bplayeru.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Brazier.bmp
# End Source File
# Begin Source File

SOURCE=.\res\brick.bmp
# End Source File
# Begin Source File

SOURCE=.\res\brick1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\brick_tile.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_ns_closed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_ns_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_ns_open.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_w.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_we_closed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_we_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_we_open.bmp
# End Source File
# Begin Source File

SOURCE=.\res\bridge_we_open_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Broom.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bsound0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bsound1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bsound2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bsound3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btalk.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btalk1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btalk2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btalk3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btrade1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btrade2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\btrade3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bucket.bmp
# End Source File
# Begin Source File

SOURCE=.\res\build_opd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\build_opu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\buildbut.bmp
# End Source File
# Begin Source File

SOURCE=.\res\but_equi.bmp
# End Source File
# Begin Source File

SOURCE=.\res\but_inv_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\but_skil.bmp
# End Source File
# Begin Source File

SOURCE=.\res\but_spel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\but_stat.bmp
# End Source File
# Begin Source File

SOURCE=.\res\button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\button2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BuyButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BuyButtonInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BuyButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\BuyScrollBar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bworldd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Bworldu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_lr_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_lr_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_lr_onl.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_lr_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mg_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mg_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mg_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mg_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mv_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mv_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mv_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_mv_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_sr_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_sr_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_sr_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_sr_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_use_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_use_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_use_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_use_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_wt_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_wt_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_wt_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\c_wt_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\callingdeepbass.stm
# End Source File
# Begin Source File

SOURCE=.\res\caltrop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\caltrop1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\caltrop_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\caltrops.bmp
# End Source File
# Begin Source File

SOURCE=.\res\campfire.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CampfireOn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cancel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cancel2.BMP
# End Source File
# Begin Source File

SOURCE=.\res\cancel2_org.BMP
# End Source File
# Begin Source File

SOURCE=.\res\cancel2d.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cancel2u.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CancelDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CancelMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CancelNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\candelabra.bmp
# End Source File
# Begin Source File

SOURCE=.\res\candelabra2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cape.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cast.cur
# End Source File
# Begin Source File

SOURCE=.\res\cast_attack.cur
# End Source File
# Begin Source File

SOURCE=.\res\cast_defend.cur
# End Source File
# Begin Source File

SOURCE=.\res\cast_off.cur
# End Source File
# Begin Source File

SOURCE=.\res\cast_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\Cast_Spells.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cast_Spells_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cast_SpellsOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cast_SpellsSel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\castd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\castu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cauldron.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cave.bmp
# End Source File
# Begin Source File

SOURCE=".\res\chain-leg001.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\chain-shoes001.bmp"
# End Source File
# Begin Source File

SOURCE=.\res\chain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CharacterNameActive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CharacterNameInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Charm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CharText.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chat.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chat_def.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chatbar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ChatDefault.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chatresp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chatwindow.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Checkers.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chest.bmp
# End Source File
# Begin Source File

SOURCE=.\res\chest_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\clear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ClearHoundD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ClearHoundU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\clock.bmp
# End Source File
# Begin Source File

SOURCE=.\res\clock1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\clock_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CoatOfArms2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CoatOfArmsLong.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CoatOfArmsLong2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cobble.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Cobblestone.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\SmallGrass\Cobblestone.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cobblestone2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\coffin.bmp
# End Source File
# Begin Source File

SOURCE=.\res\coffin_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\col2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ColdRay.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Column.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ColumnClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_b.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_d.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_l.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_m.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_mix.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_n.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_r.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combat_s.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatBerserk.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combatd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatDefensive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatF.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatLargest.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatMelee.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatMixed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatNormal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatRanged.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatSmallest.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatStay.bmp
# End Source File
# Begin Source File

SOURCE=.\res\combatu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CombatX.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Computer.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Confused.bmp
# End Source File
# Begin Source File

SOURCE=.\res\container.bmp
# End Source File
# Begin Source File

SOURCE=.\res\continen.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ContinueD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ContinueDis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ContinueU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\control_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Crate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\creakydoor.wav
# End Source File
# Begin Source File

SOURCE=.\res\Credits.bmp
# End Source File
# Begin Source File

SOURCE=.\res\credits2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\credits2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\credits_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CreditsMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CreditsNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\crop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cur00001.cur
# End Source File
# Begin Source File

SOURCE=.\res\cur00002.cur
# End Source File
# Begin Source File

SOURCE=.\res\cur1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cur8.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cur9.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurLROff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurLROn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurMvOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurMvOn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\curser.BMP
# End Source File
# Begin Source File

SOURCE=.\res\cursor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Cursor.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor1.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor2.cur
# End Source File
# Begin Source File

SOURCE=.\res\Cursor3.cur
# End Source File
# Begin Source File

SOURCE=.\res\CurSROff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurSROn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurWtOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\CurWtOn.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dagger.BMP
# End Source File
# Begin Source File

SOURCE=.\res\dagger.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger6.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger7.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dagger8.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Dancer.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DarienD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DarienEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DarienU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dead.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DemoContinent.bmp
# End Source File
# Begin Source File

SOURCE=.\res\detailsd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\detailsu.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Chat.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Chat.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Scroll_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Buy_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Buy_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Buy_Mouseover.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Buy_Mouseover.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Buy_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Buy_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Done_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Done_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Done_MouseOver.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Done_MouseOver.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Done_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Done_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Sell_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Sell_Button.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Sell_Mouseover.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Sell_Mouseover.BMP
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Dialog_Trade_Sell_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Dialog_Trade_Sell_Selected.BMP
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_Check.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_CheckDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_CheckUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_XMark.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_XMarkDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_XMarkUP.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DialogBox_Yes.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dirt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dirt1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dirt2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dirt3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dirt4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Discussion.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DiscussionScrollBar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DiscussionScrollBar2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DisplayCase.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DisplayCase2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dlore.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dlore2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dog.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dog_armo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dog_newl.bmp
# End Source File
# Begin Source File

SOURCE=.\res\dog_newr.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DogNameActive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DogNameInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DogNameTxt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DogNew1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DopStatue.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DragonIcon.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DragonScale.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DragonScaleInv.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DragonsEgg.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DragonStatue.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DrakeNest.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DrakeNestInv.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DrawbridgeNS.bmp
# End Source File
# Begin Source File

SOURCE=.\res\DrawbridgeWE.bmp
# End Source File
# Begin Source File

SOURCE=.\res\equip_di.bmp
# End Source File
# Begin Source File

SOURCE=.\res\equip_of.bmp
# End Source File
# Begin Source File

SOURCE=.\res\equip_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\equip_se.bmp
# End Source File
# Begin Source File

SOURCE=.\res\EquipBox.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Menu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Menu2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Equipment_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\EquipmentOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exit2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exit2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exit_dow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ExitD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ExitMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ExitNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ExitU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\explosio.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_dog.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_dog1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_hum.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_hum1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_kee.bmp
# End Source File
# Begin Source File

SOURCE=.\res\face_kor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceDogOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceHumanOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceHumanOn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceKeeganOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceKeeganOn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceSandraOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FaceSandraOn.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Familiar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\fbdoor1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\fbwall.bmp
# End Source File
# Begin Source File

SOURCE=.\res\fbwall1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGrey1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGrey2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGrey3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGreyClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGreyClear2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickGreyClear3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorBrickRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorCounter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorFence.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorStoneGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorStoneRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWood1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWood2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWood3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWoodClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWoodClear2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FDoorWoodClear3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FireBomb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FireBomb2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FirePillar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloatingEye.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloatingLight.bmp
# End Source File
# Begin Source File

SOURCE=.\res\floor_wa.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorBeachW.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorBlack.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorDirt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\floorpla.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorTileGrass.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorTileSand.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorTileStone.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FloorTileWood.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Flower.bmp
# End Source File
# Begin Source File

SOURCE=.\res\flower.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Flowerpatch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\flowers.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Forge.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Form.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Formation_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Formation_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Formation_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FormationButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FormationButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FormationMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FormationNorm.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Fountain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FountainOb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\free.stm
# End Source File
# Begin Source File

SOURCE=.\res\Freeze.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Freeze2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\front_do.bmp
# End Source File
# Begin Source File

SOURCE=.\res\front_wa.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontDoorWood1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontDoorWood2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontDoorWood3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontDoorWoodClear2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontDoorWoodClear3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FronteDoorWoodClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\frontsto.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FrontWallWoodClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallBrickGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallBrickGreyClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallBrickRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallCounter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallFence.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallStone1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallStoneGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallStoneRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallWood2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallWoodClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\FWallWoodClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GalleonEast.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GalleonNorth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GalleonSouth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GalleonWest.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game10Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game10Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game10Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game10Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game1Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game1Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game1Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game1Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game2Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game2Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game2Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game2Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game3Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game3Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game3Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game3Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game4Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game4Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game4Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game4Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game5Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game5Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game5Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game5Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game6Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game6Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game6Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game6Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game7Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game7Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game7Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game7Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game8Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game8Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game8Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game8Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game9Empty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game9Over.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game9Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Game9Used.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Gameover.wav
# End Source File
# Begin Source File

SOURCE=.\res\GameQuickEmpty.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GameQuickOver.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GameQuickSelected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GameQuickUsed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\gel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\gem.bmp
# End Source File
# Begin Source File

SOURCE=.\res\giant.bmp
# End Source File
# Begin Source File

SOURCE=.\res\giant_ch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Globe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\gloves.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GlovesChain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GlovesCloth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GlovesLeather.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GlovesPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GlovesSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Gob2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\gold.bmp
# End Source File
# Begin Source File

SOURCE=.\res\goldtrns.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Gong.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Grass.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\SmallGrass\Grass.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Grass.bmp
# End Source File
# Begin Source File

SOURCE=.\res\grass1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\grass2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\grass3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Grass_Darkpatch.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Grass_Darkpatch2.BMP
# End Source File
# Begin Source File

SOURCE=.\res\Grass_Darkpatch3.BMP
# End Source File
# Begin Source File

SOURCE=.\res\grass_ne.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Grass_Stone2.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Grass_Stones.bmp
# End Source File
# Begin Source File

SOURCE=.\res\grave2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone11.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone12.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone6.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GraveStone9.bmp
# End Source File
# Begin Source File

SOURCE=.\res\group.bmp
# End Source File
# Begin Source File

SOURCE=.\res\group.ico
# End Source File
# Begin Source File

SOURCE=.\res\GroupOrderDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\GroupOrderUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\hammer_f.bmp
# End Source File
# Begin Source File

SOURCE=.\res\hammer_w.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Harp.bmp
# End Source File
# Begin Source File

SOURCE=.\original\HAttack1.bmp
# End Source File
# Begin Source File

SOURCE=.\original\HAttack2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\hearth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\hearth1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\helm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HelmChain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HelmCloth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HelmLeather.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HelmPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HelmSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Hesitate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HighBoy.bmp
# End Source File
# Begin Source File

SOURCE=.\original\HMove1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Homeland.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Homeland.ico
# End Source File
# Begin Source File

SOURCE=.\res\Homeland.rc2
# End Source File
# Begin Source File

SOURCE=.\res\homeland.stm
# End Source File
# Begin Source File

SOURCE=.\res\Homeland2.ico
# End Source File
# Begin Source File

SOURCE=.\res\homeland_background.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Homeland_UI.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HomelandDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\HomelandOpen.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HomelandTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\homeui.bmp
# End Source File
# Begin Source File

SOURCE=.\res\homeui2.bmp
# End Source File
# Begin Source File

SOURCE=".\res\homeui[new].BMP"
# End Source File
# Begin Source File

SOURCE=.\res\Hourglass.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Hourglass2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HR.bmp
# End Source File
# Begin Source File

SOURCE=.\res\human.bmp
# End Source File
# Begin Source File

SOURCE=.\res\human.wav
# End Source File
# Begin Source File

SOURCE=.\res\human1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\human2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\human_fe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HumanDL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HumanDR.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HumanUL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\HumanUR.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Hunting_Dagger.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Hunting_Dagger.bmp
# End Source File
# Begin Source File

SOURCE=.\original\HWounded1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Ice.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ico00001.ico
# End Source File
# Begin Source File

SOURCE=.\Pendragon\icon.bmp
# End Source File
# Begin Source File

SOURCE=.\res\icon_fir.bmp
# End Source File
# Begin Source File

SOURCE=.\res\idms_ste.bin
# End Source File
# Begin Source File

SOURCE=.\res\idms_tem.bin
# End Source File
# Begin Source File

SOURCE=.\res\idms_tow.bin
# End Source File
# Begin Source File

SOURCE=.\res\idms_wol.bin
# End Source File
# Begin Source File

SOURCE=.\res\idr_main.ico
# End Source File
# Begin Source File

SOURCE=.\res\inv_back.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_boot.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_bow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_bow_long.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_butt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_chai.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_ches.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_coff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_dead.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_dogp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_fire.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_mage.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_sack.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_spel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_swor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inv_sword_long.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvBarrel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvButton1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvDagger.bmp
# End Source File
# Begin Source File

SOURCE=.\res\inventor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Inventory_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Inventory_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Inventory_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvForge.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvNet.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvRope.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvTorch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvTorch_Lit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Invulnerable.bmp
# End Source File
# Begin Source File

SOURCE=.\res\InvWhistle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ItemProperties.bmp
# End Source File
# Begin Source File

SOURCE=.\res\items_di.bmp
# End Source File
# Begin Source File

SOURCE=.\res\items_of.bmp
# End Source File
# Begin Source File

SOURCE=.\res\items_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\items_se.bmp
# End Source File
# Begin Source File

SOURCE=.\res\itemsd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\itemsu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KalebD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KalebEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KalebL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\keegan.BMP
# End Source File
# Begin Source File

SOURCE=.\res\KeeganD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KeeganEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KeeganL.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Key.bmp
# End Source File
# Begin Source File

SOURCE=.\res\key.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Key2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\korr.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Korr_Port.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Korr_Port_Full.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Korr_Port_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\korr_stand.BMP
# End Source File
# Begin Source File

SOURCE=.\res\KorrD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KorrEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\KorrL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Krystalls.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Lava.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LavaHard.bmp
# End Source File
# Begin Source File

SOURCE=.\res\leggings.bmp
# End Source File
# Begin Source File

SOURCE=.\res\lever.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Lightning.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LightningSheet.bmp
# End Source File
# Begin Source File

SOURCE=.\res\list_dd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\list_du.bmp
# End Source File
# Begin Source File

SOURCE=.\res\list_ud.bmp
# End Source File
# Begin Source File

SOURCE=.\res\list_uu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\listback.bmp
# End Source File
# Begin Source File

SOURCE=.\res\livepine.bmp
# End Source File
# Begin Source File

SOURCE=.\res\load_gam.bmp
# End Source File
# Begin Source File

SOURCE=.\res\loadgame2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\loadgame2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameDesc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameSelectBox.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadGameU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\LoadTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Lock2.wav
# End Source File
# Begin Source File

SOURCE=.\res\Log_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Log_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Log_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo_and.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo_dlo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo_hom.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo_pre.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo_rd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logosmall.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Logs.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Logs2.bmp
# End Source File
# Begin Source File

SOURCE=.\LOL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\long_ran.cur
# End Source File
# Begin Source File

SOURCE=".\res\lowercase(9).BMP"
# End Source File
# Begin Source File

SOURCE=.\res\lr_off.cur
# End Source File
# Begin Source File

SOURCE=.\res\lr_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\mace.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MagicDevice.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MagicSkills.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MagicThingy.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MagicThingyOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mainfram.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mainfram.ico
# End Source File
# Begin Source File

SOURCE=.\res\MainMenu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MainOptionsDisabled.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MainOptionsDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MainOptionsUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MainSkills.bmp
# End Source File
# Begin Source File

SOURCE=.\res\majhills.stm
# End Source File
# Begin Source File

SOURCE=.\res\MarkerStone.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mast.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Melcor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\menu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu01.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu02.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu03.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu04.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu05.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu06.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu07.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu08.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu09.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu10.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu21.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu22.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu23.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu24.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu25.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu26.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu31.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu32.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu33.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu34.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu35.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu36.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu37.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu38.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu39.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Menu40.bmp
# End Source File
# Begin Source File

SOURCE=.\res\menu_act.bmp
# End Source File
# Begin Source File

SOURCE=.\res\menu_str.bmp
# End Source File
# Begin Source File

SOURCE=.\res\messageb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\minus_do.bmp
# End Source File
# Begin Source File

SOURCE=.\res\minus_of.bmp
# End Source File
# Begin Source File

SOURCE=.\res\minus_up.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MissileShooter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_credits.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_credits_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_exit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_exit_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_intro.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_intro_grey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_intro_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_loadgame.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_loadgame_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_newgame.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mm_newgame_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mountain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainCaveOb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainFire.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainHL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainIce.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainIceCave2Clear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainIceCaveOb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainIceWDOOR.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainIceWDOOR2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MountainSand.bmp
# End Source File
# Begin Source File

SOURCE=.\res\move.cur
# End Source File
# Begin Source File

SOURCE=.\res\move_off.cur
# End Source File
# Begin Source File

SOURCE=.\res\move_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\mroomg.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mroomr.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mroomw.bmp
# End Source File
# Begin Source File

SOURCE=.\res\mshooter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Music.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicBar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicOffMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicOffNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicOnMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicOnNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MusicTab.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Mwd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\MWEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Mwl.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Necklace1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Necklace2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Necklace3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Necklace4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Net.bmp
# End Source File
# Begin Source File

SOURCE=.\res\new_land.bmp
# End Source File
# Begin Source File

SOURCE=.\res\newgame2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\newgame2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewGameD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewGameMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewGameNormal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewGameU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\newhuman.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewHuman1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\newhumanRight.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewLandD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewLandF.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewLandU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NewLandX.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Next.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NextDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\nightrun.bmp
# End Source File
# Begin Source File

SOURCE=.\res\NPC1.bmp
# End Source File
# Begin Source File

SOURCE=".\res\numbers(7).BMP"
# End Source File
# Begin Source File

SOURCE=.\res\object.bmp
# End Source File
# Begin Source File

SOURCE=.\res\OK.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ok2.BMP
# End Source File
# Begin Source File

SOURCE=.\res\ok2_org.BMP
# End Source File
# Begin Source File

SOURCE=.\res\ok2d.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ok2u.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ok_mouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ok_norm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ok_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\OKDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\OKInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Options_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Options_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Options_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\OptionsTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Palette.bmp
# End Source File
# Begin Source File

SOURCE=.\res\palette_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\palette_exclusive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PaletteExcl.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\pallet.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Pallet.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Palletw.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Pants.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Pants.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PantsChain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PantsCloth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PantsLeather.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PantsPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PantsSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\partyorder.BMP
# End Source File
# Begin Source File

SOURCE=.\res\pause_fi.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pause_im.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pause_im1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pause_im2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pause_ou.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pausebut.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pb1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_bar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_bar_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_bric.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_coun.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_fenc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_ice_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_ston.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_whit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\peg_wood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegBrickGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegBrickGreyClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegBrickGreyTop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegBrickGreyTopClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegBrickRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegCounter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegFence.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegIce.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegIceClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegIceTop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStone.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneFWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneSWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneTop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneTopClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneTopFWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegStoneTopSWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWhite.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWhiteClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWhiteTop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodFWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodSWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodTop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodTopClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodTopFWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PegWoodTopSWClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic1b.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic2b.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pic4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PicDragon.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PictureShield.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pine.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pine_cle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pine_dea.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pine_liv.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pine_sma.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pinedc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PineLiveSmall.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pinelsc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PineTree.bmp
# End Source File
# Begin Source File

SOURCE=.\res\pitchfor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Pitchfork.bmp
# End Source File
# Begin Source File

SOURCE=.\res\player.ico
# End Source File
# Begin Source File

SOURCE=.\res\player1u.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PlayerButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PlayerButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Playerd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\playerd1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\playerf.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Playeru.bmp
# End Source File
# Begin Source File

SOURCE=.\res\playeru1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\playerx.bmp
# End Source File
# Begin Source File

SOURCE=.\res\plus_dow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\plus_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\plus_up.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Pointer_Normal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Pointer_Normal.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Pointer_RightClick.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Pointer_RightClick.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PortraitBorder.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Blank.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Blank.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Garry.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Garry.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Keegan.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Keegan.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Keegan_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Korr.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Korr.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Korr_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrate_Tavish.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Tavish.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrate_Tobe.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrates_Dog.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Portrates_Dog.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Portrates_Dog_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\potion.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Potions.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Potions2.bmp
# End Source File
# Begin Source File

SOURCE=".\res\pouch(big).BMP"
# End Source File
# Begin Source File

SOURCE=.\res\pouch.BMP
# End Source File
# Begin Source File

SOURCE=.\res\PowerCube.bmp
# End Source File
# Begin Source File

SOURCE=.\res\PowerCubStand.bmp
# End Source File
# Begin Source File

SOURCE=".\res\punctuation(11).BMP"
# End Source File
# Begin Source File

SOURCE=.\res\QuickLoadD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\QuickLoadU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rat.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rat1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ReapD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ReapEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ReapStatue.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ReapU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\recycle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\reorder.BMP
# End Source File
# Begin Source File

SOURCE=.\res\reorder_org.BMP
# End Source File
# Begin Source File

SOURCE=.\res\ReorderMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ReorderNorm.BMP
# End Source File
# Begin Source File

SOURCE=.\res\rgrp_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rgrp_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rgrp_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rgrp_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Ring.bmp
# End Source File
# Begin Source File

SOURCE=.\res\RingOfProt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Rings.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_e.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_n.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_ne.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_ns.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_nse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_nsw.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_nswe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_nw.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_nwe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_s.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_se.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_se1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_sw.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_swe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_w.bmp
# End Source File
# Begin Source File

SOURCE=.\res\road_we.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Rock.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Rock2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\RockFormation.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rocky.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rocky1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Rope.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rug.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rug2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rug3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rug4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rug_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ruins.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sack_Big.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sack_Small.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sacrifice.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SandStoneMenu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\save_gam.bmp
# End Source File
# Begin Source File

SOURCE=.\res\savegame2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\savegame2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameDescActive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameDescInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameDis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameSelectBox.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveGameU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SaveTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sbdoor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sbdoor1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sbooku.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sbwall.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sbwall1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Scales.bmp
# End Source File
# Begin Source File

SOURCE=.\res\scorpion.bmp
# End Source File
# Begin Source File

SOURCE=.\res\scroll.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ScrollSlider.bmp
# End Source File
# Begin Source File

SOURCE=.\res\scythe.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGrey1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGrey2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGrey3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGreyClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGreyClear2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickGreyClear3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorBrickRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorCounter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorFence.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorStoneGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorStoneRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SDoorWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SellButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SellButtonInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SellButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SellScrollBar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sextant.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shambles.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShantraD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShantraEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShantraU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Shard.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shield.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShieldLargeMetal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShieldLargeWooden.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShieldSmallMetal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShieldSmallWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShieldSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ship_we_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipE.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shipe_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipL.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipN.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shipn_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipR.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipS.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ships_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipW.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shipw_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipWEOb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShipWEOpen.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shirt.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShirtChain.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShirtCloth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShirtLeather.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShirtPlate.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ShirtSnake.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Shoes.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Shoes.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\shrub1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub1_c.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\shrub2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub2_c.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\shrub3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub3_c.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\shrub4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub4_c.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\shrub5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\shrub5_c.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_doo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_wal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoor.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWood1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWood2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWood3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWoodClear1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWoodClear2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideDoorWoodClear3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SideWallWoodClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sign.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Skills.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Skills_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Skills_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Skills_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Skills_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SkillsOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLCancelButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLCancelButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SleepScreen.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLGameDescTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\slider.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLLoadButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLLoadButtonInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLLoadButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLSaveButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLSaveButtonInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SLSaveButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Small_Pouch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Small_Pouch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\smBasic.bmp
# End Source File
# Begin Source File

SOURCE=.\res\smCancel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\smCancelDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\smOK.bmp
# End Source File
# Begin Source File

SOURCE=.\res\smOKDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake5.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake6.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake7.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake8.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snake_hu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\snakeski.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SnowCatD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SnowCatEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SnowCatU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sofa.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sound.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundBar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundOffMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundOffNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundOnMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundOnNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SoundTab.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Spelfail.wav
# End Source File
# Begin Source File

SOURCE=.\res\spell12.wav
# End Source File
# Begin Source File

SOURCE=.\res\spell_cu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_fi.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_fl.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_gr.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_ha.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_he.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_le.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_li.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_sh.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_st.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_to.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spell_we.bmp
# End Source File
# Begin Source File

SOURCE=.\res\spellboo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellGroupHeal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellMajorHeal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Spells_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Spells_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Spells_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellsAir.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellsEarth.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellsFire.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SpellsWater.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Spiral.bmp
# End Source File
# Begin Source File

SOURCE=".\res\splash credits down.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash credits mouseover.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash credits up.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash exit down.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash exit mouseover.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash exit up.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash intro down.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash intro mouseover.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash intro up.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash loadgame down.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash loadgame mouseover.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash loadgame up.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash newgame down.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash newgame mouseover.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\splash newgame up.bmp"
# End Source File
# Begin Source File

SOURCE=.\Splash256.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sr_off.cur
# End Source File
# Begin Source File

SOURCE=.\res\sr_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\sroom.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sroom1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stairs.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Stairs2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stairs_o.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StairsObUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Star.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stat_dis.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stat_off.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stat_on.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stat_sel.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatueIceBrother.bmp
# End Source File
# Begin Source File

SOURCE=.\res\statues_.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatuesBow.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatueSnowCat.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status_Button.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status_Button_Mouseover.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status_Button_Selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status_Menu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Status_selected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusBackground.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusBlah.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusNameBox.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusOff.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusPortaitFrame.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusResistance.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusSelected.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StatusTitle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\stay_off.cur
# End Source File
# Begin Source File

SOURCE=.\res\stay_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\StoneOfNight.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StoneOfNight2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\StoneOfNight3.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Stones.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Stones.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Stones2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Stones2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Stoneskin.BMP
# End Source File
# Begin Source File

SOURCE=.\res\SubDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SubInactive.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SubUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sulpher.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SulpherChunk.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Sunlight.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallBrickGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallBrickGreyClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallBrickRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallCounter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallFence.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallObstacle.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallStoneGrey.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallStoneRed.bmp
# End Source File
# Begin Source File

SOURCE=.\res\SWallWood.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sword.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sword.wav
# End Source File
# Begin Source File

SOURCE=.\res\sword_lo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\table.bmp
# End Source File
# Begin Source File

SOURCE=.\res\table1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Table_H.BMP
# End Source File
# Begin Source File

SOURCE=.\res\table_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TableDesk.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TableDinner.bmp
# End Source File
# Begin Source File

SOURCE=.\res\talk_on.cur
# End Source File
# Begin Source File

SOURCE=.\res\Tanner.bmp
# End Source File
# Begin Source File

SOURCE=.\res\target.bmp
# End Source File
# Begin Source File

SOURCE=.\res\target.cur
# End Source File
# Begin Source File

SOURCE=.\res\target1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\target1.cur
# End Source File
# Begin Source File

SOURCE=.\res\target_o.cur
# End Source File
# Begin Source File

SOURCE=.\res\TargetButton0.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TargetButton1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TargetButton2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TargetButton3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Teleporter.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TheRack.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Throne.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Thumbnail.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Token.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TokenInv.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TokenTaker.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tor.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Torch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\torch.bmp
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Torch_Lit.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Toughskin.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TowerPicSmall.bmp
# End Source File
# Begin Source File

SOURCE=.\res\trade.bmp
# End Source File
# Begin Source File

SOURCE=.\res\trade_bu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tradebut.bmp
# End Source File
# Begin Source File

SOURCE=.\res\traded.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TradeDoneButtonDown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TradeDoneButtonUp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TradeFrame.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TradePortraitBorder.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tradeu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TrainingDummy.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TransferScreen.bmp
# End Source File
# Begin Source File

SOURCE=.\res\trash.bmp
# End Source File
# Begin Source File

SOURCE=.\res\trash_ob.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Traveller.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Tree2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TreeOak.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TreeSwoop.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TreeWithWeb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\TreeWithWebClear.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tv.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ugstatue.bmp
# End Source File
# Begin Source File

SOURCE=.\res\unlink.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Unlock.wav
# End Source File
# Begin Source File

SOURCE=".\res\upppercase(13).BMP"
# End Source File
# Begin Source File

SOURCE=.\res\usingu1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\VendelD.bmp
# End Source File
# Begin Source File

SOURCE=.\res\VendelEquip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\VendelU.bmp
# End Source File
# Begin Source File

SOURCE=.\res\view_int.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ViewIntroMouse.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ViewIntroNorm.bmp
# End Source File
# Begin Source File

SOURCE=.\res\vintro2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\vintro2_org.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Void.bmp
# End Source File
# Begin Source File

SOURCE=.\res\wait.cur
# End Source File
# Begin Source File

SOURCE=.\res\wait_cur.cur
# End Source File
# Begin Source File

SOURCE=.\Pendragon\Wall_Torch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Wall_Torch.bmp
# End Source File
# Begin Source File

SOURCE=.\res\walltorc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\water.bmp
# End Source File
# Begin Source File

SOURCE=.\res\water1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\water2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WaterTower.bmp
# End Source File
# Begin Source File

SOURCE=.\res\wave1.bin
# End Source File
# Begin Source File

SOURCE=.\res\wave2.bin
# End Source File
# Begin Source File

SOURCE=.\res\Weakness.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WeaponRackLong.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WeaponRackWide.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Well.bmp
# End Source File
# Begin Source File

SOURCE=.\res\whip.bmp
# End Source File
# Begin Source File

SOURCE=.\res\whip_bar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Whistle.bmp
# End Source File
# Begin Source File

SOURCE=.\WhiteWaterTown.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WineCask.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WizardStatue.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Worldd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\worldf.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Worldu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\worldx.bmp
# End Source File
# Begin Source File

SOURCE=.\res\xfer1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\xfermd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\xfermu.bmp
# End Source File
# Begin Source File

SOURCE=.\res\xferud.bmp
# End Source File
# Begin Source File

SOURCE=.\res\xferuu.bmp
# End Source File
# End Group
# Begin Group "MainFrm Files"

# PROP Default_Filter "*.cpp; *.h"
# Begin Source File

SOURCE=.\MainFrm.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\MainFrmBuild.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmControls.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmDialog.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmFileIO.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmLand.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmMessage.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\MainFrmUpdate.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# End Group
# Begin Group "Dungeon Creation"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\angband.h
# End Source File
# Begin Source File

SOURCE=.\Cave.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Cave.h
# End Source File
# Begin Source File

SOURCE=.\CreateDungeon.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dungeon.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dungeon.h
# End Source File
# Begin Source File

SOURCE=.\DungeonCreate.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DungeonMap.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DungeonMap.h
# End Source File
# Begin Source File

SOURCE=.\DungeonRoom1.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DungeonRoom2.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\DungeonTunnel.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\rand.h
# End Source File
# End Group
# Begin Group "Player Files"

# PROP Default_Filter "*.h; *.cpp"
# Begin Source File

SOURCE=.\Changeling.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Changeling.h
# End Source File
# Begin Source File

SOURCE=.\Demons.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Demons.h
# End Source File
# Begin Source File

SOURCE=.\Dragon.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dragon.h
# End Source File
# Begin Source File

SOURCE=.\Player.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Player.h
# End Source File
# Begin Source File

SOURCE=.\Player2.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Player3.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerEvent.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerEvents.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerImages.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerImages.h
# End Source File
# Begin Source File

SOURCE=.\PlayerInfo3.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerMove.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerMove.h
# End Source File
# Begin Source File

SOURCE=.\PlayerMoves.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerMoves.h
# End Source File
# Begin Source File

SOURCE=.\PlayerPropertyPage.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerPropertyPage.h
# End Source File
# Begin Source File

SOURCE=.\PlayerPropertyPageBuild2.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerPropertyPageBuild2.h
# End Source File
# Begin Source File

SOURCE=.\PlayerPropertySheet.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\PlayerPropertySheet.h
# End Source File
# Begin Source File

SOURCE=.\Players.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Players.h
# End Source File
# Begin Source File

SOURCE=.\Undead.cpp

!IF  "$(CFG)" == "Homeland - Win32 Release"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 ReleaseDebug"

!ELSEIF  "$(CFG)" == "Homeland - Win32 Debug_MemCheck"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Undead.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\AngbandSaveInfo.txt
# End Source File
# Begin Source File

SOURCE=.\autorun.inf
# End Source File
# Begin Source File

SOURCE=.\res\bark_att.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Birdcall.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Cardinal.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Chadie.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\ChomperDie.wav
# End Source File
# Begin Source File

SOURCE=.\res\Cube.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\DogDie.WAV
# End Source File
# Begin Source File

SOURCE=.\Sounds\DogWhimper.WAV
# End Source File
# Begin Source File

SOURCE=.\res\GiantAtt.wav
# End Source File
# Begin Source File

SOURCE=.\res\hoversel.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\laugh.wav
# End Source File
# Begin Source File

SOURCE=.\res\lboom.wav
# End Source File
# Begin Source File

SOURCE=".\res\lm-deadseige.mid"
# End Source File
# Begin Source File

SOURCE=".\res\lm-deadseige.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-des.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-dragons.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-ending.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-lausb.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-library.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-sewer.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-town.mid"
# End Source File
# Begin Source File

SOURCE=".\res\lm-town.stm"
# End Source File
# Begin Source File

SOURCE=".\res\lm-volcano.stm"
# End Source File
# Begin Source File

SOURCE=.\res\lmcastsb.stm
# End Source File
# Begin Source File

SOURCE=.\res\lmsnowsb.stm
# End Source File
# Begin Source File

SOURCE=.\res\lmtowasb.stm
# End Source File
# Begin Source File

SOURCE=.\res\lmwater5.stm
# End Source File
# Begin Source File

SOURCE=.\res\Lost.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\MGen1.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\MGen2.wav
# End Source File
# Begin Source File

SOURCE=.\res\NoRoom.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Owl.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Rattler.wav
# End Source File
# Begin Source File

SOURCE=".\res\Robotz Maximize.wav"
# End Source File
# Begin Source File

SOURCE=.\Sounds\SnowCat.wav
# End Source File
# Begin Source File

SOURCE=.\res\SpellOK.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Swamp.wav
# End Source File
# Begin Source File

SOURCE=.\Timing1.txt
# End Source File
# Begin Source File

SOURCE=.\Sounds\Toad.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\Ug2.wav
# End Source File
# Begin Source File

SOURCE=.\Sounds\UgHit.WAV
# End Source File
# Begin Source File

SOURCE=".\res\Utopia Maximize.wav"
# End Source File
# Begin Source File

SOURCE=.\Sounds\Xform.wav
# End Source File
# End Target
# End Project
# Section Homeland : {B3900E14-4A3C-11D0-85FB-444553540000}
# 	2:11:CPlayerInfo:1
# End Section
# Section Homeland : {0AAFA3F6-A81B-11CF-82A5-444553540000}
# 	0:8:Splash.h:C:\Msdev\Projects\Homeland\Splash.h
# 	0:10:Splash.cpp:C:\Msdev\Projects\Homeland\Splash.cpp
# 	1:10:IDB_SPLASH:102
# 	2:10:ResHdrName:resource.h
# 	2:11:ProjHdrName:stdafx.h
# 	2:10:WrapperDef:_SPLASH_SCRN_
# 	2:12:SplClassName:CSplashWnd
# 	2:21:SplashScreenInsertKey:4.0
# 	2:10:HeaderName:Splash.h
# 	2:10:ImplemName:Splash.cpp
# 	2:7:BmpID16:IDB_SPLASH
# End Section
# Section Homeland : {00000006-0007-0000-1002-000007000000}
# 	1:17:CG_IDS_DISK_SPACE:149
# 	1:19:CG_IDS_PHYSICAL_MEM:148
# 	1:25:CG_IDS_DISK_SPACE_UNAVAIL:150
# 	2:14:PhysicalMemory:CG_IDS_PHYSICAL_MEM
# 	2:9:DiskSpace:CG_IDS_DISK_SPACE
# 	2:16:SpaceUnavailable:CG_IDS_DISK_SPACE_UNAVAIL
# 	2:7:NewFunc:1
# 	2:10:SysInfoKey:1234
# End Section
