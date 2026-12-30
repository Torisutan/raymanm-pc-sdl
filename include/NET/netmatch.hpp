/* NET/netmatch.hpp -- Rayman Arena: the channel of what the players agree on between two races: the characters chosen, the change of
 * level, the numbers of the players. Arena has these messages in the channels 1 and 2 (0x005673F0, 0x0056E540, 0x005723E0); here they have
 * their own, so that the channels of Rayman M stay as they are. */
#ifndef NET_NETMATCH_HPP
#define NET_NETMATCH_HPP

#include "NET/netsharedserver.hpp"

#define NET_C_ulMatchPort 4

#define NET_C_ulNoValue 0x0FFFFFFF  /* a player who has not chosen yet */

/* the messages, both ways */
enum tdeMatchMessage_
{
    NET_eMatchValue,        /* to the host: the own value; from it: whose, the value */
    NET_eMatchAskForChange, /* to the host: this player is ready for the next level */
    NET_eMatchClear,        /* from the host: forget the shared objects; the answer to it: done */
    NET_eMatchEveryone,     /* from the host: everyone has */
    NET_eMatchShareNumbers  /* to the host: number the players anew; from it: the clients of the players 1 to 4 */
};

#define NET_C_ulNbBitsMatchMessage 3

class CMatchPort : public CPort
{
public:
    CMatchPort(void);
    virtual ~CMatchPort();
    virtual void fv_vReceive(CBitReader *po_Bits);
    virtual void fv_vReset(void);
    void          fn_vSend(tdeMatchMessage_ eMessage);
    void          fn_vSetValue(unsigned long ulValue);
    unsigned long fn_ulGetValueOfClient(unsigned long ulClient);
    bool          fn_bWasEveryoneReady(void);
    CNetMap<unsigned long, unsigned long> m_oValues;    /* by client */
    bool          m_bEveryoneReady;
    bool          m_bResultsReported;
};

class CMatchClient : public CClientGroups
{
public:
    CMatchClient(void) : m_ulValue(NET_C_ulNoValue), m_bCleared(false) {}
    unsigned long m_ulValue;
    bool          m_bCleared;
};

class CMatchServerPort : public CServerPortOfClients<CMatchClient>
{
public:
    CMatchServerPort(CSlotServerPort *po_Slots) : m_poSlots(po_Slots) {}
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits);
    virtual void fv_vAddClient(unsigned long ulPlayer, unsigned long ulNumber);
    virtual void fv_vRemoveClient(unsigned long ulPlayer);
    virtual void fv_vAddAdministrator(unsigned long ulPlayer) {}
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer) {}
    void fn_vSend(unsigned long ulPlayer, tdeMatchMessage_ eMessage);
    void fn_vSendValue(unsigned long ulPlayer, unsigned long ulClient);
    void fn_vSendNumbers(void);
    void fn_vTestEveryoneReady(void);
    CSlotServerPort *m_poSlots;
};

extern CMatchPort *NET_g_poMatchPort;
extern bool NET_g_bPlayerValues;    /* Rayman M: the sessions of its LAN menu have this channel too; the original stumbles over it */

#endif
