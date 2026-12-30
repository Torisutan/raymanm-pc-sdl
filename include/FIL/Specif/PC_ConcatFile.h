#ifndef FIL_SPECIF_PC_CONCATFILE_H
#define FIL_SPECIF_PC_CONCATFILE_H

#include <stdio.h>

struct FIL_tdstFileInConcatFile_;

long fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned long FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#endif
