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
    NET_eMatchShareNumbers, /* to the host: number the players anew; from it: the clients of the players 1 to 4 */
    NET_eMatchSettings      /* to the host: this player is in another network, where its list does not come; from it: the settings, now and at each change */
};

#define NET_C_ulNbBitsMatchMessage 3
#define NET_C_iMaxSettings 1024

class CMatchPort : public CPort
{
public:
    CMatchPort(void);
    virtual ~CMatchPort();
    virtual void fv_vReceive(CBitReader *po_Bits);
    virtual void fv_vReset(void);
    void          fn_vSend(tdeMatchMessage_ eMessage);
    void          fn_vSetValue(unsigned int ulValue);
    unsigned int  fn_ulGetValueOfClient(unsigned int ulClient);
    bool          fn_bWasEveryoneReady(void);
    CNetMap<unsigned int, unsigned int> m_oValues;      /* by client */
    bool          m_bEveryoneReady;
    bool          m_bResultsReported;
};

class CMatchClient : public CClientGroups
{
public:
    CMatchClient(void) : m_ulValue(NET_C_ulNoValue), m_bCleared(false), m_bFar(false) {}
    unsigned int  m_ulValue;
    bool          m_bCleared;
    bool          m_bFar;       /* gets the settings */
};

class CMatchServerPort : public CServerPortOfClients<CMatchClient>
{
public:
    CMatchServerPort(CSlotServerPort *po_Slots);
    virtual ~CMatchServerPort();
    virtual void fv_vReceive(unsigned int ulPlayer, CBitReader *po_Bits);
    virtual void fv_vAddClient(unsigned int ulPlayer, unsigned int ulNumber);
    virtual void fv_vRemoveClient(unsigned int ulPlayer);
    virtual void fv_vAddAdministrator(unsigned int ulPlayer) {}
    virtual void fv_vRemoveAdministrator(unsigned int ulPlayer) {}
    void fn_vSend(unsigned int ulPlayer, tdeMatchMessage_ eMessage);
    void fn_vSendValue(unsigned int ulPlayer, unsigned int ulClient);
    void fn_vSendNumbers(void);
    void fn_vSendSettings(void);
    void fn_vTestEveryoneReady(void);
    CSlotServerPort *m_poSlots;
};

extern CMatchPort *NET_g_poMatchPort;
extern CMatchServerPort *NET_g_poMatchServerPort;
extern bool NET_g_bPlayerValues;    /* Rayman M: the sessions of its LAN menu have this channel too; the original stumbles over it */

#endif
