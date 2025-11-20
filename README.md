# MiniUI

A super compact, beautiful C++ native UI demo using Win32 API and GDI+.

## Features
- **Ultra Compact**: 130x105 pixel window size.
- **Native**: Pure C++ with Win32 API & GDI+, no external DLLs required.
- **Beautiful**: Custom drawn UI with rounded corners, gradients, and hover effects.
- **Colorful**: Vibrant 9-color button grid.
- **Portable**: Statically linked, runs on any Windows machine without installation.

## Build
Requires MinGW (g++).

Run `build.bat` or manually:
```bash
g++ main.cpp -o BeautifulApp.exe -lgdiplus -lgdi32 -mwindows -municode -static-libgcc -static-libstdc++ -s -O2
```
