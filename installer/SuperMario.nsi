;=========================================
; Super Mario Installer v0.3
; Tr Studio
;=========================================

!include "MUI2.nsh"
!include "FileFunc.nsh"
!include "LogicLib.nsh"

Name "Super Mario v0.3"
OutFile "SuperMario_v0.3_Setup.exe"
InstallDir "$PROGRAMFILES\TrStudio\SuperMario"
InstallDirRegKey HKLM "Software\TrStudio\SuperMario" "InstallDir"
RequestExecutionLevel admin
SetCompressor /SOLID zlib

VIProductVersion "0.3.0.0"
VIAddVersionKey "ProductName" "Super Mario"
VIAddVersionKey "CompanyName" "Tr Studio"
VIAddVersionKey "FileVersion" "0.3.0"
VIAddVersionKey "ProductVersion" "0.3.0"

!define MUI_ABORTWARNING
!define MUI_ICON "icons\install.ico"
!define MUI_UNICON "icons\uninstall.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP "bmp\welcome.bmp"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "bmp\header.bmp"
!define MUI_HEADERIMAGE_RIGHT

!define MUI_WELCOMEPAGE_TITLE "Welcome to Super Mario!"
!define MUI_WELCOMEPAGE_TEXT "Ready to start your adventure?$\r$\n$\r$\nVersion: v0.3$\r$\nAuthor: Tr Studio$\r$\n$\r$\nClick [Next] to continue..."

!define MUI_FINISHPAGE_TITLE "Installation Complete!"
!define MUI_FINISHPAGE_TEXT "Super Mario v0.3 has been installed!$\r$\n$\r$\nClick [Finish] to start the game."
!define MUI_FINISHPAGE_RUN "$INSTDIR\SuperMario.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Start Super Mario"

!define MUI_UNCONFIRMPAGE_TITLE "Uninstall"
!define MUI_UNCONFIRMPAGE_TEXT_TOP "Are you sure you want to uninstall Super Mario?"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE.txt"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "SimpChinese"

Section "VC++ Runtime Check" SecVCRedist
    DetailPrint "Checking VC++ runtime..."
    SetRegView 64
    ReadRegDWORD $0 HKLM "SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64" "Installed"
    SetRegView 32
    ${If} $0 != 1
        MessageBox MB_YESNO|MB_ICONQUESTION "VC++ Runtime not found. Download and install?" IDYES downloadVC IDNO skipVC
        downloadVC:
            NSISdl::download "https://aka.ms/vs/17/release/vc_redist.x64.exe" "$TEMP\vc_redist.x64.exe"
            Pop $0
            ${If} $0 == "success"
                ExecWait "$TEMP\vc_redist.x64.exe /install /quiet /norestart"
                MessageBox MB_OK|MB_ICONINFORMATION "VC++ Runtime installed!"
            ${Else}
                MessageBox MB_OK|MB_ICONEXCLAMATION "Download failed. Please install manually."
            ${EndIf}
            Goto doneVC
        skipVC:
        doneVC:
    ${Else}
        DetailPrint "VC++ Runtime found"
    ${EndIf}
SectionEnd

Section "Super Mario" SecMain
    SectionIn RO
    SetOutPath "$INSTDIR"
    File "package\SuperMario.exe"
    File "package\Qt5Core.dll"
    File "package\Qt5Gui.dll"
    File "package\Qt5Svg.dll"
    File "package\Qt5Widgets.dll"
    File "package\libgcc_s_dw2-1.dll"
    File "package\libstdc++-6.dll"
    File "package\libwinpthread-1.dll"
    SetOutPath "$INSTDIR\platforms"
    File "package\platforms\qwindows.dll"
    SetOutPath "$INSTDIR\imageformats"
    File /nonfatal "package\imageformats\*.dll"
    SetOutPath "$INSTDIR\styles"
    File /nonfatal "package\styles\*.dll"
    SetOutPath "$INSTDIR\iconengines"
    File /nonfatal "package\iconengines\*.dll"
    SetOutPath "$INSTDIR"
    WriteRegStr HKLM "Software\TrStudio\SuperMario" "InstallDir" "$INSTDIR"
    WriteUninstaller "$INSTDIR\Uninstall.exe"
    CreateDirectory "$SMPROGRAMS\TrStudio"
    CreateShortCut "$SMPROGRAMS\TrStudio\Super Mario.lnk" "$INSTDIR\SuperMario.exe"
    CreateShortCut "$DESKTOP\Super Mario.lnk" "$INSTDIR\SuperMario.exe"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SuperMario" "DisplayName" "Super Mario v0.3"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SuperMario" "UninstallString" "$INSTDIR\Uninstall.exe"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SuperMario" "Publisher" "Tr Studio"
    WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SuperMario" "NoModify" 1
SectionEnd

Section "Uninstall"
    Delete "$INSTDIR\SuperMario.exe"
    Delete "$INSTDIR\Qt5Core.dll"
    Delete "$INSTDIR\Qt5Gui.dll"
    Delete "$INSTDIR\Qt5Svg.dll"
    Delete "$INSTDIR\Qt5Widgets.dll"
    Delete "$INSTDIR\libgcc_s_dw2-1.dll"
    Delete "$INSTDIR\libstdc++-6.dll"
    Delete "$INSTDIR\libwinpthread-1.dll"
    Delete "$INSTDIR\platforms\*.dll"
    Delete "$INSTDIR\imageformats\*.dll"
    Delete "$INSTDIR\styles\*.dll"
    Delete "$INSTDIR\iconengines\*.dll"
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR\platforms"
    RMDir "$INSTDIR\imageformats"
    RMDir "$INSTDIR\styles"
    RMDir "$INSTDIR\iconengines"
    RMDir "$INSTDIR"
    Delete "$SMPROGRAMS\TrStudio\Super Mario.lnk"
    RMDir "$SMPROGRAMS\TrStudio"
    Delete "$DESKTOP\Super Mario.lnk"
    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\SuperMario"
    DeleteRegKey HKLM "Software\TrStudio\SuperMario"
    MessageBox MB_OK|MB_ICONINFORMATION "Thanks for playing! See you next time!"
SectionEnd

Function .onInit
    ReadRegStr $0 HKLM "Software\TrStudio\SuperMario" "InstallDir"
    ${If} $0 != ""
        MessageBox MB_YESNO|MB_ICONQUESTION "Already installed. Reinstall?" IDYES skipUninstall
        ExecWait "$0\Uninstall.exe /S"
        skipUninstall:
    ${EndIf}
FunctionEnd