#include <SDL3/SDL_stdinc.h>
#include "NET/netgameshare.hpp"
#include <string.h>

tdstShareMemory *gs_p_stMemory;

/* 0x004AE770 */
clShare::clShare(const char *szName, int iUnknown98)
{
    char a1024_cText[1024];

    strncpy(m_a128_cName, szName, 128);
    m_iWindow = iUnknown98;
    if (fn_iOpen())
    {
        m_bOpen = TRUE;
        if (!fn_iGetMessage(1, m_a128_cName, a1024_cText, 1024, FALSE))
            return;
        fn_iClose();
        m_bOpen = FALSE;
    }
    else
        m_bOpen = FALSE;
}

/* 0x004AE8A0 */
int clShare::fn_iAddMessage(unsigned char ucType, const char *szSender, const char *szText)
{
    tdstShareMessage stMessage;

    if (!m_bOpen)
        return 0;
    fn_iRead();
    fn_iRemoveMessages(ucType, m_a128_cName, szSender);
    strncpy(stMessage.a128_cTarget, m_a128_cName, 128);
    strncpy(stMessage.a128_cSender, szSender, 128);
    stMessage.iWindow = m_iWindow;
    stMessage.ucType = ucType;
    if (szText != NULL)
        strncpy(stMessage.a1024_cText, szText, 1024);
    else
        strcpy(stMessage.a1024_cText, "");
    push_back(stMessage);
    fn_iWrite();
    return 1;
}

/* 0x004AE9B0 */
int clShare::fn_iGetMessage(unsigned char ucType, const char *szTarget, char *p_cText, unsigned int uiSize, int bRemove)
{
    iterator oIt;
    int      bSame;

    if (!m_bOpen)
        return 0;
    fn_iRead();
    for (oIt = begin(); oIt != end(); ++oIt)
    {
        bSame = (strcmp((*oIt).a128_cTarget, szTarget) == 0) & ((*oIt).ucType == ucType);
        if (bSame & (strcmp((*oIt).a128_cSender, m_a128_cName) == 0 || strcmp((*oIt).a128_cSender, "") == 0))
        {
            if (strlen((*oIt).a1024_cText) + 1 > uiSize)
                return 0;
            strcpy(p_cText, (*oIt).a1024_cText);
            if (bRemove)
            {
                erase(oIt);
                fn_iWrite();
                return 1;
            }
            fn_iWrite();
            return 1;
        }
    }
    return 0;
}

/* 0x004AEB50 */
int clShare::fn_iOpen(void)
{
    /* a memory of this program alone; retail shared it with the program of Ubi's service, which is no more */
    gs_p_stMemory = (tdstShareMemory *)SDL_calloc(1, 0x10000);
    if (gs_p_stMemory == NULL)
        return 0;
    m_bOpen = TRUE;
    return 1;
}

/* 0x004AEBF0 */
int clShare::fn_iClose(void)
{
    if (!m_bOpen)
        return 0;
    SDL_free(gs_p_stMemory);
    gs_p_stMemory = NULL;
    return 1;
}

/* 0x004AEC30 */
int clShare::fn_iRead(void)
{
    tdstShareMessage  stMessage;
    tdstShareMessage *p_stMessage;
    int               i;
    iterator          oIt;

    if (!m_bOpen)
        return 0;
    oIt = begin();
    while (oIt != end())
        oIt = erase(oIt);
    for (i = 0; i < gs_p_stMemory->wNbMessages; i++)
    {
        p_stMessage = (tdstShareMessage *)((char *)gs_p_stMemory + gs_p_stMemory->a_iOffsets[i]);
        stMessage.iWindow = p_stMessage->iWindow;
        strncpy(stMessage.a1024_cText, p_stMessage->a1024_cText, 1024);
        strncpy(stMessage.a128_cSender, p_stMessage->a128_cSender, 128);
        strncpy(stMessage.a128_cTarget, p_stMessage->a128_cTarget, 128);
        stMessage.ucType = p_stMessage->ucType;
        push_back(stMessage);
    }
    return 1;
}

/* 0x004AED90 */
int clShare::fn_iWrite(void)
{
    tdstShareMessage *p_stMessage;
    iterator          oIt;
    int               iNb;

    if (!m_bOpen)
        return 0;
    iNb = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
        iNb++;
    gs_p_stMemory->wNbMessages = iNb;
    p_stMessage = (tdstShareMessage *)&gs_p_stMemory->a_iOffsets[iNb + 1];
    iNb = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
    {
        *p_stMessage = *oIt;
        gs_p_stMemory->a_iOffsets[iNb++] = (char *)p_stMessage - (char *)gs_p_stMemory;
        p_stMessage++;
    }
    return 1;
}

/* 0x004AEE30 */
int clShare::fn_iRemoveMessages(unsigned char ucType, const char *szTarget, const char *szSender)
{
    iterator oIt;

    if (!m_bOpen)
        return 0;
    fn_iRead();
    oIt = begin();
    while (oIt != end())
    {
        if ((strcmp((*oIt).a128_cTarget, szTarget) == 0) & (strcmp((*oIt).a128_cSender, szSender) == 0) & ((*oIt).ucType == ucType))
            oIt = erase(oIt);
        else
            ++oIt;
    }
    fn_iWrite();
    return 1;
}
