#include "NET/netlanway.hpp"
#include "app/regress.h"
#include <SDL3/SDL.h>

static CClientWay *gs_poClientWay;

/* 0x00548500 */
void NET_fn_vThrowErrorNumber(int iError)
{
    throw iError;
}

/* 0x00548520 */
CClientWay::CClientWay(const char *szAddress, unsigned long ulPort, const char *szName) : m_ulAdmin(0), m_ulPort(ulPort)
{
    gs_poClientWay = this;
    m_oAddress = szAddress;
    m_oName = szName;
}

/* 0x00548770 */
CClientWay::~CClientWay()
{
    gs_poClientWay = NULL;
}

/* 0x005488A0 */
void NET_fn_vClientConnected(unsigned short uwPlayer, unsigned short uwUnused, unsigned short uwMaster)
{
    gs_poClientWay->fv_vConnected(uwPlayer, (unsigned char)uwUnused, (unsigned char)uwMaster != 0);
}

/* 0x005488D0 */
void NET_fn_vClientJoined(unsigned short uwPlayer, const char *szName)
{
    gs_poClientWay->fv_vClientJoined(uwPlayer, szName);
}

/* 0x005488F0 */
void NET_fn_vClientLeft(unsigned short uwPlayer)
{
    gs_poClientWay->fv_vClientLeft(uwPlayer);
}

/* 0x00548910 */
void NET_fn_vConnectionLost(void)
{
    gs_poClientWay->fv_vConnectionLost();
}

/* 0x00548920 */
void NET_fn_vDataReceived(unsigned short uwPlayer, void *p_vData, int iSize)
{
    gs_poClientWay->fv_vDataReceived(uwPlayer, (unsigned char *)p_vData, iSize);
}

/* 0x005487D0 */
void CClientWay::fv_vOpen(CSession *po_Session)
{
    CWay::fv_vOpen(po_Session);
    if (NET_fn_iClientInit() != 1)
        NET_fn_vThrowErrorNumber(6);
    if (NET_fn_iClientSetConnected(NET_fn_vClientConnected) != 1 || NET_fn_iClientSetNewPlayer(NET_fn_vClientJoined) != 1 || NET_fn_iClientSetPlayerLeft(NET_fn_vClientLeft) != 1 || NET_fn_iClientSetDisconnected(NET_fn_vConnectionLost) != 1 || NET_fn_iClientSetData(NET_fn_vDataReceived, 1) != 1)
        NET_fn_vThrowErrorNumber(6);
}

/* 0x00548850 */
void CClientWay::fv_vClose(void)
{
    NET_fn_iClientClose();
    CWay::fv_vClose();
}

/* 0x00548870 */
void CClientWay::fv_vUpdate(void)
{
    NET_fn_iClientUpdate();
}

/* 0x00548880 */
void CClientWay::fv_vDisconnect(void)
{
    NET_fn_iClientStopServerTime();
    NET_fn_iClientRemoveData(1);
    NET_fn_iClientDisconnect();
}

/* 0x00548940 */
void CClientWay::fv_vConnected(unsigned short uwPlayer, unsigned char ucUnused, bool bMaster)
{
    m_poSession->m_ulClientID = uwPlayer;
    m_poSession->m_bMaster = bMaster;
}

/* 0x00548960 */
void CClientWay::fv_vClientJoined(unsigned short uwPlayer, const char *szName)
{
    if (strcmp(szName, "ADMIN") != 0)
        m_poSession->fv_vAddClient(uwPlayer, szName);
    else
        m_ulAdmin = uwPlayer;
}

/* 0x005489B0 */
void CClientWay::fv_vClientLeft(unsigned short uwPlayer)
{
    if (uwPlayer != m_ulAdmin)
        m_poSession->fv_vRemoveClient(uwPlayer);
}

/* 0x005489D0 */
void CClientWay::fv_vConnectionLost(void)
{
    m_poSession->m_iState = 0;
    m_poSession->fv_vConnectionLost();
}

/* 0x005489F0 */
void CClientWay::fv_vDataReceived(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes)
{
    CBitReader oBits(p_ucData, ulNbBytes);

    fn_vReceive(uwPlayer, &oBits);
}

/* 0x00548A30 */
bool CClientWay::fv_bConnect(void)
{
    int iResult = NET_fn_iClientConnect(m_oAddress.c_str(), (unsigned short)m_ulPort);

    if (iResult != -6)
    {
        if (iResult != 1)
            NET_fn_vThrowErrorNumber(7);
        iResult = NET_fn_iClientRegister(m_oName.c_str(), 0);
        NET_fn_iClientUpdate();
        while (iResult == -6)
        {
            SDL_Delay(1);
            REGRESS_fn_vWaitForOthers();
            iResult = NET_fn_iClientRegister(m_oName.c_str(), 0);
            NET_fn_iClientUpdate();
        }
        if (iResult != 1)
        {
            NET_fn_iClientDisconnect();
            NET_fn_vThrowErrorNumber(7);
        }
        return true;
    }
    return false;
}

/* 0x00548AB0 */
void CClientWay::fv_vSend(CBitWriter *po_Bits)
{
    unsigned char *p_ucData = NET_fn_p_ucGetData(po_Bits);

    NET_fn_iClientSend(1, 4, p_ucData, NET_fn_uiGetNbBytes(po_Bits));
}

/* 0x00548AE0 */
void CClientWay::fv_vSendGuaranteed(CBitWriter *po_Bits)
{
    unsigned char *p_ucData = NET_fn_p_ucGetData(po_Bits);

    NET_fn_iClientSend(1, 1, p_ucData, NET_fn_uiGetNbBytes(po_Bits));
}
