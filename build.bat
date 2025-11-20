@echo off
echo Finding Visual Studio Compiler...

:: 尝试查找常见的 VS 安装路径
set "VS_PATH="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"

if "%VS_PATH%"=="" (
    echo Error: Visual Studio not found. Please compile manually using cl.exe or g++.
    echo Example: cl main.cpp user32.lib gdi32.lib gdiplus.lib
    pause
    exit /b
)

echo Using VS at: %VS_PATH%
call "%VS_PATH%"

echo.
echo Compiling...
cl.exe /nologo /EHsc /O2 main.cpp user32.lib gdi32.lib gdiplus.lib /link /SUBSYSTEM:WINDOWS /OUT:BeautifulApp.exe

if %errorlevel% neq 0 (
    echo Compilation Failed!
    pause
) else (
    echo Compilation Successful!
    echo Running BeautifulApp.exe...
    start BeautifulApp.exe
)
