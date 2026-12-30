#include "NET/netshared.hpp"
#include <string.h>

/* 0x0054D980 */
CTextPort::CTextPort(void)
{
}

/* 0x0054D9D0 */
CTextPort::~CTextPort()
{
}

/* 0x0054D9E0 */
void CTextPort::fv_vSendText(char *szText)
{
    CMessageBits *po_Bits = new CMessageBits(strlen(szText) + 2);

    NET_fn_vWriteText(po_Bits, szText, 8);
    fn_vSendReliable(po_Bits);
}
