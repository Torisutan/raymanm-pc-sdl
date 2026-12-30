/* NET/netgameshareapi.hpp -- functions of NET/netgameshareapi.cpp for other files. */
#ifndef NET_NETGAMESHAREAPI_HPP
#define NET_NETGAMESHAREAPI_HPP

int NET_fn_iShareInit(const char *szName, int iUnknown98);
int NET_fn_iShareGetGame(char *p_cAddress, char *p_cUnknown1, int *p_iUnknown2, char *p_cUnknown3, int *p_iUnknown4, char *p_cUnknown5);

#endif
