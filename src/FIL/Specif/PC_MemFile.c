#include <string.h>
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>

/* 0x0044DAD0 */
void FIL_fn_vOpenMemFile(FIL_tdstMemFile *p_stFile, char *p_cNameOrData, char *szMode, char bInMemory)
{
    if (!bInMemory)
    {
        p_stFile->bInMemory = 0;
        p_stFile->p_vCurrent = FIL_fn_p_stOpenFile(p_cNameOrData, szMode);
        p_stFile->p_cStart = NULL;
    }
    else
    {
        p_stFile->bInMemory = 1;
        p_stFile->p_vCurrent = p_cNameOrData;
        p_stFile->p_cStart = p_cNameOrData;
    }
}

/* 0x0044DB10 */
void FIL_fn_vCloseMemFile(FIL_tdstMemFile *p_stFile)
{
    if (!p_stFile->bInMemory)
        fclose((FILE *)p_stFile->p_vCurrent);
}

/* 0x0044DB30 */
size_t FIL_fn_ulReadMemFile(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile)
{
    size_t ulLength;

    if (!p_stFile->bInMemory)
        return fread(p_vBuffer, ulSize, ulCount, (FILE *)p_stFile->p_vCurrent);
    ulLength = ulSize * ulCount;
    memcpy(p_vBuffer, p_stFile->p_vCurrent, ulLength);
    p_stFile->p_vCurrent = (char *)p_stFile->p_vCurrent + ulLength;
    return ulLength;
}

/* 0x0044DB80 */
size_t FIL_fn_ulWriteMemFile(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile)
{
    size_t ulLength;

    if (!p_stFile->bInMemory)
        return fwrite(p_vBuffer, ulSize, ulCount, (FILE *)p_stFile->p_vCurrent);
    ulLength = ulSize * ulCount;
    memcpy(p_stFile->p_vCurrent, p_vBuffer, ulLength);
    p_stFile->p_vCurrent = (char *)p_stFile->p_vCurrent + ulLength;
    return ulLength;
}

/* 0x0044DBD0 */
void FIL_fn_vSeekMemFile(FIL_tdstMemFile *p_stFile, long lOffset)
{
    if (!p_stFile->bInMemory)
        fseek((FILE *)p_stFile->p_vCurrent, lOffset, SEEK_SET);
    else
        p_stFile->p_vCurrent = p_stFile->p_cStart + lOffset;
}
