/* SND/sndlog.h -- C functions of SND/sndlog.cpp for other files. */
#ifndef SND_SNDLOG_H
#define SND_SNDLOG_H

#ifdef __cplusplus
extern "C" {
#endif

void SND_fn_vWriteErrorInLog(char *szMessage, const char *szFile, int iLine);

#ifdef __cplusplus
}
#endif

#endif
