/*
 * BF2GraphicsFix 3.0 (dinput8.dll) - corrige o grafico que cai apos logout + login (BF2 1.50).
 *
 * O BF2.exe ja importa DINPUT8.dll, entao o Windows carrega este arquivo da pasta do jogo.
 * Ele troca, so na memoria, o salto em 4B281D (74 33 -> 90 90) e repassa todas as funcoes
 * do DirectInput para a dinput8.dll verdadeira do Windows. Nenhum arquivo e alterado.
 * Se os bytes em volta nao forem os esperados, nada e mudado.
 */
#include <windows.h>
#include <string.h>

#define FN    ((BYTE*)0x004B2810)
#define JE_AT 13
static const BYTE kCode[] = {
    0x53,0x56,0x8B,0xF1,0x8B,0x06,0xB3,0x01,0xFF,0x50,0x18,0x84,0xC0, 0x74,0x33, 0x8B,0x16,0x8B,0xCE,
    0xFF,0x52,0x3C,0x84,0xC0,0x74,0x06,0x88,0x9E,0x08,0x01,0x00,0x00,0xA1,0x80,0x55,0x9A,0x00,0x8B,0x48,
    0x10,0x8B,0x11,0x57,0xFF,0x52,0x74,0x8B,0xF8,0x85,0xFF,0x75,0x13 };

static void applyFix(void)
{
    MEMORY_BASIC_INFORMATION m; DWORD old, tmp;
    if ((void*)GetModuleHandleA(NULL) != (void*)0x400000) return;
    if (!VirtualQuery(FN, &m, sizeof m) || m.State != MEM_COMMIT || m.AllocationBase != (void*)0x400000
        || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD))
        || FN + sizeof kCode > (BYTE*)m.BaseAddress + m.RegionSize) return;
    if (memcmp(FN, kCode, sizeof kCode)) return;
    if (!VirtualProtect(FN + JE_AT, 2, PAGE_EXECUTE_READWRITE, &old)) return;
    FN[JE_AT] = 0x90; FN[JE_AT + 1] = 0x90;
    VirtualProtect(FN + JE_AT, 2, old, &tmp);
    FlushInstructionCache(GetCurrentProcess(), FN + JE_AT, 2);
}

/* A DLL verdadeira e carregada na primeira chamada, nunca dentro do DllMain. */
static FARPROC real(const char* name)
{
    static HMODULE volatile dll;
    if (!dll) {
        char path[MAX_PATH + 16]; UINT n = GetSystemDirectoryA(path, MAX_PATH);
        if (!n || n >= MAX_PATH) return NULL;
        lstrcpyA(path + n, "\\dinput8.dll");
        dll = LoadLibraryA(path);
    }
    return dll ? GetProcAddress(dll, name) : NULL;
}

HRESULT WINAPI P_DirectInput8Create(HINSTANCE a, DWORD b, REFIID c, void** d, IUnknown* e)
{
    typedef HRESULT (WINAPI* T)(HINSTANCE, DWORD, REFIID, void**, IUnknown*);
    T f = (T)real("DirectInput8Create"); return f ? f(a, b, c, d, e) : E_FAIL;
}
HRESULT WINAPI P_DllCanUnloadNow(void)
{ typedef HRESULT (WINAPI* T)(void); T f = (T)real("DllCanUnloadNow"); return f ? f() : S_FALSE; }
HRESULT WINAPI P_DllGetClassObject(REFCLSID a, REFIID b, void** c)
{ typedef HRESULT (WINAPI* T)(REFCLSID, REFIID, void**); T f = (T)real("DllGetClassObject"); return f ? f(a, b, c) : E_FAIL; }
HRESULT WINAPI P_DllRegisterServer(void)
{ typedef HRESULT (WINAPI* T)(void); T f = (T)real("DllRegisterServer"); return f ? f() : E_FAIL; }
HRESULT WINAPI P_DllUnregisterServer(void)
{ typedef HRESULT (WINAPI* T)(void); T f = (T)real("DllUnregisterServer"); return f ? f() : E_FAIL; }
const void* WINAPI P_GetdfDIJoystick(void)
{ typedef const void* (WINAPI* T)(void); T f = (T)real("GetdfDIJoystick"); return f ? f() : NULL; }

BOOL WINAPI DllMain(HINSTANCE self, DWORD why, LPVOID r)
{
    (void)r;
    if (why == DLL_PROCESS_ATTACH) { DisableThreadLibraryCalls(self); applyFix(); }
    return TRUE;
}
