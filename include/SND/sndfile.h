#ifndef _SNDFILE_H_
#define _SNDFILE_H_

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	unsigned char day;
	unsigned char	month;
	unsigned char	year;
}tdstDate;

typedef struct {
	unsigned char hour;
	unsigned char	minute;
	unsigned char	second;
}tdstTime;

SndBool		SND_fn_bLoadDataInMem(void* adr,unsigned long ulNbBytes,char* czFileName,unsigned long ulOffset);
SndBool		SND_fn_bLoadDataInMemAndSwap(void* adr,unsigned long ulNbBytes,char* czFileName,unsigned long ulOffset,SndBool bSwap);
SndBool		SND_fn_bGetCurrentDirectory(char* czDir,int iMaxChar);

#ifdef __cplusplus
}
#endif

#endif
