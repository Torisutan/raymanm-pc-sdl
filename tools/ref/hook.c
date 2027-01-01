/* Test only: the harness (src/app/regress.c) at the Win32 imports of the game, for the VC6 reference and the Win32
 * build. The game's code stays as it is; its calls to these imports land here: before anything of the game runs, the
 * exe's own import table gets these functions (end of this file).
 *
 * Always:                 the settings folder is RM_WINDIR, its drive answers as the game's disk
 * With RM_REGRESS_OUT:    virtual clock, fixed rand(), scripted keyboard and mouse, pictures; the window never takes
 *                         the focus or the mouse and stays behind the others; named objects carry the process id */
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "app/regress.h"
#if _MSC_VER < 1300
#include "GLI/Specif/d3d8.h" /* of the import: the port has no Direct3D */
#endif

#define REAL(dll, name, ret, conv, args) \
    static ret (conv *pfn) args; if (pfn == NULL) pfn = (ret (conv *) args)GetProcAddress(LoadLibraryA(dll), name)

static DWORD gs_ulEngineThread; /* retail: 0 until it is started, the start runs in the main thread; the port: always the main thread */

int REGRESS_fn_bEngine(void)
{
    return gs_ulEngineThread == 0 || GetCurrentThreadId() == gs_ulEngineThread;
}

/* ---- disk and settings ---- */

static UINT WINAPI fn_GetWindowsDirectory(LPSTR sz, UINT n)
{
    if (!GetEnvironmentVariableA("RM_WINDIR", sz, n))
        lstrcpynA(sz, ".", n);
    return lstrlenA(sz);
}

static int fn_bTestDrive(LPCSTR szRoot)
{
    char a_c[MAX_PATH];

    return GetEnvironmentVariableA("RM_WINDIR", a_c, MAX_PATH) && szRoot != NULL && (a_c[0] & ~32) == (szRoot[0] & ~32);
}

static UINT WINAPI fn_GetDriveType(LPCSTR szRoot)
{
    return fn_bTestDrive(szRoot) ? DRIVE_CDROM : DRIVE_FIXED;
}

static BOOL WINAPI fn_GetVolumeInformation(LPCSTR szRoot, LPSTR sz, DWORD n, LPDWORD a, LPDWORD b, LPDWORD c, LPSTR d, DWORD m)
{
    lstrcpynA(sz, fn_bTestDrive(szRoot) ? "RaymanM2" : "", n);
    return TRUE;
}

/* ---- clock, random numbers, threads ---- */

#if _MSC_VER < 1300 /* the port asks for the time in TMR/Timer.c */
static DWORD WINAPI fn_GetTickCount(void)
{
    REAL("kernel32.dll", "GetTickCount", DWORD, WINAPI, (void));
    return REGRESS_fn_bActive() ? REGRESS_fn_ulClock(REGRESS_fn_bEngine()) : pfn();
}

static DWORD WINAPI fn_timeGetTime(void)
{
    REAL("winmm.dll", "timeGetTime", DWORD, WINAPI, (void));
    return REGRESS_fn_bActive() ? REGRESS_fn_ulClock(REGRESS_fn_bEngine()) : pfn();
}

static BOOL WINAPI fn_QueryPerformanceFrequency(LARGE_INTEGER *p)
{
    REAL("kernel32.dll", "QueryPerformanceFrequency", BOOL, WINAPI, (LARGE_INTEGER *));
    if (!REGRESS_fn_bActive())
        return pfn(p);
    p->QuadPart = 1000000;
    return TRUE;
}

static BOOL WINAPI fn_QueryPerformanceCounter(LARGE_INTEGER *p)
{
    REAL("kernel32.dll", "QueryPerformanceCounter", BOOL, WINAPI, (LARGE_INTEGER *));
    if (!REGRESS_fn_bActive())
        return pfn(p);
    /* a LAN session keeps its time while a level loads, so there these calls must not count */
    p->QuadPart = (LONGLONG)REGRESS_fn_ulClock(REGRESS_fn_bEngine() ? 2 : 0) * 1000;
    return TRUE;
}

static void WINAPI fn_GetLocalTime(LPSYSTEMTIME p)
{
    REAL("kernel32.dll", "GetLocalTime", void, WINAPI, (LPSYSTEMTIME));
    pfn(p);
    if (REGRESS_fn_bActive())
    {
        memset(p, 0, sizeof(*p));
        p->wYear = 2001;
        p->wMonth = 11;
        p->wDayOfWeek = 5;
        p->wDay = 30;
        p->wHour = 12;
    }
}

#endif

static time_t (__cdecl *gs_pfnTime)(time_t *);  /* the C runtime of this exe */
static int (__cdecl *gs_pfnRand)(void);

static time_t __cdecl fn_time(time_t *p)
{
    time_t t;
    t = REGRESS_fn_bActive() ? (time_t)(1007121600 + REGRESS_fn_ulClock(0) / 1000) : gs_pfnTime(NULL);
    if (p != NULL)
        *p = t;
    return t;
}

#if _MSC_VER < 1300
/* The sound library's programs run in the engine thread too, but when they do depends on what has been played, in real
 * time. Their draws come from the C runtime's own generator, so that they do not move the engine's. The port's sound
 * library has a generator of its own (docs/DEVIATIONS.md 1). */
extern void *g_pfnSoundRandom; /* hook_snd.cpp */
#pragma optimize("y", off) /* the caller's address is read through the frame pointer */
static int __cdecl fn_rand(void)
{
    unsigned long ulCaller;

    __asm mov eax, [ebp + 4]
    __asm mov ulCaller, eax
    if (!REGRESS_fn_bActive() || !REGRESS_fn_bEngine() || ulCaller - (unsigned long)g_pfnSoundRandom < 0x60)
        return gs_pfnRand();
    return REGRESS_fn_iRand();
}
#pragma optimize("", on)
#endif

/* where a run crashed: the address and what looks like return addresses, for the .map file */
static LONG WINAPI fn_lCrash(EXCEPTION_POINTERS *p_st)
{
    char *p_cBase = (char *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *p_stNt = (IMAGE_NT_HEADERS *)(p_cBase + ((IMAGE_DOS_HEADER *)p_cBase)->e_lfanew);
    char *p_cEnd = p_cBase + p_stNt->OptionalHeader.BaseOfCode + p_stNt->OptionalHeader.SizeOfCode;
#if defined(_M_ARM64)
    char **d_p_c = (char **)p_st->ContextRecord->Sp;
#elif defined(_WIN64)
    char **d_p_c = (char **)p_st->ContextRecord->Rsp;
#else
    char **d_p_c = (char **)p_st->ContextRecord->Esp;
#endif
    int i, n;

    fprintf(stderr, "crash %08lx at %p (base %p):", p_st->ExceptionRecord->ExceptionCode, p_st->ExceptionRecord->ExceptionAddress, p_cBase);
    for (i = n = 0; i < 1000 && n < 24 && !IsBadReadPtr(d_p_c + i, sizeof(*d_p_c)); i++)
        if (d_p_c[i] > p_cBase + 0x1000 && d_p_c[i] < p_cEnd)
        {
            fprintf(stderr, " %p", d_p_c[i]);
            n++;
        }
    fprintf(stderr, "\n");
    fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

#if _MSC_VER < 1300
extern DWORD WINAPI GAM_PC_fn_ulEngineThreadProc(LPVOID lpParameter);

static HANDLE WINAPI fn_CreateThread(LPSECURITY_ATTRIBUTES a, DWORD n, LPTHREAD_START_ROUTINE f, LPVOID p, DWORD fl, LPDWORD pId)
{
    HANDLE h;
    REAL("kernel32.dll", "CreateThread", HANDLE, WINAPI, (LPSECURITY_ATTRIBUTES, DWORD, LPTHREAD_START_ROUTINE, LPVOID, DWORD, LPDWORD));
    h = pfn(a, n, f, p, fl | CREATE_SUSPENDED, pId);
    if (f == GAM_PC_fn_ulEngineThreadProc)
    {
        gs_ulEngineThread = *pId;
        if (REGRESS_fn_bActive())
            SetUnhandledExceptionFilter(fn_lCrash); /* not earlier: the C runtime sets its own at the start */
    }
    if (!(fl & CREATE_SUSPENDED))
        ResumeThread(h);
    return h;
}
#else
static void __cdecl fn_vStartEngine(void)
{
    gs_ulEngineThread = GetCurrentThreadId();
    if (REGRESS_fn_bActive())
    {
        SetUnhandledExceptionFilter(fn_lCrash);
        waveOutSetVolume(NULL, 0); /* this process only: a run makes no noise */
    }
}

/* the C runtime calls this with the constructors of the game, after it has set a filter of its own */
#pragma section(".CRT$XCY", long, read) /* read only like the C runtime's own, or the linker keeps them apart */
__declspec(allocate(".CRT$XCY")) void (__cdecl *REGRESS_g_pfnStartEngine)(void) = fn_vStartEngine;
#endif

/* a function pointer in a table that may be read only */
static void fn_vPut(void **d_pfn, int i, void *pfn)
{
    DWORD ulOld;

    if (d_pfn[i] != pfn && VirtualProtect(d_pfn + i, sizeof(*d_pfn), PAGE_EXECUTE_READWRITE, &ulOld))
    {
        d_pfn[i] = pfn;
        VirtualProtect(d_pfn + i, sizeof(*d_pfn), ulOld, &ulOld);
    }
}

#if _MSC_VER < 1300 /* the port draws, and asks for input, with SDL */
/* ---- pictures: shotFRAME.bmp in the current folder, the back buffer just before it is presented ---- */

static HRESULT (WINAPI *gs_pfnPresent)(IDirect3DDevice8 *, const RECT *, const RECT *, HWND, const RGNDATA *);

/* slot 28; the game does not use it, so its d3d8.h has no name for it */
typedef HRESULT (WINAPI *tdpfnCopyRects)(IDirect3DDevice8 *, IDirect3DSurface8 *, const RECT *, UINT, IDirect3DSurface8 *, const POINT *);

static void fn_vShot(IDirect3DDevice8 *p_stDevice)
{
    IDirect3DSurface8 *p_stBack = NULL, *p_stImage = NULL;
    D3DSURFACE_DESC stDesc;
    D3DLOCKED_RECT stLock;
    BITMAPFILEHEADER stFile;
    BITMAPINFOHEADER stInfo;
    char szName[40];
    FILE *p_stFile;
    LONG y;

    if (p_stDevice->lpVtbl->GetBackBuffer(p_stDevice, 0, 0, &p_stBack) != 0)
        return;
    p_stBack->lpVtbl->GetDesc(p_stBack, &stDesc);
    if ((stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        && p_stDevice->lpVtbl->CreateImageSurface(p_stDevice, stDesc.Width, stDesc.Height, stDesc.Format, &p_stImage) == 0)
    {
        if (((tdpfnCopyRects)((void **)p_stDevice->lpVtbl)[28])(p_stDevice, p_stBack, NULL, 0, p_stImage, NULL) == 0
            && p_stImage->lpVtbl->LockRect(p_stImage, &stLock, NULL, D3DLOCK_READONLY) == 0)
        {
            memset(&stFile, 0, sizeof(stFile));
            memset(&stInfo, 0, sizeof(stInfo));
            stFile.bfType = 0x4D42;
            stFile.bfOffBits = sizeof(stFile) + sizeof(stInfo);
            stFile.bfSize = stFile.bfOffBits + stDesc.Width * stDesc.Height * 4;
            stInfo.biSize = sizeof(stInfo);
            stInfo.biWidth = stDesc.Width;
            stInfo.biHeight = -(LONG)stDesc.Height;
            stInfo.biPlanes = 1;
            stInfo.biBitCount = 32;
            wsprintfA(szName, "shot%05u.bmp", REGRESS_fn_ulFrame());
            if ((p_stFile = fopen(szName, "wb")) != NULL)
            {
                fwrite(&stFile, sizeof(stFile), 1, p_stFile);
                fwrite(&stInfo, sizeof(stInfo), 1, p_stFile);
                for (y = 0; y < (LONG)stDesc.Height; y++)
                    fwrite((char *)stLock.pBits + y * stLock.Pitch, 4, stDesc.Width, p_stFile);
                fclose(p_stFile);
            }
            p_stImage->lpVtbl->UnlockRect(p_stImage);
        }
        p_stImage->lpVtbl->Release(p_stImage);
    }
    p_stBack->lpVtbl->Release(p_stBack);
}

static HRESULT WINAPI fn_Present(IDirect3DDevice8 *p, const RECT *a, const RECT *b, HWND h, const RGNDATA *r)
{
    static unsigned long s_ulLast;

    if (REGRESS_fn_bShot(REGRESS_fn_ulFrame()) && s_ulLast != REGRESS_fn_ulFrame())
    {
        s_ulLast = REGRESS_fn_ulFrame();
        fn_vShot(p);
    }
    /* a present waits for the display; the run does not need it: every 30th shows that it goes on */
    return REGRESS_fn_ulFrame() % 30 == 0 ? gs_pfnPresent(p, a, b, h, r) : 0;
}

/* the engine times fades and animated textures by the refresh rate of the display: the same on every computer */
static HRESULT (WINAPI *gs_pfnGetDisplayMode)(IDirect3DDevice8 *, D3DDISPLAYMODE *);

static HRESULT WINAPI fn_GetDisplayMode(IDirect3DDevice8 *p, D3DDISPLAYMODE *p_stMode)
{
    HRESULT r = gs_pfnGetDisplayMode(p, p_stMode);

    p_stMode->RefreshRate = 60;
    return r;
}

typedef HRESULT (WINAPI *tdpfnCreateD3DDevice)(void *, UINT, DWORD, HWND, DWORD, void *, IDirect3DDevice8 **);
static tdpfnCreateD3DDevice gs_pfnCreateD3DDevice;

static HRESULT WINAPI fn_CreateD3DDevice(void *p, UINT a, DWORD t, HWND h, DWORD f, void *pp, IDirect3DDevice8 **pp_stDevice)
{
    HRESULT r = gs_pfnCreateD3DDevice(p, a, t, h, f, pp, pp_stDevice);

    if (r == 0)
    {
        void **d_pfn = (void **)(*pp_stDevice)->lpVtbl;
        if (d_pfn[8] != (void *)fn_GetDisplayMode)
            *(void **)&gs_pfnGetDisplayMode = d_pfn[8];
        if (d_pfn[15] != (void *)fn_Present)
            *(void **)&gs_pfnPresent = d_pfn[15];
        fn_vPut(d_pfn, 8, (void *)fn_GetDisplayMode);
        fn_vPut(d_pfn, 15, (void *)fn_Present);
    }
    return r;
}

static void *WINAPI fn_Direct3DCreate8(UINT ulVersion)
{
    void *p;
    REAL("d3d8.dll", "Direct3DCreate8", void *, WINAPI, (UINT));
    p = pfn(ulVersion);
    if (p != NULL && REGRESS_fn_bActive())
    {
        void **d_pfn = *(void ***)p;
        if (d_pfn[15] != (void *)fn_CreateD3DDevice)
            gs_pfnCreateD3DDevice = (tdpfnCreateD3DDevice)d_pfn[15];
        fn_vPut(d_pfn, 15, (void *)fn_CreateD3DDevice);
    }
    return p;
}

/* ---- keyboard and mouse: the methods of the DirectInput objects are replaced in their tables ---- */

static HRESULT WINAPI fn_Ok1(void *p) { return 0; }
static HRESULT WINAPI fn_Ok3(void *p, HWND h, DWORD f) { return 0; }

static HRESULT WINAPI fn_GetDeviceState(void *p, DWORD n, unsigned char *p_uc)
{
    REGRESS_tdstInput stInput;

    memset(p_uc, 0, n);
    if (n == 256)
        REGRESS_fn_vFrame();
    REGRESS_fn_vGetInput(&stInput);
    if (n == 256)
        memcpy(p_uc, stInput.a_ucKey, 256);
    else if (n == 16)
        p_uc[12] = (unsigned char)(stInput.bClick ? 0x80 : 0);
    else
        return 0x8007001E; /* a joystick: DIERR_INPUTLOST */
    return 0;
}

typedef HRESULT (WINAPI *tdpfnCreateDevice)(void *, const GUID *, void ***, void *);
static tdpfnCreateDevice gs_pfnCreateDevice;

static HRESULT WINAPI fn_CreateDevice(void *p, const GUID *g, void ***pp, void *u)
{
    HRESULT r = gs_pfnCreateDevice(p, g, pp, u);

    if (r == 0)
    {
        void **d_pfn = (void **)**pp;
        fn_vPut(d_pfn, 7, (void *)fn_Ok1);             /* Acquire */
        fn_vPut(d_pfn, 8, (void *)fn_Ok1);             /* Unacquire */
        fn_vPut(d_pfn, 9, (void *)fn_GetDeviceState);
        fn_vPut(d_pfn, 13, (void *)fn_Ok3);            /* SetCooperativeLevel */
        fn_vPut(d_pfn, 25, (void *)fn_Ok1);            /* Poll */
    }
    return r;
}

static HRESULT WINAPI fn_DirectInput8Create(HINSTANCE h, DWORD v, const GUID *g, void **pp, void *u)
{
    HRESULT r;
    REAL("dinput8.dll", "DirectInput8Create", HRESULT, WINAPI, (HINSTANCE, DWORD, const GUID *, void **, void *));
    r = pfn(h, v, g, pp, u);
    if (r == 0 && REGRESS_fn_bActive())
    {
        void **d_pfn = *(void ***)*pp;
        waveOutSetVolume(NULL, 0); /* this process only: a run makes no noise */
        if (d_pfn[3] != (void *)fn_CreateDevice)
            gs_pfnCreateDevice = (tdpfnCreateDevice)d_pfn[3];
        fn_vPut(d_pfn, 3, (void *)fn_CreateDevice);
    }
    return r;
}

#endif

/* ---- window ---- */

#define USER(name, ret, args) REAL("user32.dll", name, ret, WINAPI, args)
static HWND gs_hFocus;

static BOOL WINAPI fn_ClipCursor(const RECT *r) { USER("ClipCursor", BOOL, (const RECT *)); return REGRESS_fn_bActive() ? TRUE : pfn(r); }
static BOOL WINAPI fn_SetCursorPos(int x, int y) { USER("SetCursorPos", BOOL, (int, int)); return REGRESS_fn_bActive() ? TRUE : pfn(x, y); }
static SHORT WINAPI fn_GetAsyncKeyState(int k) { USER("GetAsyncKeyState", SHORT, (int)); return REGRESS_fn_bActive() ? (SHORT)0 : pfn(k); }

static BOOL WINAPI fn_GetClipCursor(RECT *r)
{
    USER("GetClipCursor", BOOL, (RECT *));
    return REGRESS_fn_bActive() ? SetRect(r, 0, 0, 640, 480) : pfn(r);
}

static BOOL WINAPI fn_GetCursorPos(POINT *p)
{
    REGRESS_tdstInput stInput;
    USER("GetCursorPos", BOOL, (POINT *));
    if (!REGRESS_fn_bActive())
        return pfn(p);
    REGRESS_fn_vGetInput(&stInput);
    p->x = stInput.lMouseX;
    p->y = stInput.lMouseY;
    return TRUE;
}

static HWND WINAPI fn_CreateWindowEx(DWORD ex, LPCSTR c, LPCSTR t, DWORD s, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID l)
{
    USER("CreateWindowExA", HWND, (DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID));
    return pfn(REGRESS_fn_bActive() ? ex | 0x08000000 | WS_EX_TOOLWINDOW : ex, c, t, s, x, y, w, h, p, m, i, l); /* WS_EX_NOACTIVATE */
}

static BOOL WINAPI fn_ShowWindow(HWND h, int n)
{
    USER("ShowWindow", BOOL, (HWND, int));
    return pfn(h, REGRESS_fn_bActive() && n != SW_HIDE ? SW_SHOWNOACTIVATE : n);
}

static BOOL WINAPI fn_SetWindowPos(HWND h, HWND a, int x, int y, int w, int i, UINT f)
{
    USER("SetWindowPos", BOOL, (HWND, HWND, int, int, int, int, UINT));
    return REGRESS_fn_bActive() ? pfn(h, HWND_BOTTOM, x, y, w, i, (f | SWP_NOACTIVATE) & ~SWP_NOZORDER) : pfn(h, a, x, y, w, i, f);
}

static BOOL WINAPI fn_MoveWindow(HWND h, int x, int y, int w, int i, BOOL r)
{
    USER("MoveWindow", BOOL, (HWND, int, int, int, int, BOOL));
    return REGRESS_fn_bActive() ? fn_SetWindowPos(h, HWND_BOTTOM, x, y, w, i, 0) : pfn(h, x, y, w, i, r);
}

static HWND WINAPI fn_SetFocus(HWND h)
{
    USER("SetFocus", HWND, (HWND));
    return REGRESS_fn_bActive() ? (gs_hFocus = h) : pfn(h);
}

static HWND WINAPI fn_GetFocus(void)
{
    USER("GetFocus", HWND, (void));
    return REGRESS_fn_bActive() ? gs_hFocus : pfn();
}

static BOOL WINAPI fn_SetForegroundWindow(HWND h)
{
    USER("SetForegroundWindow", BOOL, (HWND));
    return REGRESS_fn_bActive() ? TRUE : pfn(h);
}

static BOOL WINAPI fn_SystemParametersInfo(UINT a, UINT b, PVOID c, UINT d)
{
    USER("SystemParametersInfoA", BOOL, (UINT, UINT, PVOID, UINT));
    return REGRESS_fn_bActive() && (a == SPI_SETSCREENSAVEACTIVE || a == SPI_SCREENSAVERRUNNING) ? TRUE : pfn(a, b, c, d);
}

/* a message box would wait for ever: into the output, then the end */
static int WINAPI fn_MessageBox(HWND h, LPCSTR szText, LPCSTR szTitle, UINT f)
{
    USER("MessageBoxA", int, (HWND, LPCSTR, LPCSTR, UINT));
    if (!REGRESS_fn_bActive())
        return pfn(h, szText, szTitle, f);
    fprintf(stderr, "message box: %s: %s\n", szTitle, szText);
    fflush(stderr);
    ExitProcess(3);
}

/* ---- named objects: more than one game at a time ---- */

static const char *fn_szOwn(char *a_c, const char *sz)
{
    if (sz == NULL || !REGRESS_fn_bActive() || strncmp(sz, "RM_REGRESS", 10) == 0) /* the harness's own are shared */
        return sz;
    wsprintfA(a_c, "%s_%lu", sz, GetCurrentProcessId());
    return a_c;
}

static HANDLE WINAPI fn_CreateMutex(LPSECURITY_ATTRIBUTES a, BOOL b, LPCSTR sz)
{
    char a_c[MAX_PATH];
    REAL("kernel32.dll", "CreateMutexA", HANDLE, WINAPI, (LPSECURITY_ATTRIBUTES, BOOL, LPCSTR));
    return pfn(a, b, fn_szOwn(a_c, sz));
}

static HANDLE WINAPI fn_CreateSemaphore(LPSECURITY_ATTRIBUTES a, LONG i, LONG m, LPCSTR sz)
{
    char a_c[MAX_PATH];
    REAL("kernel32.dll", "CreateSemaphoreA", HANDLE, WINAPI, (LPSECURITY_ATTRIBUTES, LONG, LONG, LPCSTR));
    return pfn(a, i, m, fn_szOwn(a_c, sz));
}

static HANDLE WINAPI fn_CreateEvent(LPSECURITY_ATTRIBUTES a, BOOL m, BOOL i, LPCSTR sz)
{
    char a_c[MAX_PATH];
    REAL("kernel32.dll", "CreateEventA", HANDLE, WINAPI, (LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCSTR));
    return pfn(a, m, i, fn_szOwn(a_c, sz));
}

static HANDLE WINAPI fn_OpenEvent(DWORD a, BOOL b, LPCSTR sz)
{
    char a_c[MAX_PATH];
    REAL("kernel32.dll", "OpenEventA", HANDLE, WINAPI, (DWORD, BOOL, LPCSTR));
    return pfn(a, b, fn_szOwn(a_c, sz));
}

/* ---- network: each instance has an address of its own on the loopback; a broadcast reaches them all ---- */

#if _MSC_VER < 1300
static clock_t (__cdecl *gs_pfnClock)(void);

static clock_t __cdecl fn_clock(void)
{
    return REGRESS_fn_bActive() ? (clock_t)REGRESS_fn_ulClock(0) : gs_pfnClock();
}
#endif

static int WINAPI fn_WSAIoctl(SOCKET s, DWORD c, LPVOID in, DWORD n, LPVOID out, DWORD m, LPDWORD p_ul, LPWSAOVERLAPPED o,
                              LPWSAOVERLAPPED_COMPLETION_ROUTINE f)
{
    INTERFACE_INFO *p_st = (INTERFACE_INFO *)out;
    int i, iNb;
    REAL("ws2_32.dll", "WSAIoctl", int, WSAAPI, (SOCKET, DWORD, LPVOID, DWORD, LPVOID, DWORD, LPDWORD, LPWSAOVERLAPPED, LPWSAOVERLAPPED_COMPLETION_ROUTINE));

    if (!REGRESS_fn_bActive() || REGRESS_fn_ulNetAddress() == 0 || c != SIO_GET_INTERFACE_LIST)
        return pfn(s, c, in, n, out, m, p_ul, o, f);
    iNb = getenv("RM_REGRESS_NETWORKS") != NULL ? 2 : 1; /* the second: the same address + 100 */
    memset(p_st, 0, iNb * sizeof(*p_st));
    for (i = 0; i < iNb; i++)
    {
        p_st[i].iiFlags = IFF_UP;
        p_st[i].iiAddress.AddressIn.sin_family = p_st[i].iiNetmask.AddressIn.sin_family = AF_INET;
        p_st[i].iiAddress.AddressIn.sin_addr.s_addr = REGRESS_fn_ulNetAddress() + (i * 100UL << 24);
        p_st[i].iiNetmask.AddressIn.sin_addr.s_addr = 0x000000FF;
    }
    *p_ul = iNb * sizeof(*p_st);
    WSASetLastError(0);
    return 0;
}

/* what the end of the process does to its connections: the other side gets a reset */
void REGRESS_fn_vResetSockets(void)
{
    struct linger stLinger = { 1, 0 };
    unsigned long i;
    int iType, iSize;

    for (i = 4; i < 0x10000; i += 4)
    {
        iSize = sizeof(iType);
        if (getsockopt((SOCKET)i, SOL_SOCKET, SO_TYPE, (char *)&iType, &iSize) != 0)
            continue;
        setsockopt((SOCKET)i, SOL_SOCKET, SO_LINGER, (const char *)&stLinger, sizeof(stLinger));
        closesocket((SOCKET)i);
    }
    Sleep(50); /* until it has arrived */
}

static void fn_vPacket(const char *szWhat, const struct sockaddr *p_stAddress, const char *p_c, int n)
{
    static FILE *s_p_stFile;
    static unsigned long s_ulFlushed;
    const struct sockaddr_in *p_st = (const struct sockaddr_in *)p_stAddress;
    const char *sz = getenv("RM_REGRESS_PACKETS");
    int i, iError = WSAGetLastError();

    if (sz == NULL || !REGRESS_fn_bActive() || (s_p_stFile == NULL && (s_p_stFile = fopen(sz, "wt")) == NULL))
        return;
    fprintf(s_p_stFile, "%u %s ", REGRESS_fn_ulFrame(), szWhat);
    if (p_st != NULL)
        fprintf(s_p_stFile, "%d.%d.%d.%d:%d", p_st->sin_addr.s_net, p_st->sin_addr.s_host, p_st->sin_addr.s_lh, p_st->sin_addr.s_impno,
                ((unsigned char *)&p_st->sin_port)[0] << 8 | ((unsigned char *)&p_st->sin_port)[1]);
    else
        fprintf(s_p_stFile, "-");
    fprintf(s_p_stFile, n < 0 ? " error %d" : " ", iError);
    for (i = 0; i < n; i++)
        fprintf(s_p_stFile, "%02x", (unsigned char)p_c[i]);
    fprintf(s_p_stFile, "\n");
    if (REGRESS_fn_ulFrame() / 64 != s_ulFlushed)
    {
        s_ulFlushed = REGRESS_fn_ulFrame() / 64;
        fflush(s_p_stFile);
    }
    WSASetLastError(iError);
}

static int (WINAPI *gs_pfnSendTo)(SOCKET, const char *, int, int, const struct sockaddr *, int);
static int (WINAPI *gs_pfnRecvFrom)(SOCKET, char *, int, int, struct sockaddr *, int *);
static int (WINAPI *gs_pfnSend)(SOCKET, const char *, int, int);
static int (WINAPI *gs_pfnRecv)(SOCKET, char *, int, int);
static int (WINAPI *gs_pfnConnect)(SOCKET, const struct sockaddr *, int);

static int WINAPI fn_SendTo(SOCKET s, const char *p, int n, int f, const struct sockaddr *a, int l)
{
    int r = gs_pfnSendTo(s, p, n, f, a, l);

    fn_vPacket("sendto", a, p, r);
    return r;
}

static int WINAPI fn_RecvFrom(SOCKET s, char *p, int n, int f, struct sockaddr *a, int *l)
{
    int r;

    do
    {
        r = gs_pfnRecvFrom(s, p, n, f, a, l);
        if (r >= 0 && a != NULL && !REGRESS_fn_bOtherGroup(((const struct sockaddr_in *)a)->sin_addr.s_addr) && REGRESS_fn_bLine())
            REGRESS_fn_vPutPacket((unsigned long)s, p, r, a, *l);
    }
    while (r >= 0 && a != NULL && (REGRESS_fn_bLine() || REGRESS_fn_bOtherGroup(((const struct sockaddr_in *)a)->sin_addr.s_addr)));
    if (r < 0 && a != NULL && REGRESS_fn_bLine() && (r = REGRESS_fn_iGetPacket((unsigned long)s, p, n, a)) < 0)
        WSASetLastError(WSAEWOULDBLOCK);
    if (r >= 0 || WSAGetLastError() != WSAEWOULDBLOCK)
        fn_vPacket("recvfrom", r >= 0 ? a : NULL, p, r);
    return r;
}

static int WINAPI fn_Send(SOCKET s, const char *p, int n, int f)
{
    int r = gs_pfnSend(s, p, n, f);

    fn_vPacket("send", NULL, p, r);
    return r;
}

static int WINAPI fn_Recv(SOCKET s, char *p, int n, int f)
{
    int r;

    if (REGRESS_fn_bLineCut())
    {
        WSASetLastError(WSAEWOULDBLOCK);
        return -1;
    }
    r = gs_pfnRecv(s, p, n, f);

    if (r >= 0 || WSAGetLastError() != WSAEWOULDBLOCK)
        fn_vPacket("recv", NULL, p, r);
    return r;
}

static int WINAPI fn_Connect(SOCKET s, const struct sockaddr *a, int l)
{
    int r = gs_pfnConnect(s, a, l);

    fn_vPacket("connect", a, NULL, r);
    return r;
}

/* the game asks for the address of the computer's own name */
static struct hostent *(WINAPI *gs_pfnGetHostByName)(const char *);

static struct hostent *WINAPI fn_GetHostByName(const char *sz)
{
    struct hostent *p_st = gs_pfnGetHostByName(sz);

    if (p_st != NULL && REGRESS_fn_bActive() && REGRESS_fn_ulNetAddress() != 0)
    {
        *(DWORD *)p_st->h_addr_list[0] = REGRESS_fn_ulNetAddress();
        p_st->h_addr_list[1] = NULL;
    }
    return p_st;
}

/* ---- import table ---- */

static const struct { const char *szName; void *pfn; void *d_pfnReal; } gs_a_stHook[] =
{
    {"GetWindowsDirectoryA", (void *)fn_GetWindowsDirectory, NULL},
    {"GetDriveTypeA", (void *)fn_GetDriveType, NULL},
    {"GetVolumeInformationA", (void *)fn_GetVolumeInformation, NULL},
#if _MSC_VER < 1300
    {"GetTickCount", (void *)fn_GetTickCount, NULL},
    {"timeGetTime", (void *)fn_timeGetTime, NULL},
    {"QueryPerformanceFrequency", (void *)fn_QueryPerformanceFrequency, NULL},
    {"QueryPerformanceCounter", (void *)fn_QueryPerformanceCounter, NULL},
    {"GetLocalTime", (void *)fn_GetLocalTime, NULL},
    {"CreateThread", (void *)fn_CreateThread, NULL},
    {"rand", (void *)fn_rand, &gs_pfnRand},
    {"clock", (void *)fn_clock, &gs_pfnClock},
    {"DirectInput8Create", (void *)fn_DirectInput8Create, NULL},
    {"Direct3DCreate8", (void *)fn_Direct3DCreate8, NULL},
#endif
    {"ClipCursor", (void *)fn_ClipCursor, NULL},
    {"GetClipCursor", (void *)fn_GetClipCursor, NULL},
    {"GetCursorPos", (void *)fn_GetCursorPos, NULL},
    {"SetCursorPos", (void *)fn_SetCursorPos, NULL},
    {"GetAsyncKeyState", (void *)fn_GetAsyncKeyState, NULL},
    {"CreateWindowExA", (void *)fn_CreateWindowEx, NULL},
    {"ShowWindow", (void *)fn_ShowWindow, NULL},
    {"SetWindowPos", (void *)fn_SetWindowPos, NULL},
    {"MoveWindow", (void *)fn_MoveWindow, NULL},
    {"SetFocus", (void *)fn_SetFocus, NULL},
    {"GetFocus", (void *)fn_GetFocus, NULL},
    {"SetForegroundWindow", (void *)fn_SetForegroundWindow, NULL},
    {"MessageBoxA", (void *)fn_MessageBox, NULL},
    {"SystemParametersInfoA", (void *)fn_SystemParametersInfo, NULL},
    {"CreateMutexA", (void *)fn_CreateMutex, NULL},
    {"CreateSemaphoreA", (void *)fn_CreateSemaphore, NULL},
    {"CreateEventA", (void *)fn_CreateEvent, NULL},
    {"OpenEventA", (void *)fn_OpenEvent, NULL},
    {"time", (void *)fn_time, &gs_pfnTime},
    {"_time64", (void *)fn_time, &gs_pfnTime},
    {"WSAIoctl", (void *)fn_WSAIoctl, NULL},
};

/* the socket functions are imported by number */
static const struct { DWORD ulOrdinal; void *pfn; void *d_pfnReal; } gs_a_stSocket[] =
{
    {4, (void *)fn_Connect, &gs_pfnConnect},
    {16, (void *)fn_Recv, &gs_pfnRecv},
    {17, (void *)fn_RecvFrom, &gs_pfnRecvFrom},
    {19, (void *)fn_Send, &gs_pfnSend},
    {20, (void *)fn_SendTo, &gs_pfnSendTo},
    {52, (void *)fn_GetHostByName, &gs_pfnGetHostByName},
};

static int __cdecl fn_iHookImports(void)
{
    char *p_cBase = (char *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *p_stNt = (IMAGE_NT_HEADERS *)(p_cBase + ((IMAGE_DOS_HEADER *)p_cBase)->e_lfanew);
    IMAGE_IMPORT_DESCRIPTOR *p_stDll = (IMAGE_IMPORT_DESCRIPTOR *)(p_cBase
        + p_stNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    int i, n;

    for (; p_stDll->Name != 0; p_stDll++)
    {
        IMAGE_THUNK_DATA *p_stName = (IMAGE_THUNK_DATA *)(p_cBase + p_stDll->OriginalFirstThunk);
        void **d_pfn = (void **)(p_cBase + p_stDll->FirstThunk);

        for (i = 0; p_stName[i].u1.Ordinal != 0; i++)
        {
            if (p_stName[i].u1.Ordinal & IMAGE_ORDINAL_FLAG && lstrcmpiA(p_cBase + p_stDll->Name, "ws2_32.dll") == 0)
                for (n = 0; n < sizeof(gs_a_stSocket) / sizeof(gs_a_stSocket[0]); n++)
                    if (gs_a_stSocket[n].ulOrdinal == (p_stName[i].u1.Ordinal & 0xFFFF))
                    {
                        *(void **)gs_a_stSocket[n].d_pfnReal = d_pfn[i];
                        fn_vPut(d_pfn, i, gs_a_stSocket[n].pfn);
                    }
            if (p_stName[i].u1.Ordinal & IMAGE_ORDINAL_FLAG)
                continue;
            for (n = 0; n < sizeof(gs_a_stHook) / sizeof(gs_a_stHook[0]); n++)
                if (strcmp(gs_a_stHook[n].szName, p_cBase + p_stName[i].u1.Ordinal + 2) == 0)
                {
                    if (gs_a_stHook[n].d_pfnReal != NULL)
                        *(void **)gs_a_stHook[n].d_pfnReal = d_pfn[i];
                    fn_vPut(d_pfn, i, gs_a_stHook[n].pfn);
                }
        }
    }
    return 0;
}

/* the C runtime calls this before the constructors of the game */
#if _MSC_VER < 1300
#pragma data_seg(".CRT$XIY")
int (__cdecl *REGRESS_g_pfnHookImports)(void) = fn_iHookImports;
#pragma data_seg()
#else
#pragma section(".CRT$XIY", long, read)
__declspec(allocate(".CRT$XIY")) int (__cdecl *REGRESS_g_pfnHookImports)(void) = fn_iHookImports;
#endif
