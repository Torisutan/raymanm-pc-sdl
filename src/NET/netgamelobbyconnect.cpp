#include "NET/netgamelobby.hpp"
#include <string.h>

extern CUnknown00567BE0 *g_poUnknown00766240;

/* 0x005684D0 */
bool CUnknown005684D0::FUN_005684D0(const char *szAddress, int iPort)
{
    strcpy(m_a132_cServer, szAddress);
    m_iServerPort = iPort;
    return fn_bConnect(m_a132_cServer, m_iServerPort);
}

/* 0x00568510 */
bool CUnknown005684D0::FUN_00568510(unsigned char ucType, clDataList *po_Data)
{
    clGSMessage *po_Message = new clGSMessage(ucType, 0, 9, 2, po_Data);

    if (g_poUnknown00766240->m_poLog)
        g_poUnknown00766240->m_poLog->fn_bTraceMessage(5, "ARENA", "DEBUG", "SEND", po_Message);
    fn_bSendMessage(po_Message);
    delete po_Message;
    return true;
}
