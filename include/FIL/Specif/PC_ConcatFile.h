#ifndef FIL_SPECIF_PC_CONCATFILE_H
#define FIL_SPECIF_PC_CONCATFILE_H

#include <stdio.h>

struct FIL_tdstFileInConcatFile_;

long fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned long FUN_0044AB00(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#endif
