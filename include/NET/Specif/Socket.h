/* NET/Specif/Socket.h -- the system's sockets: its headers, and what differs between Windows and the others */
#ifndef NET_SPECIF_SOCKET_H
#define NET_SPECIF_SOCKET_H

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET NET_tdhSocket;
#define NET_C_bBroadcastSocket  false   /* a socket with an address of the computer gets broadcasts too */
#define NET_C_bReusePort        false   /* SO_REUSEADDR would let another program open the same port */
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
typedef int NET_tdhSocket;
#ifndef SOMAXCONN
#define SOMAXCONN 5                 /* the Wii's headers do not have it */
#endif
#define NET_C_bBroadcastSocket  true    /* only a socket with the address of the broadcast gets them */
#define NET_C_bReusePort        true    /* it only frees the port of a program that has ended */
#endif

#define NET_C_hNoSocket     ((NET_tdhSocket)-1)
#define NET_C_iSocketError  (-1)
#define NET_C_iBothWays     2       /* shutdown */

bool NET_fn_bStartSockets(void);
bool NET_fn_bStopSockets(void);
int  NET_fn_iCloseSocket(NET_tdhSocket hSocket);
int  NET_fn_iControlSocket(NET_tdhSocket hSocket, int lCommand, unsigned int *p_ulValue);

int  NET_fn_iGetSocketError(void);          /* of the last call, a number of the system */
bool NET_fn_bIsWaiting(int iError);         /* no error: the call would have to wait */
bool NET_fn_bIsConnectionLost(int iError);

/* the mean time of an answer in ms, -2: no answer, -3: the system does not let us ask */
int  NET_fn_iPing(unsigned int ulAddress, unsigned int ulTimeout);

#endif
