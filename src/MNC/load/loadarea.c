#include "cpa_std.h"
#include "HMU.h"
#include <stdio.h>
#include <string.h>
#include "ERM/CpaError.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/GameITF.h"
#include "MNC/load/loadarea.h"

/* 0x00452DA0 */
void* MNC_fn_pvDefaultAllocator(unsigned int u32Unused, unsigned int u32Size)
{
    return HMU_fn_p_vMalloc(u32Size, 1);
}

/* 0x00452DB0 */
void MNC_fn_vDefaultDeallocator(unsigned int u32Unused, void* pvPointer)
{
    HMU_fn_vFree(&pvPointer, 1);
}

typedef struct MNC_tdstOldLink_
{
    unsigned long *pPtrAddress;
    unsigned long ulPtrOldValue;
} MNC_tdstOldLink;

typedef struct MNC_tdstOldLinks_
{
    MNC_tdstOldLink *pstOldLinks;
    unsigned long u32NbLinks;
} MNC_tdstOldLinks;

MNC_tdstOldLinks g_a_stOldLinkPointers[100];
char *g_a_pcAreaBasePointers[100];
char *g_a_pcEndOfArea[100];

typedef struct MNC_tdstPointer_
{
    unsigned long u32AreaId;
    unsigned long u32Offset;
} MNC_tdstPointer;

typedef struct tdstLink_
{
    unsigned long u32AreaOffset;
    unsigned long u32AreaId;
    unsigned long u32CMBOffset;
    unsigned long u32CMBAreaId;
} tdstLink;

extern void FUN_00539470(char *_pcBuffer, unsigned long _u32Size);

unsigned long DAT_0073F090 = 0;                              /* 0x0073F090 */

/* 0x00539470 */
void FUN_00539470(char *_pcBuffer, unsigned long _u32Size)
{
    unsigned long u32Checksum;
    unsigned long *pu32Buffer;
    unsigned long i;

    u32Checksum = 0;
    for (i = 0, pu32Buffer = (unsigned long *)_pcBuffer; i < (_u32Size >> 2); i++)
        u32Checksum += *pu32Buffer++;
    for (i = 0; i < (_u32Size & 3); i++)
        u32Checksum += ((unsigned char *)pu32Buffer)[i];
    DAT_0073F090 = u32Checksum;
}

/* 0x005394B0 */
char *MNC_fn_pcLoadArea(char *_szAreaName, long _u32AreaId)
{
    MNC_tdstOldLink *pstOldLinkPointers;
    tdstLink *pstLinksTable;
    MNC_tdstPointer *pstPtrTable;
    unsigned long i;
    unsigned long *pu32Adr;
    unsigned long u32AreaSize;
    unsigned long u32FileSize;
    FILE *p_stFile;
    unsigned long u32NbPointers;
    char *pcPtrFile;
    unsigned long u32NbLinks;
    char szFilename[256];

    g_a_pcEndOfArea[_u32AreaId] = NULL;

    strcpy(szFilename, _szAreaName);
    strcat(szFilename, ".lvl");
    p_stFile = FIL_fn_p_stOpenFile(szFilename, "rb");
    if (p_stFile == NULL)
        fn_vFileNotFound(szFilename);

    u32FileSize = FIL_fn_ulGetFileSize(szFilename);
    if (u32FileSize <= 4)
    {
        fclose(p_stFile);
        return NULL;
    }

    if (fread(&u32NbLinks, 1, 4, p_stFile) != 4)
        return NULL;

    u32AreaSize = u32FileSize - 4;

    HMU_fn_vSetMemoriesInBinaryMode();
    g_a_pcAreaBasePointers[_u32AreaId] = (char *)HMU_fn_p_vMalloc(u32AreaSize, 0);
    g_a_pcEndOfArea[_u32AreaId] = g_a_pcAreaBasePointers[_u32AreaId] + u32AreaSize;

    if (u32NbLinks == 0)
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
    else
        g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = (MNC_tdstOldLink *)HMU_fn_p_vMalloc(u32NbLinks * sizeof(MNC_tdstOldLink), 0);
    g_a_stOldLinkPointers[_u32AreaId].u32NbLinks = u32NbLinks;

    if (fread(g_a_pcAreaBasePointers[_u32AreaId], 1, u32AreaSize, p_stFile) != u32AreaSize)
        return NULL;
    fclose(p_stFile);

    FUN_00539470(g_a_pcAreaBasePointers[_u32AreaId], u32AreaSize);

    strcpy(szFilename, _szAreaName);
    strcat(szFilename, ".ptr");
    p_stFile = FIL_fn_p_stOpenFile(szFilename, "rb");
    if (p_stFile == NULL)
        fn_vFileNotFound(szFilename);

    u32FileSize = FIL_fn_ulGetFileSize(szFilename);
    pcPtrFile = (char *)HMU_fn_p_vMalloc(u32FileSize, 0);
    if (fread(pcPtrFile, 1, u32FileSize, p_stFile) != u32FileSize)
        return NULL;
    fclose(p_stFile);

    u32NbPointers = *(unsigned long *)pcPtrFile;
    pstPtrTable = (MNC_tdstPointer *)(pcPtrFile + 4);
    pstLinksTable = (tdstLink *)(pcPtrFile + 4 + u32NbPointers * sizeof(MNC_tdstPointer));
    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;

    for (i = 0; i < u32NbPointers; i++)
    {
        pu32Adr = (unsigned long *)(g_a_pcAreaBasePointers[_u32AreaId] + pstPtrTable[i].u32Offset);
        *pu32Adr += (unsigned long)g_a_pcAreaBasePointers[pstPtrTable[i].u32AreaId];
    }

    for (i = 0; i < u32NbLinks; i++)
    {
        pu32Adr = (unsigned long *)(g_a_pcAreaBasePointers[pstLinksTable[i].u32AreaId] + pstLinksTable[i].u32AreaOffset);
        pstOldLinkPointers->pPtrAddress = pu32Adr;
        pstOldLinkPointers->ulPtrOldValue = *pu32Adr;
        pstOldLinkPointers++;
        *pu32Adr = (unsigned long)(g_a_pcAreaBasePointers[pstLinksTable[i].u32CMBAreaId] + pstLinksTable[i].u32CMBOffset);
    }

    HMU_fn_vFree(&pcPtrFile, 0);

    return g_a_pcAreaBasePointers[_u32AreaId];
}

/* 0x00539830 */
void MNC_fn_pcUnLoadArea(long _lAreaId)
{
    MNC_tdstOldLink *pstOldLinkPointers;
    unsigned long u32NbLinks;
    unsigned long i;

    pstOldLinkPointers = g_a_stOldLinkPointers[_lAreaId].pstOldLinks;
    u32NbLinks = g_a_stOldLinkPointers[_lAreaId].u32NbLinks;
    for (i = 0; i < u32NbLinks; i++)
    {
        *pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->ulPtrOldValue;
        pstOldLinkPointers++;
    }
    HMU_fn_vSetMemoriesInBinaryMode();
    HMU_fn_vFree(&g_a_pcAreaBasePointers[_lAreaId], 0);
    if (g_a_stOldLinkPointers[_lAreaId].pstOldLinks != NULL)
        HMU_fn_vFree(&g_a_stOldLinkPointers[_lAreaId].pstOldLinks, 0);
    g_a_pcAreaBasePointers[_lAreaId] = NULL;
    g_a_stOldLinkPointers[_lAreaId].pstOldLinks = NULL;
}
