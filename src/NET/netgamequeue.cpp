#include "NET/netgame.hpp"

/* 0x00564C60 */
CMsgQueue::CMsgQueue(void)
{
    m_hMutex = SDL_CreateMutex();
}

/* 0x00564CE0 */
CMsgQueue::~CMsgQueue()
{
    SDL_DestroyMutex(m_hMutex);
    for (std::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); oIt++)
        delete *oIt;
}

/* 0x00564D90 */
CCurMessage *CMsgQueue::fn_poGetMessage(unsigned char ucType)
{
    SDL_LockMutex(m_hMutex);
    for (std::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
    {
        CCurMessage *po_Message = *oIt;

        if (po_Message->m_ucType == NET_eGS_LOBBY_MSG)
        {
            unsigned short wLobby = 0;

            po_Message->m_poData->fn_bGetShort((short *)&wLobby, 0);
            if (wLobby == ucType)
            {
                m_oMessages.erase(oIt);
                SDL_UnlockMutex(m_hMutex);
                return po_Message;
            }
            if (wLobby == NET_eGS_GSSUCCESS || wLobby == NET_eGS_GSFAIL)
            {
                clDataList oAnswer;
                unsigned short wAnswered = 0;

                po_Message->m_poData->fn_bGetList(&oAnswer, 1);
                oAnswer.fn_bGetShort((short *)&wAnswered, 0);
                if (wAnswered == ucType)
                {
                    m_oMessages.erase(oIt);
                    SDL_UnlockMutex(m_hMutex);
                    return po_Message;
                }
            }
        }
        if (po_Message->m_ucType == ucType)
        {
            m_oMessages.erase(oIt);
            SDL_UnlockMutex(m_hMutex);
            return po_Message;
        }
        if (po_Message->m_ucType == NET_eGS_GSSUCCESS || po_Message->m_ucType == NET_eGS_GSFAIL)
        {
            unsigned char ucSub = 0;

            if (!po_Message->m_poData->fn_bGetBytes(&ucSub, 1, 0))
                po_Message->m_poData->fn_bGetChar((char *)&ucSub, 0);
            if (ucSub == ucType)
            {
                m_oMessages.erase(oIt);
                SDL_UnlockMutex(m_hMutex);
                return po_Message;
            }
        }
    }
    SDL_UnlockMutex(m_hMutex);
    return NULL;
}

/* 0x00564FD0 */
unsigned char CMsgQueue::fn_ucGetFirstType(void)
{
    std::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt;

    SDL_LockMutex(m_hMutex);
    oIt = m_oMessages.begin();
    if (oIt != m_oMessages.end())
    {
        CCurMessage *po_Message = *oIt;

        if (po_Message->m_ucType == NET_eGS_LOBBY_MSG)
        {
            unsigned short wType = 0;

            po_Message->m_poData->fn_bGetShort((short *)&wType, 0);
            if (wType == NET_eGS_GSSUCCESS || wType == NET_eGS_GSFAIL)
            {
                clDataList oList;
                unsigned short wSubType = 0;

                po_Message->m_poData->fn_bGetList(&oList, 1);
                oList.fn_bGetShort((short *)&wSubType, 0);
                SDL_UnlockMutex(m_hMutex);
                return (unsigned char)wSubType;
            }
            SDL_UnlockMutex(m_hMutex);
            return (unsigned char)wType;
        }
        if (po_Message->m_ucType == NET_eGS_GSSUCCESS || po_Message->m_ucType == NET_eGS_GSFAIL)
        {
            char ucSub = 0;

            po_Message->m_poData->fn_bGetBytes(&ucSub, 1, 0);
            SDL_UnlockMutex(m_hMutex);
            return ucSub;
        }
        SDL_UnlockMutex(m_hMutex);
        return po_Message->m_ucType;
    }
    SDL_UnlockMutex(m_hMutex);
    return 0;
}

/* 0x005651B0 */
void CMsgQueue::fn_vAddMessage(CCurMessage *po_Message)
{
    SDL_LockMutex(m_hMutex);
    m_oMessages.push_back(po_Message);
    SDL_UnlockMutex(m_hMutex);
}
