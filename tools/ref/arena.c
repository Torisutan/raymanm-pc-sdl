/* Test only: the harness as dinput8.dll beside the original program of Rayman Arena, which loads it as one of its own
 * libraries. Before anything of the program runs its import table gets the functions of hook.c; the file stays as it is. */
#include <windows.h>
#include <stdio.h>

extern int (__cdecl *REGRESS_g_pfnHookImports)(void);
extern void ARENA_fn_vStart(void); /* hook.c, by arena.py */

void *g_pfnSoundRandom = (void *)0x004A9F00;

HRESULT WINAPI ARENA_fn_hDirectInput8Create(HINSTANCE h, DWORD v, const void *g, void **pp, void *u)
{
    char szPath[MAX_PATH];
    HRESULT (WINAPI *pfn)(HINSTANCE, DWORD, const void *, void **, void *);

    GetSystemDirectoryA(szPath, sizeof(szPath) - 12);
    strcat(szPath, "\\dinput8.dll");
    pfn = (HRESULT (WINAPI *)(HINSTANCE, DWORD, const void *, void **, void *))GetProcAddress(LoadLibraryA(szPath), "DirectInput8Create");
    return pfn(h, v, g, pp, u);
}

/* Direct3D sets the FPU of the calling thread to single precision unless it gets D3DCREATE_FPU_PRESERVE. In Rayman Arena
 * that is the thread of the engine, in Rayman M it is not, and the port computes as Rayman M does. With the flag this
 * program does so too, and every difference that is left comes from the code. */
static void fn_vKeepPrecision(void)
{
    static unsigned char *const a_p_ucFlags[] = { (unsigned char *)0x0040D5CF, (unsigned char *)0x0040D5F3, (unsigned char *)0x0040D60E };
    DWORD ulOld;
    int   i;

    for (i = 0; i < 3; i++) /* push D3DCREATE_... */
    {
        VirtualProtect(a_p_ucFlags[i], 2, PAGE_EXECUTE_READWRITE, &ulOld);
        a_p_ucFlags[i][1] |= 2;
        VirtualProtect(a_p_ucFlags[i], 2, ulOld, &ulOld);
    }
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD ulReason, LPVOID p)
{
    if (ulReason == DLL_PROCESS_ATTACH)
    {
        fn_vKeepPrecision();
        ARENA_fn_vStart();
        REGRESS_g_pfnHookImports();
    }
    return TRUE;
}
