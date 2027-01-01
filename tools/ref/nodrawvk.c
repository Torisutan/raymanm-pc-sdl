/* nodrawvk.c -- what nodraw.c does, for a program that has SDL inside: a Vulkan library in front of the system's, without draw calls.
 * SDL_VULKAN_LIBRARY names it. No pictures (regress.py --shots) with it; the game is the same. */
#include <dlfcn.h>
#include <string.h>

typedef void (*tdpfnVoid)(void);
typedef tdpfnVoid (*tdpfnGetProc)(void *, const char *);

static tdpfnGetProc s_pfnDevice;

static void fn_vDrawIndexed(void *p_vCommands, unsigned int ulNbIndices, unsigned int ulNbInstances, unsigned int ulIndex, int lVertex,
                            unsigned int ulInstance)
{
}

static tdpfnVoid fn_pfnGetDeviceProc(void *p_vDevice, const char *szName)
{
    return strcmp(szName, "vkCmdDrawIndexed") ? s_pfnDevice(p_vDevice, szName) : (tdpfnVoid)fn_vDrawIndexed;
}

tdpfnVoid vkGetInstanceProcAddr(void *p_vInstance, const char *szName)
{
    static tdpfnGetProc s_pfnInstance;
    tdpfnVoid pfn;

    if (s_pfnInstance == NULL)
        *(void **)&s_pfnInstance = dlsym(dlopen("libvulkan.so.1", RTLD_NOW), "vkGetInstanceProcAddr");
    pfn = s_pfnInstance(p_vInstance, szName);
    if (pfn == NULL || strcmp(szName, "vkGetDeviceProcAddr"))
        return pfn;
    s_pfnDevice = (tdpfnGetProc)pfn;
    return (tdpfnVoid)fn_pfnGetDeviceProc;
}
