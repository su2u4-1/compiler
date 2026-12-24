@echo off
setlocal enabledelayedexpansion

rem usage: build.bat [riscv64|host], default is riscv64
set "TARGET=%~1"
if "%TARGET%"=="" set "TARGET=riscv64"

set "OTHER_FLAG=-Wall -Wextra"
if "%TARGET%"=="riscv64" (
    set "OTHER_FLAG=!OTHER_FLAG! -DTARGET_RISCV64"
) else if not "%TARGET%"=="host" (
    echo Unknown target "%TARGET%", expected riscv64 or host.
    exit /b 1
)
set "FLAG_OPTIMIZE=-O0 -g"
set "SRCDIR=src"
set "INCDIR=include"
set "OUTDIR=build"
set "OUTEXE=program.exe"
set "SOURCES="

if not exist "%SRCDIR%" (
    echo Source directory "%SRCDIR%" not found.
    exit /b 1
)
if not exist "%INCDIR%" (
    echo Include directory "%INCDIR%" not found.
    exit /b 1
)
for /r "%SRCDIR%" %%F in (*.c) do (
    set "SOURCES=!SOURCES! "%%~fF""
)
if "%SOURCES%"=="" (
    echo No .c files found under "%SRCDIR%".
    exit /b 1
)
if not exist "%OUTDIR%" mkdir "%OUTDIR%"

set "GCC_FLAGS=%OTHER_FLAG% %FLAG_OPTIMIZE%"

echo Build command: gcc %GCC_FLAGS% -I"%INCDIR%" %SOURCES% -o "%OUTDIR%\%OUTEXE%"

gcc %GCC_FLAGS% -I"%INCDIR%" %SOURCES% -o "%OUTDIR%\%OUTEXE%"
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo Build succeeded: "%OUTDIR%\%OUTEXE%"

endlocal & exit /b %errorlevel%
