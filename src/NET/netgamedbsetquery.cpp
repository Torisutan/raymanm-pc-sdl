#include "NET/netgamedb.hpp"
#include <SDL3/SDL_stdinc.h>
#include <stdio.h>
#include <string.h>

/* 0x00562130 */
clBaseList::clBaseList(void)
{
    strcpy(m_a33_cName, "");
    m_ucState = NET_eBase_None;
    m_poMain = NULL;
    m_iDelay = 10;
    m_iTime = 0;
}

/* 0x00563BA0 */
clSetInfoQuery::clSetInfoQuery(const char *szPlayer, clFieldList *po_Fields)
{
    char szText[64];

    m_bAnswer = false;
    if (strcmp(po_Fields->m_a30_cSetProc, "") == 0)
        return;
    sprintf(szText, "{call %s(", po_Fields->m_a30_cSetProc);
    fn_vAddText(szText);
    fn_vAddText("?", szPlayer, NET_eC_Char, NET_eSql_Char, (int)strlen(szPlayer), 16);
    for (clFieldList::iterator oIt = po_Fields->begin(); oIt != po_Fields->end(); ++oIt)
    {
        clField *po_Field = *oIt;

        switch (po_Field->m_iType)
        {
        case NET_eField_Long:
            fn_vAddText(", ?", po_Field->m_p_cData, NET_eC_Long, NET_eSql_Integer, 4, 0);
            break;
        case NET_eField_Float:
            fn_vAddText(", ?", po_Field->m_p_cData, NET_eC_Float, NET_eSql_Float, 4, 0);
            break;
        case NET_eField_String:
            fn_vAddText(", ?", po_Field->m_p_cData, NET_eC_Char, NET_eSql_VarChar, (int)SDL_strnlen(po_Field->m_p_cData, po_Field->m_iSize), po_Field->m_iSize);
            break;
        case NET_eField_Bin:
            fn_vAddText(", ?", po_Field->m_p_cData, NET_eC_Binary, NET_eSql_VarBinary, po_Field->m_iSize, po_Field->m_iSize);
            break;
        }
    }
    fn_vAddText(")}");
}

/* 0x00563D40 */
clGetInfoQuery::clGetInfoQuery(int iPlayer, const char *szPlayer, clFieldList *po_Fields)
{
    char szText[64];

    m_iPlayer = iPlayer;
    if (strcmp(po_Fields->m_a30_cGetProc, "") == 0)
        return;
    sprintf(szText, "{call %s(?)}", po_Fields->m_a30_cGetProc);
    fn_vAddText(szText, szPlayer, NET_eC_Char, NET_eSql_Char, (int)strlen(szPlayer), 16);
}
