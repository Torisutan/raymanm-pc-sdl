#include "NET/netserver.hpp"

CControlPort *NET_g_poControlPort = NULL;

/* 0x0054CEA0 */
CNetGroups::CNetGroups(void) : m_ulFlags(0)
{
}

/* 0x0054CEB0 */
CBitReader *NET_fn_poReadGroups(CBitReader *po_Bits, CNetGroups &r_oFlags)
{
    r_oFlags.m_ulFlags = NET_fn_lReadLong(po_Bits);
    return po_Bits;
}

/* 0x0054CED0 */
CBitWriter *NET_fn_poWriteGroups(CBitWriter *po_Bits, CNetGroups &r_oFlags)
{
    NET_fn_vWriteLong(po_Bits, r_oFlags.m_ulFlags);
    return po_Bits;
}

/* 0x0054CEF0 */
CControlPort::CControlPort(CControlListener *po_Listener) : m_poListener(po_Listener), m_bConnected(false)
{
    NET_g_poControlPort = this;
}

/* 0x0054CF60 */
CControlPort::~CControlPort()
{
    NET_g_poControlPort = NULL;
}

/* 0x0054CF80 */
void CControlPort::fn_vSetGroups(const CNetGroups &r_oFlags)
{
    if (m_oFlags.m_ulFlags != r_oFlags.m_ulFlags)
    {
        CBitWriter *po_Bits = new CBitWriter(40);

        m_oFlags = r_oFlags;
        NET_fn_vWriteBits(po_Bits, 1, 3);
        NET_fn_poWriteGroups(po_Bits, m_oFlags);
        fn_vSendReliable(po_Bits);
    }
}

/* 0x0054D020 */
void CControlPort::fv_vUpdate(unsigned long ulTime)
{
    if (m_bConnected)
    {
        CBitWriter *po_Bits = new CBitWriter(8);

        NET_fn_vWriteBits(po_Bits, 0, 3);
        fn_vSendUnreliable(po_Bits, 0, 0);
    }
}

/* 1 to 4, or 0 for who came when all were given */
static long fn_lReadPlayerNumber(CBitReader *po_Bits)
{
    unsigned long ulNumber = NET_fn_lReadLong(po_Bits);

    if (ulNumber > 4)
        NET_fn_vThrowError("Invalid player number received");
    return ulNumber;
}

/* 0x0054D0A0 */
void CControlPort::fv_vReceive(CBitReader *po_Bits)
{
    switch (po_Bits->fn_ulRead(3))
    {
    case 0:
        if (m_poListener)
            m_poListener->fv_vStillConnected();
        break;
    case 2:
        m_bConnected = true;
        if (m_poListener)
            m_poListener->fv_vConnected();
        break;
    case 3:
        {
            long lPlayer = NET_g_poClientSession->fv_lGetClientID();
            long lOther = NET_fn_lReadLong(po_Bits);
            long lNumber = fn_lReadPlayerNumber(po_Bits);

            if (lPlayer != lOther)
            {
                if (lOther != 0xFF)
                {
                    CClient *po_Player = NET_g_poClientSession->fv_poGetClient(lOther);

                    if (po_Player)
                        po_Player->fn_vSetNumbers(lOther, lNumber);
                }

                long        lOwn = NET_g_poClientSession->fv_lGetPlayerID();
                CClientSession *po_Session = m_poSession;
                CWay *po_Way = po_Session->m_poWay;
                const char *szName = po_Way->m_oName.c_str();
                CBitWriter *po_New = new CBitWriter(104);

                NET_fn_vWriteBits(po_New, 4, 3);
                NET_fn_vWriteLong(po_New, lOther);
                NET_fn_vWriteLong(po_New, lPlayer);
                NET_fn_vWriteLong(po_New, lOwn);
                NET_fn_vWriteLongText(po_New, szName);
                fn_vSendReliable(po_New);
            }
            else
                NET_g_poClientSession->fv_vSetPlayerID(lNumber);
        }
        break;
    case 4:
        {
            char a256_cName[256];
            long lPlayer = NET_fn_lReadLong(po_Bits);
            long lNumber = fn_lReadPlayerNumber(po_Bits);

            NET_fn_vReadLongText(po_Bits, a256_cName, sizeof(a256_cName));
            if (lPlayer != 0xFF)
            {
                CClient *po_Player = NET_g_poClientSession->fv_poGetClient(lPlayer);

                if (po_Player)
                    po_Player->fn_vSetNumbers(lPlayer, lNumber);
            }
            else
                NET_g_poClientSession->fn_vAddNumberedClient(0xFF, lNumber, a256_cName);
        }
        break;
    }
}

/* 0x0054D2B0 */
void CControlPort::fv_vReset(void)
{
    m_oFlags.m_ulFlags = 0;
    m_bConnected = false;
}
