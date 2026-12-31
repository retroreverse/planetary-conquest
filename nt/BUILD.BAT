@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for W&WPC.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
if not exist obj\CRCTABLE.H python -c "rows=[]; [rows.append('     %dUL,' % (lambda v: [v:=((v>>1)^(0xedb88320 if v&1 else 0)) for _ in range(8)][-1])(i)) for i in range(256)]; open('obj/CRCTABLE.H','w').write('\n'.join(rows)+'\n')"
set CFLAGS=-c -3 -Od -k- -a4 -WM -D_RTLDLL -K -w- -DGCWINNT -DBTVFILE=DFAFILE -DMSGFILE=HMCVFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
set INCS=-Iobj -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE
for %%F in (LOGON START PLAY DELACCT INIT INJECT SHUTDOWN MIDNIGHT HANGUP GLOBAL SCREENS PLANETS FILES RACES TIMERS ODAC SHIPS TRANSFER ENTER SCORES NAMES INVADE STORE BATTLE SYSOP BAR PORT SLOTS LICENSE COMMAS CRCTABLE LICSHOW CLEARSCR PAUSESCR LONGSTR CMDLINE DEBUG) do (
    %BC5%\BIN\BCC32 %CFLAGS% %INCS% -oobj\%%F.obj ..\SRC\%%F.C
    if errorlevel 1 exit /b 1
)
%BC5%\BIN\BCC32 %CFLAGS% %INCS% -oobj\wg3_compat.obj wg3_compat.c
if errorlevel 1 exit /b 1
echo -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ+ > obj\link.rsp
for %%F in (LOGON START PLAY DELACCT INIT INJECT SHUTDOWN MIDNIGHT HANGUP GLOBAL SCREENS PLANETS FILES RACES TIMERS ODAC SHIPS TRANSFER ENTER SCORES NAMES INVADE STORE BATTLE SYSOP BAR PORT SLOTS LICENSE COMMAS CRCTABLE LICSHOW CLEARSCR PAUSESCR LONGSTR CMDLINE DEBUG) do echo obj\%%F.obj+ >> obj\link.rsp
echo obj\wg3_compat.obj,out\W^&WPC.DLL,out\W^&WPC.MAP,%BC5%\LIB\CW32MTI.LIB+%BC5%\LIB\IMPORT32.LIB+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,W^&WPC.DEF >> obj\link.rsp
%BC5%\BIN\TLINK32 @obj\link.rsp
if errorlevel 1 exit /b 1
if exist W^&WPC.MSG %WGDEV%\BIN\WGSMSX.EXE W^&WPC.MSG
echo Built out\W^&WPC.DLL
