#include "SND/sndcdatadirectories.hpp"
#include "SND/snddirectory.h"

using namespace usnd;

static CDataDirectories gs_oDataDirectories;

/* 0x004622A0 */
extern "C" SndBool SND_fn_bAddDataDirectory(const char *czDir)
{
    SndBool bResult = 0;

    if (gs_oDataDirectories.f_bAddDirectory(czDir))
        bResult = 1;
    return bResult;
}

/* 0x004623C0 */
extern "C" SndBool SND_fn_bRemoveDataDirectory(const char *czDir)
{
    SndBool bResult = 0;

    if (gs_oDataDirectories.f_bRemoveDirectory(czDir))
        bResult = 1;
    return bResult;
}

/* 0x004624E0 */
extern "C" SndBool SND_fn_bResolveFileName(const char *szName, char *szPath)
{
    SndBool bResult = 0;

    if (gs_oDataDirectories.f_bResolveFileName(szPath, szName))
        bResult = 1;
    return bResult;
}

/* 0x00462800 */
extern "C" SndBool SND_fn_vResolveFileName(char *RelativeName, char *AbsoluteName)
{
    return SND_fn_bResolveFileName(RelativeName, AbsoluteName);
}

/* 0x00462810 */
extern "C" void SND_fn_vPurgeDataDirectory(void)
{
    char szDirectory[0x100];

    gs_oDataDirectories.f_vClear();
    if (SND_fn_bGetCurrentDirectory(szDirectory, sizeof(szDirectory)))
        gs_oDataDirectories.f_bAddDirectory(szDirectory);
}

/* 0x00462850 */
extern "C" SndBool SND_fn_bGetOneDataDirectory(int id, char *czDir, int iMaxChar)
{
    return 0;
}

/* 0x00462860 */
extern "C" int SND_fn_iGetNumberOfDataDirectory(void)
{
    return gs_oDataDirectories.m_oDirectories.size();
}

/* 0x00462880 */
extern "C" int SND_fn_iGetIdDataDirectory(const char *szDir)
{
    return -1;
}

/* 0x00462890 */
extern "C" SndBool SND_fn_bIsDataDirectory(const char *szDir)
{
    SndBool bResult = 0;

    if (gs_oDataDirectories.f_bIsDirectoryKnown(szDir))
        bResult = 1;
    return bResult;
}

extern "C" SndBool SND_fn_bSetCurrentDirectory(char *czDir)
{
    return 0;
}

extern "C" void SND_fn_vSetSoftDirectory(char *czDir)
{
}

extern "C" char * SND_fn_szGetSoftDirectory(void)
{
    return 0;
}

extern "C" tdhSndFile SND_fn_hOpenFileReadSnd(char *czFileName)
{
    return 0;
}

extern "C" unsigned long SND_fn_dwReadFileSnd(tdhSndFile hSndFile, unsigned long dwNbBytes, void *ptr)
{
    return 0;
}

extern "C" unsigned long SND_fn_dwSeekFileSnd(tdhSndFile hSndFile, unsigned long dwOffset, unsigned long dwOrigin)
{
    return 0;
}

extern "C" void SND_fn_vCloseFileSnd(tdhSndFile hSndFile)
{
}

extern "C" unsigned long SND_fn_dwFileSndLength(tdhSndFile hSndFile)
{
    return 0;
}

extern "C" unsigned long SND_fn_dwWriteFileSnd(tdhSndFile hSndFile, unsigned long dwNbBytes, void *ptr)
{
    return 0;
}
