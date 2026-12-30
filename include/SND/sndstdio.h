/* SND/sndstdio.h -- the files of the sound library: loose ones and, in Rayman Arena, those in Sound.cnt. */
#ifndef SND_SNDSTDIO_H
#define SND_SNDSTDIO_H

#include <stdio.h>
#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tdstStdFile_
{
    FILE         *p_stFile;
    SndBool       bInConcatFile;
    SndBool       bEnd;
    long          lOffset;
    long          lLength;
    unsigned long ulXorCode;
} tdstStdFile;

void SND_fn_vOpenConcatFile(char *czName);
void SND_fn_vCloseConcatFile(void);
SndBool SND_fn_bIsFileExist(const char *czName);

SndBool SND_fn_bOpenStdFile(tdstStdFile *p_stFile, const char *czName, const char *czMode);
int SND_fn_iCloseStdFile(tdstStdFile *p_stFile);
int SND_fn_iSeekStdFile(tdstStdFile *p_stFile, long lOffset, int iFrom);
int SND_fn_iTellStdFile(tdstStdFile *p_stFile);
unsigned int SND_fn_uiReadStdFile(void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile);
unsigned int SND_fn_uiWriteStdFile(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile);
int SND_fn_iIsEndOfStdFile(tdstStdFile *p_stFile);

#ifdef __cplusplus
}
#endif

#endif
