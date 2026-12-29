#include "NET/netsession.hpp"
#include "NET/netsharedserver.hpp"
#include "NET/netserverway.hpp"
#include "NET/netlanway.hpp"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <string.h>
#include "ERM/Specif/cpaer.h"
#include "NET/netsession.h"


static tdstUnknown0049B360 DAT_00627694(255);
CUnknown006275C0 DAT_006275C0;
CUnknown006275C0 *DAT_00627698 = NULL;

/* 0x0049CFD0 */
CUnknown006275C0 *FUN_0049CFD0(void)
{
    return DAT_00627698;
}

/* 0x0049CFE0 */
CUnknown006275C0::CUnknown006275C0(void)
{
    DAT_00627698 = this;
    FUN_0049D110();
}

/* 0x0049D000 */
CUnknown006275C0::~CUnknown006275C0()
{
    FUN_0049D160(m_iMode);
    DAT_00627698 = NULL;
}

/* 0x0049D020 */
int CUnknown006275C0::FUN_0049D020(void)
{
    return m_iUnknownAC;
}

/* 0x0049D030 */
void CUnknown006275C0::FUN_0049D030(const char *szText)
{
    strcpy(m_szUnknown5, szText);
}

/* 0x0049D050 */
char *CUnknown006275C0::FUN_0049D050(void)
{
    return m_szUnknown5;
}

/* 0x0049D060 */
int CUnknown006275C0::FUN_0049D060(void)
{
    return m_iUnknown28;
}

/* 0x0049D070 */
void CUnknown006275C0::FUN_0049D070(char cValue)
{
    m_cUnknown4 = cValue;
}

/* 0x0049D080 */
char CUnknown006275C0::FUN_0049D080(void)
{
    return m_cUnknown4;
}

/* 0x0049D090 */
char *CUnknown006275C0::FUN_0049D090(void)
{
    return m_szUnknown2C;
}

/* 0x0049D0A0 */
void CUnknown006275C0::FUN_0049D0A0(const char *szText)
{
    strcpy(m_szUnknown2C, szText);
}

/* 0x0049D0C0 */
void CUnknown006275C0::FUN_0049D0C0(char cValue)
{
    m_cUnknownB0 = cValue;
}

/* 0x0049D0D0 */
int CUnknown006275C0::FUN_0049D0D0(void)
{
    return m_iMode;
}

/* 0x0049D0E0 */
void CUnknown006275C0::FUN_0049D0E0(int iMode)
{
    if (iMode != m_iMode)
    {
        FUN_0049D160(m_iMode);
        FUN_0049D180(iMode);
        m_iMode = iMode;
    }
}

/* 0x0049D110 */
void CUnknown006275C0::FUN_0049D110(void)
{
    m_iMode = 0;
    m_cUnknown4 = 0;
    strcpy(m_szUnknown5, "");
    m_iUnknown28 = 0;
    strcpy(m_szUnknown2C, "");
    m_iUnknownAC = 0;
    m_cUnknownB0 = 0;
    m_cUnknownB1 = 0;
}

/* 0x0049D160 */
void CUnknown006275C0::FUN_0049D160(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3EB0();
        break;
    case 2:
        FUN_004A3EB0();
        break;
    case 3:
        FUN_004A3EB0();
        break;
    }
    FUN_0049D110();
}

/* 0x0049D180 */
void CUnknown006275C0::FUN_0049D180(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3E60(m_szUnknownB2);
        break;
    case 2:
        FUN_004A3E60(m_szUnknownB2);
        break;
    case 3:
        FUN_004A3E60(m_szUnknownB2);
        if (DAT_006276AC)
            delete DAT_006276AC;
        new CUnknown0049F290;
        break;
    }
}

/* 0x0049D210 */
bool CUnknown006275C0::FUN_0049D210(int iUnknown)
{
    if (m_cUnknownB1)
    {
        if (DAT_006276AC)
            DAT_006276AC->fv_vUnknown10();
        if (DAT_0062757C)
            delete DAT_0062757C;
        DAT_0062757C = NULL;
        try
        {
            switch (m_iMode)
            {
            case 2:
            case 3:
                {
    if (m_cUnknownB0)
    {
        CUnknown005985C0 *po_Server = new CUnknown005985C0(new CUnknown00598630("RAYMANMP", "Session_RaymanMP", 0, m_szUnknown5, m_iUnknown28, m_szUnknown2C, false, 0));

        m_iUnknown28 = ((CUnknown00598630 *)po_Server->m_poWay)->m_iPort;
        po_Server->FUN_0054CDC0(1, new CUnknown005956A0, new CUnknown00598620(NULL));
        po_Server->FUN_0054CDC0(2, new CUnknown0059857C, new CUnknown004A1580);
        po_Server->FUN_0054CDC0(3, new CUnknown0059855C, new CUnknown006276B4);
        DAT_0062757C = po_Server;
    }
    else
    {
        CUnknown00598480 *po_Session = new CUnknown00598480(new CUnknown005984E8(m_szUnknown5, m_iUnknown28, m_szUnknown2C));

        po_Session->FUN_00547E40(1, new CUnknown00598620(NULL));
        po_Session->FUN_00547E40(2, new CUnknown004A1580);
        po_Session->FUN_00547E40(3, new CUnknown006276B4);
        DAT_0062757C = po_Session;
    }
                }
                break;
            case 1:
                if (m_cUnknownB1)
                    {
    if (m_cUnknownB0)
    {
        CUnknown005985C0 *po_Server = new CUnknown005985C0(new CUnknown00598630("RAYMANMP", "Session_RaymanMP", 0, m_szUnknown5, m_iUnknown28, m_szUnknown2C, false, 0));

        m_iUnknown28 = ((CUnknown00598630 *)po_Server->m_poWay)->m_iPort;
        po_Server->FUN_0054CDC0(1, new CUnknown005956A0, new CUnknown00598620(NULL));
        po_Server->FUN_0054CDC0(2, new CUnknown0059857C, new CUnknown004A1580);
        po_Server->FUN_0054CDC0(3, new CUnknown0059855C, new CUnknown006276B4);
        DAT_0062757C = po_Server;
    }
    else
    {
        CUnknown00598480 *po_Session = new CUnknown00598480(new CUnknown005984E8(m_szUnknown5, m_iUnknown28, m_szUnknown2C));

        po_Session->FUN_00547E40(1, new CUnknown00598620(NULL));
        po_Session->FUN_00547E40(2, new CUnknown004A1580);
        po_Session->FUN_00547E40(3, new CUnknown006276B4);
        DAT_0062757C = po_Session;
    }
                }
                break;
            }
        }
        catch (int iError)
        {
        }
        if (DAT_0062757C)
            return FUN_0049D970(iUnknown);
    }
    return false;
}

/* 0x0049D970 */
bool CUnknown006275C0::FUN_0049D970(int iUnknown)
{
    char cState = 0;
    int  iState;
    char szText[256];

    for (;;)
    {
        iState = DAT_0062757C->fv_iUnknown2C();
        if (iState == 0)
        {
            sprintf(szText, "[NETSER] Connect with ID %ld", FUN_0049B710());
            FUN_00402EA0(szText);
            if (m_iMode != 3)
                FUN_0049CFD0()->FUN_0049D070(DAT_0062757C->fv_bUnknown24());

            CUnknown0054CEA0 oFlags;

            oFlags.m_ulFlags |= 1;
            DAT_007661F4->FUN_0054CF80(oFlags);
            return true;
        }
        if (iState == 1)
        {
            if (cState != 1)
            {
                sprintf(szText, "[NETSER] Trying to connect to %s (Port %i)", FUN_0049CFD0()->FUN_0049D050(), FUN_0049CFD0()->FUN_0049D060());
                FUN_00402EA0(szText);
                cState = 1;
            }
        }
        else if (iState == 2)
        {
            if (cState != 2)
            {
                FUN_00402EA0("[NETSER] Waiting for Player ID...");
                cState = 2;
            }
        }
        else
        {
            if (DAT_0062757C)
                delete DAT_0062757C;
            DAT_0062757C = NULL;
            return false;
        }
        if (SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE])
        {
            DAT_0062757C->fv_bUnknown30();
            if (DAT_0062757C)
                delete DAT_0062757C;
            DAT_0062757C = NULL;
            return false;
        }
    }
}

/* 0x0049DAC0 */
void CUnknown006275C0::FUN_0049DAC0(void)
{
    if (DAT_0062757C)
    {
        if (DAT_0062757C->m_iState != 0)
            DAT_0062757C->fv_bUnknown30();
        if (DAT_0062757C)
            delete DAT_0062757C;
        DAT_0062757C = NULL;
        if (DAT_006276AC)
            DAT_006276AC->fv_vUnknown14();
        switch (m_iMode)
        {
        case 1:
            FUN_004AE720();
            break;
        }
    }
}

/* 0x0049DB10 */
void CUnknown006275C0::FUN_0049DB10(int iUnknown)
{
    m_cUnknownB1 = iUnknown;
}

void CUnknown006275C0::FUN_004A5EA0(int iUnknown)
{
    m_iUnknown28 = iUnknown;
}
