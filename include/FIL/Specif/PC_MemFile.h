#ifndef __PC_MEMFILE_H__
#define __PC_MEMFILE_H__

#include <stddef.h>

typedef struct FIL_tdstMemFile_
{
    char  bInMemory;
    void *p_vCurrent;
    char *p_cStart;
} FIL_tdstMemFile;

void FIL_fn_vOpenMemFile(FIL_tdstMemFile *p_stFile, char *p_cNameOrData, char *szMode, char bInMemory);
void FIL_fn_vCloseMemFile(FIL_tdstMemFile *p_stFile);
size_t FIL_fn_ulReadMemFile(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile);
size_t FIL_fn_ulWriteMemFile(void *p_vBuffer, size_t ulSize, size_t ulCount, FIL_tdstMemFile *p_stFile);
void FIL_fn_vSeekMemFile(FIL_tdstMemFile *p_stFile, long lOffset);

#endif
