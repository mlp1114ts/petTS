@echo off


if "%1" == "-d" (
    gcc -std=c11 C/main.c -o pet.exe -Llib -Iinclude -lSDL3 -lwinmm -limm32 -lversion -lole32 -loleaut32 -luuid -lsetupapi -static -O0 -g -mwindows -DCMD_DBG
) else if "%1" == "-s" (
    gcc -std=c11 C/main.c -o pet.exe -Iinclude -S -masm=intel -O3
) else if "%1" == "-t" (
    windres C/icon.rc -O coff -o _icon_.o
    gcc -std=c11 C/main.c _icon_.o -o pet.exe -Llib -Iinclude -lSDL3 -O3 -s -mwindows -Wl,--gc-sections -Wl,--strip-all
    del _icon_.o
) else (
    windres C/icon.rc -O coff -o _icon_.o
    gcc -std=c11 C/main.c _icon_.o -o pet.exe -Llib -Iinclude -lSDL3 -lwinmm -limm32 -lversion -lole32 -loleaut32 -luuid -lsetupapi -static -O3 -s -mwindows -Wl,--gc-sections -Wl,--strip-all
    del _icon_.o
)