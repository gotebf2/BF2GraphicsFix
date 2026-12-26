i686-w64-mingw32-windres version.rc -O coff -o version.res
i686-w64-mingw32-gcc -O2 -Wall -Wno-cast-function-type -shared -static -s BF2GraphicsFixDll.c dinput8.def version.res -o dinput8.dll
