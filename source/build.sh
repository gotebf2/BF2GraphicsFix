i686-w64-mingw32-windres fix.rc -O coff -o fix.res
i686-w64-mingw32-gcc -O2 -Wall -municode -mwindows -static -s BF2GraphicsFix.c fix.res -o BF2GraphicsFix.exe -lcomdlg32 -lshell32
