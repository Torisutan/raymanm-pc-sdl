/* SND/snddirectory.h -- C functions of SND/snddirectory.cpp for other files. */
#ifndef SND_SNDDIRECTORY_H
#define SND_SNDDIRECTORY_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

SndBool SND_fn_bAddDataDirectory(const char *czDir);
SndBool SND_fn_bResolveFileName(const char *szName, char *szPath);
void SND_fn_vPurgeDataDirectory(void);

#ifdef __cplusplus
}
#endif

#endif
