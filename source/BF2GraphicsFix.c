/*
 * BF2GraphicsFix 2.1 - correcao permanente do grafico que cai apos logout + login (BF2 1.50).
 *
 * VideoSettings::apply (VA 4B2810) comeca assim:
 *     call hasChanges / test al,al / je 4B2852   ; 4B281D: 74 33 -> sai sem reenviar nada
 * Este programa troca so esse salto por dois NOPs (90 90), e desfaz se pedido.
 * O endereco e localizado pela tabela de secoes do PE e os bytes em volta sao conferidos antes.
 *
 * Uso: duplo clique, ou BF2GraphicsFix.exe [/apply | /undo] [/quiet] [caminho do BF2.exe]
 * Saida: 0 ok, 1 cancelado, 2 erro, 3 arquivo nao reconhecido
 */
#include <windows.h>
#include <shellapi.h>
#include <commdlg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#define TITLE      L"BF2 Graphics Fix"
#define FN_VA      0x004B2810u
#define JE_AT      13
#define BACKUP_EXT L".backup-graphicsfix"

/* a funcao inteira ate a chamada do renderizador; so os bytes 13 e 14 podem variar */
static const BYTE kCode[] = {
    0x53,0x56,0x8B,0xF1,0x8B,0x06,0xB3,0x01,0xFF,0x50,0x18,0x84,0xC0, 0x74,0x33, 0x8B,0x16,0x8B,0xCE,
    0xFF,0x52,0x3C,0x84,0xC0,0x74,0x06,0x88,0x9E,0x08,0x01,0x00,0x00,0xA1,0x80,0x55,0x9A,0x00,0x8B,0x48,
    0x10,0x8B,0x11,0x57,0xFF,0x52,0x74,0x8B,0xF8,0x85,0xFF,0x75,0x13 };
static const BYTE kOld[2] = { 0x74, 0x33 }, kNew[2] = { 0x90, 0x90 };

enum State { S_ORIGINAL, S_FIXED, S_UNKNOWN, S_IOERROR };
static BOOL quiet, retried;

static int say(UINT flags, const wchar_t* text)
{ return quiet ? IDYES : MessageBoxW(NULL, text, TITLE, flags | MB_SETFOREGROUND); }

static BOOL readAt(HANDLE f, DWORD off, void* b, DWORD n)
{ DWORD got; return SetFilePointer(f, off, NULL, FILE_BEGIN) == off && ReadFile(f, b, n, &got, NULL) && got == n; }

static enum State inspect(HANDLE f, DWORD* where)
{
    IMAGE_DOS_HEADER dos; IMAGE_NT_HEADERS32 nt; IMAGE_SECTION_HEADER s; BYTE code[sizeof kCode]; DWORD i, at, rva;
    if (!readAt(f, 0, &dos, sizeof dos) || dos.e_magic != IMAGE_DOS_SIGNATURE) return S_UNKNOWN;
    if (!readAt(f, dos.e_lfanew, &nt, sizeof nt) || nt.Signature != IMAGE_NT_SIGNATURE
        || nt.FileHeader.Machine != IMAGE_FILE_MACHINE_I386 || nt.OptionalHeader.ImageBase != 0x400000) return S_UNKNOWN;
    rva = FN_VA - nt.OptionalHeader.ImageBase;
    at = dos.e_lfanew + 4 + sizeof(IMAGE_FILE_HEADER) + nt.FileHeader.SizeOfOptionalHeader;
    for (i = 0; i < nt.FileHeader.NumberOfSections; ++i, at += sizeof s) {
        if (!readAt(f, at, &s, sizeof s)) return S_UNKNOWN;
        if (rva < s.VirtualAddress || rva - s.VirtualAddress + sizeof code > s.SizeOfRawData) continue;
        at = rva - s.VirtualAddress + s.PointerToRawData;
        if (!readAt(f, at, code, sizeof code)) return S_UNKNOWN;
        if (memcmp(code, kCode, JE_AT) || memcmp(code + JE_AT + 2, kCode + JE_AT + 2, sizeof code - JE_AT - 2)) return S_UNKNOWN;
        *where = at + JE_AT;
        if (!memcmp(code + JE_AT, kOld, 2)) return S_ORIGINAL;
        if (!memcmp(code + JE_AT, kNew, 2)) return S_FIXED;
        return S_UNKNOWN;
    }
    return S_UNKNOWN;
}

static BOOL exists(const wchar_t* p)
{ DWORD a = GetFileAttributesW(p); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY); }

static BOOL choose(wchar_t* path, DWORD n)
{
    OPENFILENAMEW o; wchar_t* cut;
    GetModuleFileNameW(NULL, path, n); path[n - 1] = 0;
    if ((cut = wcsrchr(path, L'\\')) && (cut - path) + 9 < n) { wcscpy(cut + 1, L"BF2.exe"); if (exists(path)) return TRUE; }
    if (quiet) return FALSE;
    memset(&o, 0, sizeof o); o.lStructSize = sizeof o; wcscpy(path, L"BF2.exe");
    o.lpstrFilter = L"BF2.exe\0BF2.exe\0"; o.lpstrFile = path; o.nMaxFile = n;
    o.lpstrTitle = L"Escolha o BF2.exe na pasta do Battlefield 2";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    return GetOpenFileNameW(&o);
}

/* Reabre este programa como administrador. /admin impede que ele tente isso duas vezes. */
static int runAsAdmin(const wchar_t* path, int mode)
{
    wchar_t self[2048], args[2200]; SHELLEXECUTEINFOW x;
    if (!GetModuleFileNameW(NULL, self, 2048)) return 2;
    swprintf(args, 2200, L"/admin %ls \"%ls\"", mode == 1 ? L"/apply" : L"/undo", path);
    memset(&x, 0, sizeof x); x.cbSize = sizeof x; x.lpVerb = L"runas"; x.lpFile = self; x.lpParameters = args; x.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&x)) return 0;
    say(MB_ICONERROR, L"É preciso permissão de administrador para alterar a pasta do jogo. Nada foi alterado.");
    return 1;
}

/* troca os 2 bytes e confere lendo de volta */
static BOOL swap(HANDLE f, DWORD at, const BYTE* b)
{
    BYTE seen[2]; DWORD put;
    return SetFilePointer(f, at, NULL, FILE_BEGIN) == at && WriteFile(f, b, 2, &put, NULL) && put == 2
        && FlushFileBuffers(f) && readAt(f, at, seen, 2) && !memcmp(seen, b, 2);
}

int WINAPI wWinMain(HINSTANCE me, HINSTANCE prev, LPWSTR cmdline, int show)
{
    wchar_t path[2048] = L"", backup[2100], msg[4600]; int argc, i, mode = 0; DWORD at = 0, err; HANDLE f; enum State st;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    (void)me; (void)prev; (void)cmdline; (void)show;
    for (i = 1; argv && i < argc; ++i) {
        if (!lstrcmpiW(argv[i], L"/apply")) mode = 1;
        else if (!lstrcmpiW(argv[i], L"/undo")) mode = 2;
        else if (!lstrcmpiW(argv[i], L"/quiet")) quiet = TRUE;
        else if (!lstrcmpiW(argv[i], L"/admin")) retried = TRUE;
        else if (wcslen(argv[i]) < 2048) wcscpy(path, argv[i]);
    }
    if (!path[0] && !choose(path, 2048)) return 1;

    f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) { say(MB_ICONERROR, L"Não consegui abrir o arquivo escolhido."); return 2; }
    st = inspect(f, &at); CloseHandle(f);
    if (st == S_UNKNOWN) {
        say(MB_ICONERROR, L"Este arquivo não é o BF2.exe 1.50 esperado.\n\nNada foi alterado.");
        return 3;
    }
    if (!mode) {
        if (st == S_ORIGINAL) {
            swprintf(msg, 4600, L"%ls\n\nAplicar a correção permanente do gráfico após logout/login?\n\nFeche o jogo antes. Será criada uma cópia de segurança.", path);
            if (say(MB_YESNO | MB_ICONQUESTION, msg) != IDYES) return 1;
            mode = 1;
        } else {
            swprintf(msg, 4600, L"%ls\n\nA correção já está aplicada.\n\nDeseja DESFAZER e voltar ao original?", path);
            if (say(MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2, msg) != IDYES) return 1;
            mode = 2;
        }
    }
    if ((mode == 1 && st == S_FIXED) || (mode == 2 && st == S_ORIGINAL)) {
        say(MB_ICONINFORMATION, mode == 1 ? L"A correção já estava aplicada." : L"O arquivo já está sem a correção.");
        return 0;
    }

    /* Copia antes de abrir para gravacao. Em "Arquivos de Programas" o BF2.exe pode estar liberado
       e a pasta nao, entao a falta de permissao pode aparecer aqui ou na abertura logo abaixo. */
    if (mode == 1) {
        swprintf(backup, 2100, L"%ls" BACKUP_EXT, path);
        for (i = 2; exists(backup) && i < 100; ++i) swprintf(backup, 2100, L"%ls" BACKUP_EXT L"-%d", path, i);
        if (!CopyFileW(path, backup, TRUE)) {
            err = GetLastError();
            if (err == ERROR_ACCESS_DENIED && !quiet && !retried) return runAsAdmin(path, mode);
            swprintf(msg, 4600, L"Não consegui criar a cópia de segurança (erro %lu). Nada foi alterado.\n\nFeche o jogo e o BF2Hub e execute este programa como administrador.", err);
            say(MB_ICONERROR, msg); return 2;
        }
    }
    f = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        err = GetLastError();
        if (mode == 1) DeleteFileW(backup);
        if (err == ERROR_ACCESS_DENIED && !quiet && !retried && !(GetFileAttributesW(path) & FILE_ATTRIBUTE_READONLY))
            return runAsAdmin(path, mode);
        if (err == ERROR_SHARING_VIOLATION) wcscpy(msg, L"O BF2.exe está em uso. Feche o jogo e o BF2Hub e tente de novo.");
        else swprintf(msg, 4600, L"Sem permissão para alterar o BF2.exe (erro %lu). Nada foi alterado.\n\nFeche o jogo, tire o atributo \"Somente leitura\" do arquivo e execute como administrador.", err);
        say(MB_ICONERROR, msg); return 2;
    }
    st = inspect(f, &at);
    if (st != (mode == 1 ? S_ORIGINAL : S_FIXED)) {
        CloseHandle(f); if (mode == 1) DeleteFileW(backup);
        say(MB_ICONERROR, L"O arquivo mudou durante a operação. Nada foi alterado."); return 2;
    }
    if (!swap(f, at, mode == 1 ? kNew : kOld)) {
        swap(f, at, mode == 1 ? kOld : kNew); CloseHandle(f);
        say(MB_ICONERROR, L"Falha ao gravar no BF2.exe. Se o jogo não abrir, use a cópia de segurança na mesma pasta."); return 2;
    }
    CloseHandle(f);
    if (mode == 1) swprintf(msg, 4600, L"Correção aplicada.\n\nCópia do original:\n%ls\n\nPara desfazer, abra este programa de novo.", backup);
    else wcscpy(msg, L"Correção removida. O BF2.exe voltou ao que era.");
    say(MB_ICONINFORMATION, msg);
    return 0;
}
