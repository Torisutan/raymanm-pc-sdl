#include "NET/netserver.hpp"

/* 0x00548B30 */
CTextServerPort::CTextServerPort(void)
{
}

/* 0x00548B90 */
void CTextServerPort::fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits)
{
    char szText[256];

    NET_fn_uiReadText(po_Bits, szText, sizeof(szText), 8);

    CClient *po_Player = NET_g_poServerSession->CSession::fv_poGetClient(ulPlayer);
    CMessageBits *po_New = new CMessageBits(strlen(szText) + po_Player->m_oName.size() + 4);

    NET_fn_vWriteText(po_New, po_Player->m_oName.c_str(), 8);
    NET_fn_vWriteText(po_New, szText, 8);
    fn_vSendReliableTo(0, po_New);
}
