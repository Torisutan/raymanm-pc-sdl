/* NET/netonline.h -- C functions of NET/netonline.cpp for other files. */
#ifndef NET_NETONLINE_H
#define NET_NETONLINE_H

#ifdef __cplusplus
extern "C" {
#endif

void FUN_0049EE80(char *szAddress, unsigned long ulPort, char *szName, char *szPassword);
void FUN_0049EEC0(void);
long FUN_0049EEE0(long *p_lType, long *p_lValue, const char **p_szText);
long FUN_0049EF90(void);
void FUN_0049EFB0(long lSession, char *szName, long *p_lId);

#ifdef __cplusplus
}
#endif

#endif
