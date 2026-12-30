/* NET/netgamehostapi.hpp -- functions of NET/netgamehostapi.cpp for other files. */
#ifndef NET_NETGAMEHOSTAPI_HPP
#define NET_NETGAMEHOSTAPI_HPP

void NET_fn_vModuleArenaRefused(unsigned char ucReason, const char *szReason);
void NET_fn_vModuleArenaLost(void);
void NET_fn_vModuleExpectPlayer(const char *szName);
void NET_fn_vModuleSetMaster(const char *szMaster);

#endif
