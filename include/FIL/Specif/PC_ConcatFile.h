#ifndef FIL_SPECIF_PC_CONCATFILE_H
#define FIL_SPECIF_PC_CONCATFILE_H

#include <stdio.h>

struct FIL_tdstFileInConcatFile_;

long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned long __cdecl FUN_0044AB00(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#endif
