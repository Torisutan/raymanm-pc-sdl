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

SndBool FUN_00485450(tdstStdFile *p_stFile, const char *czName, const char *czMode);
int FUN_00485460(tdstStdFile *p_stFile);
int FUN_00485470(tdstStdFile *p_stFile, long lOffset, int iFrom);
int FUN_00485490(tdstStdFile *p_stFile);
unsigned int FUN_004854A0(void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile);
unsigned int FUN_004854B0(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile);
int FUN_004854C0(tdstStdFile *p_stFile);

#ifdef __cplusplus
}
#endif

#endif
