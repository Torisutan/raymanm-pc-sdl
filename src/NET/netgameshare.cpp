#include <SDL3/SDL_stdinc.h>
#include "NET/netgameshare.hpp"
#include <string.h>

CUnknown006276E4 *g_p_stUnknown006276E4;

/* 0x004AE770 */
CUnknown004AE770::CUnknown004AE770(const char *szName, int iUnknown98)
{
    char a1024_cText[1024];

    strncpy(m_a128_cName, szName, 128);
    m_iUnknown98 = iUnknown98;
    if (FUN_004AEB50())
    {
        m_bOpen = TRUE;
        if (!FUN_004AE9B0(1, m_a128_cName, a1024_cText, 1024, FALSE))
            return;
        FUN_004AEBF0();
        m_bOpen = FALSE;
    }
    else
        m_bOpen = FALSE;
}

/* 0x004AE8A0 */
int CUnknown004AE770::FUN_004AE8A0(unsigned char ucType, const char *szSender, const char *szText)
{
    CUnknown00000508 stMessage;

    if (!m_bOpen)
        return 0;
    FUN_004AEC30();
    FUN_004AEE30(ucType, m_a128_cName, szSender);
    strncpy(stMessage.a128_cTarget, m_a128_cName, 128);
    strncpy(stMessage.a128_cSender, szSender, 128);
    stMessage.iUnknown100 = m_iUnknown98;
    stMessage.ucType = ucType;
    if (szText != NULL)
        strncpy(stMessage.a1024_cText, szText, 1024);
    else
        strcpy(stMessage.a1024_cText, "");
    push_back(stMessage);
    FUN_004AED90();
    return 1;
}

/* 0x004AE9B0 */
int CUnknown004AE770::FUN_004AE9B0(unsigned char ucType, const char *szTarget, char *p_cText, unsigned int uiSize, int bRemove)
{
    iterator oIt;
    int      bSame;

    if (!m_bOpen)
        return 0;
    FUN_004AEC30();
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
                FUN_004AED90();
                return 1;
            }
            FUN_004AED90();
            return 1;
        }
    }
    return 0;
}

/* 0x004AEB50 */
int CUnknown004AE770::FUN_004AEB50(void)
{
    /* a memory of this program alone; retail shared it with the program of Ubi's service, which is no more */
    g_p_stUnknown006276E4 = (CUnknown006276E4 *)SDL_calloc(1, 0x10000);
    if (g_p_stUnknown006276E4 == NULL)
        return 0;
    m_bOpen = TRUE;
    return 1;
}

/* 0x004AEBF0 */
int CUnknown004AE770::FUN_004AEBF0(void)
{
    if (!m_bOpen)
        return 0;
    SDL_free(g_p_stUnknown006276E4);
    g_p_stUnknown006276E4 = NULL;
    return 1;
}

/* 0x004AEC30 */
int CUnknown004AE770::FUN_004AEC30(void)
{
    CUnknown00000508  stMessage;
    CUnknown00000508 *p_stMessage;
    int               i;
    iterator          oIt;

    if (!m_bOpen)
        return 0;
    oIt = begin();
    while (oIt != end())
        oIt = erase(oIt);
    for (i = 0; i < g_p_stUnknown006276E4->wNbMessages; i++)
    {
        p_stMessage = (CUnknown00000508 *)((char *)g_p_stUnknown006276E4 + g_p_stUnknown006276E4->a_iOffsets[i]);
        stMessage.iUnknown100 = p_stMessage->iUnknown100;
        strncpy(stMessage.a1024_cText, p_stMessage->a1024_cText, 1024);
        strncpy(stMessage.a128_cSender, p_stMessage->a128_cSender, 128);
        strncpy(stMessage.a128_cTarget, p_stMessage->a128_cTarget, 128);
        stMessage.ucType = p_stMessage->ucType;
        push_back(stMessage);
    }
    return 1;
}

/* 0x004AED90 */
int CUnknown004AE770::FUN_004AED90(void)
{
    CUnknown00000508 *p_stMessage;
    iterator          oIt;
    int               iNb;

    if (!m_bOpen)
        return 0;
    iNb = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
        iNb++;
    g_p_stUnknown006276E4->wNbMessages = iNb;
    p_stMessage = (CUnknown00000508 *)&g_p_stUnknown006276E4->a_iOffsets[iNb + 1];
    iNb = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
    {
        *p_stMessage = *oIt;
        g_p_stUnknown006276E4->a_iOffsets[iNb++] = (char *)p_stMessage - (char *)g_p_stUnknown006276E4;
        p_stMessage++;
    }
    return 1;
}

/* 0x004AEE30 */
int CUnknown004AE770::FUN_004AEE30(unsigned char ucType, const char *szTarget, const char *szSender)
{
    iterator oIt;

    if (!m_bOpen)
        return 0;
    FUN_004AEC30();
    oIt = begin();
    while (oIt != end())
    {
        if ((strcmp((*oIt).a128_cTarget, szTarget) == 0) & (strcmp((*oIt).a128_cSender, szSender) == 0) & ((*oIt).ucType == ucType))
            oIt = erase(oIt);
        else
            ++oIt;
    }
    FUN_004AED90();
    return 1;
}
