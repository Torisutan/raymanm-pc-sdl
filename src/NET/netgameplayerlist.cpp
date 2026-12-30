#include "NET/netgameplayers.hpp"
#include <string.h>
#include "NET/netsession.h"

/* 0x0055B540 */
CPlayer::CPlayer(const char *szName, unsigned short uwId)
{
    m_szName = (char *)NET_fn_p_vMalloc(strlen(szName) + 1);
    strcpy(m_szName, szName);
    m_uwId = uwId;
    m_iUnknown14 = 1;
    m_iUnknown18 = 0;
    m_iUnknown1C = 0;
}

/* 0x0055B5E0 */
CPlayer::~CPlayer()
{
    NET_fn_vFree(m_szName);
}

/* 0x0055B6A0 */
bool CPlayerList::fn_bAdd(const char *szName, unsigned short uwId)
{
    CPlayer *po_Player = fn_poFind(szName);

    if (po_Player)
    {
        po_Player->m_uwId = uwId;
        return true;
    }
    po_Player = new CPlayer(szName, uwId);
    push_back(po_Player);
    return true;
}

/* 0x0055B720 */
bool CPlayerList::fn_bRemove(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x0055B760 */
CPlayer *CPlayerList::fn_poFind(const char *szName)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (strcmp((*oIt)->m_szName, szName) == 0)
            return *oIt;
    }
    return NULL;
}

/* 0x0055B850 */
CCallback::CCallback(unsigned char ucType, tdfnData pfnData)
{
    m_pfnData = pfnData;
    m_ucType = ucType;
}

/* 0x0055B880 */
bool CCallbackList::fn_bAdd(unsigned char ucType, tdfnData pfnData)
{
    if (fn_pfnFind(ucType))
        return false;
    push_back(new CCallback(ucType, pfnData));
    return true;
}

/* 0x0055B8F0 */
bool CCallbackList::fn_bRemove(unsigned char ucType)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucType == ucType)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x0055B930 */
tdfnData CCallbackList::fn_pfnFind(unsigned char ucType)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucType == ucType)
            return (*oIt)->m_pfnData;
    }
    return NULL;
}

CData::~CData()
{
    if (m_p_cData)
        NET_fn_vFree(m_p_cData);
}
