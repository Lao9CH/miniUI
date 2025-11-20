@echo off
setlocal enabledelayedexpansion
echo Compiling with size optimization and static linking...
echo This ensures the EXE can run on other PCs without runtime dependencies.
echo.
g++ -o BeautifulApp.exe main.cpp -lgdi32 -lgdiplus -luser32 -lshell32 -mwindows -municode -Os -s -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -Wl,--gc-sections -static-libgcc -static-libstdc++

if %errorlevel% neq 0 (
    echo Compilation Failed!
    pause
) else (
    echo Compilation Successful!
    echo.
    for %%F in (BeautifulApp.exe) do (
        set size=%%~zF
        set /a sizeKB=%%~zF/1024
        echo File size: !sizeKB! KB ^(%%~zF bytes^)
    )
    echo.
    echo Running BeautifulApp.exe...
    start BeautifulApp.exe
)
