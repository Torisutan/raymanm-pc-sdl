#ifndef FIL_SPECIF_PC_CONCATFILE_H
#define FIL_SPECIF_PC_CONCATFILE_H

#include <stdio.h>

struct FIL_tdstFileInConcatFile_;

int fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

unsigned int FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#endif
