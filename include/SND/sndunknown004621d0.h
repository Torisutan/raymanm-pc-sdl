/* SND/sndunknown004621d0.h -- C functions of SND/sndunknown004621d0.cpp for other files. */
#ifndef SND_SNDUNKNOWN004621D0_H
#define SND_SNDUNKNOWN004621D0_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir);
SndBool SND_CALL SND_fn_bResolveFileName(const char *szName, char *szPath);
void SND_CALL SND_fn_vPurgeDataDirectory(void);

#ifdef __cplusplus
}
#endif

#endif
