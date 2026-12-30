/* NET/netmenu.h -- C functions of NET/netmenu.cpp for other files. */
#ifndef NET_NETMENU_H
#define NET_NETMENU_H

#ifdef __cplusplus
extern "C" {
#endif

void NET_fn_vInitLauncher(void);
void NET_fn_vStartLaunchedGame(void);
void NET_fn_vStopLaunchedGame(void);
long NET_fn_lIsGameLaunched(void);
void NET_fn_vWaitForLauncher(void);

#ifdef __cplusplus
}
#endif

#endif
