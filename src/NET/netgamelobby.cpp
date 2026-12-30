#include "NET/netgamelobby.hpp"
#include <string.h>
#include <iostream>

CUnknown00567BE0 *g_poUnknown00766240;

/* 0x005679E0 */
bool FUN_005679E0(const char *szName, int iId, CUnknown0056EDA0 *po_Log)
{
    if (g_poUnknown00766240)
        return false;
    g_poUnknown00766240 = new CUnknown00567BE0(po_Log);
    g_poUnknown00766240->FUN_00567C90(szName, iId);
    return true;
}

/* 0x00567A70 */
bool FUN_00567A70(void)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->FUN_00567D20();
    delete g_poUnknown00766240;
    g_poUnknown00766240 = NULL;
    return true;
}

/* 0x00567AC0 */
bool FUN_00567AC0(void)
{
    return g_poUnknown00766240 ? true : false;
}

/* 0x00567AD0 */
bool FUN_00567AD0(const char *szAddress, int iPort, int iUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567CE0(szAddress, iPort, iUnknown);
}

/* 0x00567AF0 */
bool FUN_00567AF0(void)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D30();
}

/* 0x00567B10 */
bool FUN_00567B10(tdfnUnknown30 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown30 = pfnUnknown;
    return true;
}

/* 0x00567B30 */
bool FUN_00567B30(tdfnUnknown34 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown34 = pfnUnknown;
    return true;
}

/* 0x00567B50 */
bool FUN_00567B50(tdfnUnknown38 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown38 = pfnUnknown;
    return true;
}

/* 0x00567B70 */
bool FUN_00567B70(tdfnUnknown38 pfnUnknown)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    g_poUnknown00766240->m_pfnUnknown3C = pfnUnknown;
    return true;
}

/* 0x00567B90 */
bool FUN_00567B90(char *szName)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D40(szName);
}

/* 0x00567BB0 */
bool FUN_00567BB0(char *szName)
{
    if (g_poUnknown00766240 == NULL)
        return false;
    return g_poUnknown00766240->FUN_00567D60(szName);
}

/* 0x00567BE0 */
CUnknown00567BE0::CUnknown00567BE0(CUnknown0056EDA0 *po_Log)
{
    m_iId = 0;
    m_poConnect = new CUnknown005684D0;
    m_poLog = po_Log;
}

/* 0x00567C90 */
void CUnknown00567BE0::FUN_00567C90(const char *szName, int iId)
{
    strncpy(m_a33_cName, szName, sizeof(m_a33_cName));
    m_iId = iId;
    if (m_poLog)
        m_poLog->FUN_0056F8F0(0, szName, "", "LOBBY SERVER", "Initialized");
}

/* 0x00567CE0 */
bool CUnknown00567BE0::FUN_00567CE0(const char *szAddress, int iPort, int iUnknown)
{
    if (m_poConnect && m_poConnect->FUN_005684D0(szAddress, iPort))
    {
        FUN_00568110(iUnknown);
        return true;
    }
    return false;
}

/* 0x00567D20 */
bool CUnknown00567BE0::FUN_00567D20(void)
{
    if (m_poConnect)
        return m_poConnect->fn_bClose();
    return false;
}

/* 0x00567D30 */
bool CUnknown00567BE0::FUN_00567D30(void)
{
    if (m_poConnect)
        return FUN_00567D80();
    return false;
}

/* 0x00567D40 */
bool CUnknown00567BE0::FUN_00567D40(char *szName)
{
    if (m_poConnect)
        return FUN_00568230(szName);
    return false;
}

/* 0x00567D60 */
bool CUnknown00567BE0::FUN_00567D60(char *szName)
{
    if (m_poConnect)
        return FUN_00568340(szName);
    return false;
}

/* 0x00567D80 */
bool CUnknown00567BE0::FUN_00567D80(void)
{
    unsigned char ucWay;
    unsigned char ucType;
    unsigned char ucReason;
    char          szText[1025];
    clGSMessage  *po_Message;

    if (m_poConnect == NULL)
        return false;
    if (!m_poConnect->fn_bUpdate())
    {
        m_pfnUnknown34();
        return false;
    }
    while ((po_Message = (clGSMessage *)m_poConnect->fn_poReceive(&ucWay)) != NULL)
    {
        if (m_poLog)
            m_poLog->FUN_0056EEA0(5, "ARENA", "ARENA", "RCV", po_Message);
        switch (po_Message->m_ucType)
        {
        case 0x27:
        {
            clDataList oList;

            ucReason = po_Message->m_ucType;
            po_Message->m_poData->fn_bGetBytes(&ucType, sizeof(ucType), 0);
            po_Message->m_poData->fn_bGetList(&oList, 1);
            oList.fn_bGetTextCut(szText, 0, sizeof(szText));
            break;
        }
        case 0x26:
            ucReason = po_Message->m_ucType;
            po_Message->m_poData->fn_bGetBytes(&ucType, sizeof(ucType), 0);
            strcpy(szText, "");
            break;
        default:
            ucType = po_Message->m_ucType;
            ucReason = 0;
            break;
        }
        switch (ucType)
        {
        case 3:
        case 15:
            FUN_00568090(po_Message->m_poData);
            break;
        case 0x30:
            FUN_005680E0(po_Message->m_poData);
            break;
        case 2:
            FUN_00568070(ucReason, szText);
            break;
        default:
            po_Message->fv_vPrintTo(std::cout);
            break;
        }
        delete po_Message;
    }
    return true;
}

/* 0x00568070 */
bool CUnknown00567BE0::FUN_00568070(unsigned char ucReason, const char *szReason)
{
    m_pfnUnknown30(ucReason, szReason);
    return true;
}

/* 0x00568090 */
bool CUnknown00567BE0::FUN_00568090(clDataList *po_Data)
{
    char szName[16];
    int  iPos = 0;

    while (po_Data->fn_bGetText(szName, iPos++))
        m_pfnUnknown38(szName);
    return true;
}

/* 0x005680E0 */
bool CUnknown00567BE0::FUN_005680E0(clDataList *po_Data)
{
    char szName[16];

    if (po_Data->fn_bGetText(szName, 0))
        m_pfnUnknown3C(szName);
    return true;
}

/* 0x00568110 */
bool CUnknown00567BE0::FUN_00568110(int iUnknown)
{
    clDataList oList;

    oList.fn_vAddText(m_a33_cName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    oList.fn_vAddBytes(&iUnknown, sizeof(iUnknown));
    if (m_poConnect)
        m_poConnect->FUN_00568510(2, &oList);
    return true;
}

/* 0x00568230 */
bool CUnknown00567BE0::FUN_00568230(char *szName)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->FUN_00568510(3, &oList);
    return true;
}

/* 0x00568340 */
bool CUnknown00567BE0::FUN_00568340(char *szName)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->FUN_00568510(4, &oList);
    return true;
}
