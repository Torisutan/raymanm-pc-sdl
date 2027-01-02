#include "NET/netmatch.hpp"

CMatchPort *NET_g_poMatchPort = NULL;
CMatchServerPort *NET_g_poMatchServerPort = NULL;
bool NET_g_bPlayerValues = false;

CMatchPort::CMatchPort(void) : m_bEveryoneReady(false), m_bResultsReported(false)
{
    NET_g_poMatchPort = this;
}

CMatchPort::~CMatchPort()
{
    NET_g_poMatchPort = NULL;
}

void CMatchPort::fv_vReset(void)
{
    m_oValues.clear();
    m_bEveryoneReady = false;
    m_bResultsReported = false;
}

void CMatchPort::fn_vSend(tdeMatchMessage_ eMessage)
{
    CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage);

    NET_fn_vWriteBits(po_Bits, eMessage, NET_C_ulNbBitsMatchMessage);
    fn_vSendReliable(po_Bits);
}

/* Rayman Arena, 0x00575500 */
void CMatchPort::fn_vSetValue(unsigned int ulValue)
{
    unsigned int ulClient = m_poSession->fv_lGetClientID();

    if (fn_ulGetValueOfClient(ulClient) != ulValue)
    {
        CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage + 32);

        m_oValues[ulClient] = ulValue;
        NET_fn_vWriteBits(po_Bits, NET_eMatchValue, NET_C_ulNbBitsMatchMessage);
        NET_fn_vWriteLong(po_Bits, ulValue);
        fn_vSendReliable(po_Bits);
    }
}

unsigned int CMatchPort::fn_ulGetValueOfClient(unsigned int ulClient)
{
    CNetMap<unsigned int, unsigned int>::iterator oIt = m_oValues.find(ulClient);

    if (oIt == m_oValues.end())
        return NET_C_ulNoValue;
    return (*oIt).second;
}

/* tells it once */
bool CMatchPort::fn_bWasEveryoneReady(void)
{
    bool bReady = m_bEveryoneReady;

    m_bEveryoneReady = false;
    return bReady;
}

/* Rayman Arena, 0x005673F0 (the messages 7, 8 and 10) and 0x00572F90 (6) */
void CMatchPort::fv_vReceive(CBitReader *po_Bits)
{
    switch (po_Bits->fn_ulRead(NET_C_ulNbBitsMatchMessage))
    {
    case NET_eMatchValue:
        {
            unsigned int ulClient = NET_fn_lReadLong(po_Bits);

            m_oValues[ulClient] = NET_fn_lReadLong(po_Bits);
        }
        break;
    case NET_eMatchClear:
        NET_g_poPersoPort->fn_vCloseLevel();
        fn_vSend(NET_eMatchClear);
        break;
    case NET_eMatchEveryone:
        NET_g_poPersoPort->fn_vNextLevel();
        m_bEveryoneReady = true;
        break;
    case NET_eMatchShareNumbers:
        for (unsigned int ulNumber = 1; ulNumber <= 4; ulNumber++)
        {
            unsigned int ulClient = NET_fn_lReadLong(po_Bits);

            if (ulClient == (unsigned int)m_poSession->fv_lGetClientID())
                m_poSession->fv_vSetPlayerID(ulNumber);
            else if (m_poSession->fv_bIsConnected(ulClient))
                m_poSession->fv_poGetClient(ulClient)->fn_vSetNumbers(ulClient, ulNumber);
        }
        break;
    case NET_eMatchSettings:
        {
            char szSettings[NET_C_iMaxSettings];

            if (NET_fn_uiReadText(po_Bits, szSettings, sizeof(szSettings), 16) != 0 && NET_g_poService != NULL && NET_fn_lGetMode() == 3)
                ((CLanService *)NET_g_poService)->fn_vSetJoinedParameters(szSettings);
        }
        break;
    }
}

void CMatchServerPort::fn_vSend(unsigned int ulPlayer, tdeMatchMessage_ eMessage)
{
    CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage);

    po_Bits->fn_vWrite(eMessage, NET_C_ulNbBitsMatchMessage);
    fn_vSendReliableTo(ulPlayer, po_Bits);
}

void CMatchServerPort::fn_vSendValue(unsigned int ulPlayer, unsigned int ulClient)
{
    CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage + 64);

    po_Bits->fn_vWrite(NET_eMatchValue, NET_C_ulNbBitsMatchMessage);
    po_Bits->fn_vWrite(ulClient, 32);
    po_Bits->fn_vWrite(fn_poGetClient(ulClient)->m_ulValue, 32);
    fn_vSendReliableTo(ulPlayer, po_Bits);
}

/* Rayman Arena, 0x0056E71D */
void CMatchServerPort::fn_vSendNumbers(void)
{
    CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage + 4 * 32);

    NET_g_poServerSession->fn_vShareNumbers();
    po_Bits->fn_vWrite(NET_eMatchShareNumbers, NET_C_ulNbBitsMatchMessage);
    for (int i = 0; i < 4; i++)
    {
        short wClient = NET_g_poServerSession->m_awClientOfPlayer[i];

        po_Bits->fn_vWrite(wClient == -1 ? 0 : wClient, 32);
    }
    fn_vSendReliableTo(0, po_Bits);
}

CMatchServerPort::CMatchServerPort(CSlotServerPort *po_Slots) : m_poSlots(po_Slots)
{
    NET_g_poMatchServerPort = this;
}

CMatchServerPort::~CMatchServerPort()
{
    NET_g_poMatchServerPort = NULL;
}

/* to the players in other networks */
void CMatchServerPort::fn_vSendSettings(void)
{
    if (NET_g_poService == NULL || NET_fn_lGetMode() != 3)
        return;

    const tdNetString &r_oSettings = ((CLanService *)NET_g_poService)->m_oParametersText;

    if (r_oSettings.size() == 0 || r_oSettings.size() >= NET_C_iMaxSettings)
        return;
    for (CNetMap<unsigned int, CMatchClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
    {
        if ((*oIt).second->m_bFar)
        {
            CBitWriter *po_Bits = new CBitWriter(NET_C_ulNbBitsMatchMessage + 16 + 8 * r_oSettings.size());

            po_Bits->fn_vWrite(NET_eMatchSettings, NET_C_ulNbBitsMatchMessage);
            NET_fn_vWriteText(po_Bits, r_oSettings.c_str(), 16);
            fn_vSendReliableTo((*oIt).first, po_Bits);
        }
    }
}

/* Rayman Arena, 0x0056EA60 */
void CMatchServerPort::fn_vTestEveryoneReady(void)
{
    CNetMap<unsigned int, CMatchClient *>::iterator oIt;

    if (m_oClients.size() == 0)
        return;
    for (oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
    {
        if (!(*oIt).second->m_bCleared)
            return;
    }
    for (oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
        (*oIt).second->m_bCleared = false;
    m_poSlots->fn_vClear();
    fn_vSend(0, NET_eMatchEveryone);
}

/* Rayman Arena, 0x0056E540 (the messages 6, 7 and 9) and 0x005723E0 (6) */
void CMatchServerPort::fv_vReceive(unsigned int ulPlayer, CBitReader *po_Bits)
{
    switch (po_Bits->fn_ulRead(NET_C_ulNbBitsMatchMessage))
    {
    case NET_eMatchValue:
        fn_poGetClient(ulPlayer)->m_ulValue = NET_fn_lReadLong(po_Bits);
        fn_vSendValue(0, ulPlayer);
        break;
    case NET_eMatchAskForChange:
        fn_vSend(ulPlayer, NET_eMatchClear);
        break;
    case NET_eMatchClear:
        fn_poGetClient(ulPlayer)->m_bCleared = true;
        fn_vTestEveryoneReady();
        break;
    case NET_eMatchShareNumbers:
        fn_vSendNumbers();
        break;
    case NET_eMatchSettings:
        fn_poGetClient(ulPlayer)->m_bFar = true;
        fn_vSendSettings();
        break;
    }
}

/* the new client hears what the others have chosen, the others that a client of this number has not */
void CMatchServerPort::fv_vAddClient(unsigned int ulPlayer, unsigned int ulNumber)
{
    CServerPortOfClients<CMatchClient>::fv_vAddClient(ulPlayer, ulNumber);
    for (CNetMap<unsigned int, CMatchClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
    {
        if ((*oIt).first != ulPlayer)
            fn_vSendValue(ulPlayer, (*oIt).first);
    }
    fn_vSendValue(0, ulPlayer);
}

/* who has left is not waited for */
void CMatchServerPort::fv_vRemoveClient(unsigned int ulPlayer)
{
    CServerPortOfClients<CMatchClient>::fv_vRemoveClient(ulPlayer);
    fn_vTestEveryoneReady();
}
