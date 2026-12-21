@echo off
rem build_sfxtest.bat - DOOM CD32X's sound test core (fpga\doomsfx\test): mega-pro.rbf for SFXTEST.32x
rem
rem Double-click it. It copies the test mapper into krikzz's FPGA tree, builds it with Quartus (5-10 minutes) and
rem leaves mega-pro.rbf beside this .bat. Copy mega-pro.rbf and SFXTEST.32x into one folder of the SD card (no .cue).
set QUARTUS=S:\KoboPort\sega-toolchain-12.1\sega\altera_lite\quartus\bin64\quartus_sh.exe
set FPGA=S:\KoboPort\sega-toolchain-12.1\sega\fpga_work\mega-ed-pub\fpga

set SRC=%~dp0..
if not exist "%QUARTUS%" ( echo *** Quartus not found: %QUARTUS% & pause & exit /b 1 )
if not exist "%FPGA%\fpga_pro\map_ssf\mega-pro.qsf" ( echo *** krikzz's FPGA tree not found: %FPGA% & pause & exit /b 1 )

if not exist "%FPGA%\mapper\map_sfxtest" mkdir "%FPGA%\mapper\map_sfxtest"
if not exist "%FPGA%\fpga_pro\map_sfxtest" mkdir "%FPGA%\fpga_pro\map_sfxtest"
copy /y "%SRC%\mapper\hub.sv"          "%FPGA%\mapper\map_sfxtest\" >nul
copy /y "%SRC%\mapper\map_sfxtest.sv"  "%FPGA%\mapper\map_sfxtest\" >nul
rem krikzz's SSF mapper, unchanged
copy /y "%FPGA%\mapper\map_ssf\map_ssf.sv" "%FPGA%\mapper\map_sfxtest\" >nul
copy /y "%SRC%\quartus\mega-pro.qpf" "%FPGA%\fpga_pro\map_sfxtest\" >nul
copy /y "%SRC%\quartus\mega-pro.qsf" "%FPGA%\fpga_pro\map_sfxtest\" >nul
copy /y "%SRC%\quartus\topcfg.sv"    "%FPGA%\fpga_pro\map_sfxtest\" >nul

echo Building map_sfxtest with Quartus (5-10 minutes)...
pushd "%FPGA%\fpga_pro"
"%QUARTUS%" --flow compile map_sfxtest/mega-pro > map_sfxtest\build.log 2>&1
set RC=%ERRORLEVEL%
popd
echo.
type "%FPGA%\fpga_pro\map_sfxtest\output_files\mega-pro.fit.summary" 2>nul
type "%FPGA%\fpga_pro\map_sfxtest\output_files\mega-pro.sta.summary" 2>nul | findstr /i "Slack Clock"
if not "%RC%"=="0" ( echo *** Quartus stopped: see %FPGA%\fpga_pro\map_sfxtest\build.log & pause & exit /b 1 )
copy /y "%FPGA%\fpga_pro\map_sfxtest\output_files\mega-pro.rbf" "%~dp0mega-pro.rbf" >nul
certutil -hashfile "%~dp0mega-pro.rbf" MD5
echo.
echo Done: mega-pro.rbf beside this .bat. Check the slack lines above: none may be negative.
pause
