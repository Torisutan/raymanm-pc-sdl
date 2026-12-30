/* NET/netonline.h -- C functions of NET/netonline.cpp for other files. */
#ifndef NET_NETONLINE_H
#define NET_NETONLINE_H

#ifdef __cplusplus
extern "C" {
#endif

void NET_fn_vConnectOnline(char *szAddress, unsigned long ulPort, char *szName, char *szPassword);
void NET_fn_vDisconnectOnline(void);
long NET_fn_lGetEvent(long *p_lType, long *p_lValue, const char **p_szText);
long NET_fn_lGetNumberOfOnlineSessions(void);
void NET_fn_vGetOnlineSession(long lSession, char *szName, long *p_lId);

#ifdef __cplusplus
}
#endif

#endif
