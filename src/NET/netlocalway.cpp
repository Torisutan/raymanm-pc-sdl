#include "NET/netserver.hpp"

static tdstClientNumber gs_stLocalClient(255);

/* 0x0054F380 */
CLocalWay::CLocalWay(void) : m_poOther(NULL)
{
}

/* 0x0054F420 */
CLocalWay::~CLocalWay()
{
}

/* 0x0054F470 */
void CLocalWay::fv_vOpen(CSession *po_Session)
{
    m_poSession = po_Session;
    m_poSession->m_ulClientID = gs_stLocalClient.m_ulValue;
    m_poSession->m_bMaster = false;
}

/* 0x0054F4A0 */
void CLocalWay::fv_vUpdate(void)
{
    if (!m_oData.empty())
    {
        CBitReader oBits(m_oData.data(), m_oData.size());

        fn_vReceive(gs_stLocalClient.m_ulValue, &oBits);
        m_oData.clear();
    }
}

/* 0x0054F510 */
void CLocalWay::fv_vSend(CBitWriter *po_Bits)
{
    unsigned int uiNbBytes = NET_fn_uiGetNbBytes(po_Bits);

    if (uiNbBytes)
        m_poOther->fn_vPutData(NET_fn_p_ucGetData(po_Bits), uiNbBytes);
}

/* 0x0054F540 */
void CLocalWay::fv_vSendTo(unsigned long ulPlayer, CBitWriter *po_Bits)
{
    unsigned int uiNbBytes = NET_fn_uiGetNbBytes(po_Bits);

    if (uiNbBytes)
        m_poOther->fn_vPutData(NET_fn_p_ucGetData(po_Bits), uiNbBytes);
}

/* 0x0054F570 */
void CLocalWay::fn_vPutData(unsigned char *p_ucData, unsigned int uiNbBytes)
{
    m_oData.resize(uiNbBytes);
    std::copy(p_ucData, p_ucData + uiNbBytes, m_oData.begin());
}
