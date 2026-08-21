@echo off
rem ---------------------------------------------------------------
rem Builds nosleep.exe.
rem Uses MSVC (cl.exe) when available, otherwise MinGW-w64 (gcc.exe).
rem
rem Easiest way to get a compiler:
rem   - Visual Studio (or the free "Build Tools for Visual Studio"),
rem     then open an "x64 Native Tools Command Prompt for VS" and
rem     run this file, or
rem   - MinGW-w64 (e.g. MSYS2 or WinLibs), with gcc.exe in PATH.
rem ---------------------------------------------------------------
setlocal

where cl >nul 2>nul
if not errorlevel 1 goto msvc

where gcc >nul 2>nul
if not errorlevel 1 goto mingw

echo [error] No C compiler found in PATH.
echo         Open an "x64 Native Tools Command Prompt for VS"
echo         (Visual Studio / Build Tools) or install MinGW-w64,
echo         then run build.bat again.
exit /b 1

:msvc
echo Building with MSVC...
rem /MT links the C runtime statically so nosleep.exe runs on any Windows
rem machine without needing VCRUNTIME140.dll or the VC++ redistributable.
cl /nologo /W4 /O2 /MT nosleep.c /Fe:nosleep.exe
if errorlevel 1 (
    echo [error] Build failed.
    exit /b 1
)
del nosleep.obj >nul 2>nul
echo Done: nosleep.exe
exit /b 0

:mingw
echo Building with MinGW-w64 gcc...
gcc -Wall -Wextra -O2 nosleep.c -o nosleep.exe
if errorlevel 1 (
    echo [error] Build failed.
    exit /b 1
)
echo Done: nosleep.exe
exit /b 0
