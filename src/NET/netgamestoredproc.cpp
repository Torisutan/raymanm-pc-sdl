#include "NET/netgamehostlists.hpp"
#include <string.h>
#include <iostream>
#include "NET/netgamesocket.h"

/* 0x00560910 */
void clProcArg::fn_vPrint(void)
{
    NET_fn_vPrintDebug("Arg : Type=%d COLZ=%d\n", m_iType, m_iSize);
}

/* 0x00560930 */
void clProcArgList::fn_vAdd(int iType, int iSize)
{
    push_back(new clProcArg(iType, iSize));
}

/* 0x005609A0 */
void clProcArgList::fn_vPrint(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->fn_vPrint();
}

/* 0x005609D0 */
clStoredProc::clStoredProc(const char *szName)
{
    strcpy(m_a32_cName, szName);
    m_iNbArgs = 0;
    m_poArgs = new clProcArgList;
}

/* 0x00560A50 */
void clStoredProc::fn_vAddArg(int iType, int iSize)
{
    m_poArgs->fn_vAdd(iType, iSize);
    m_iNbArgs++;
}

/* 0x00560A70 */
void clStoredProc::fn_vPrint(void)
{
    m_poArgs->fn_vPrint();
}

/* 0x00560A80 */
clStoredProc *clStoredProcList::fn_poAdd(const char *szName)
{
    clStoredProc *po_Proc = new clStoredProc(szName);

    push_back(po_Proc);
    return po_Proc;
}

/* 0x00560AE0 */
void clStoredProcList::fn_vPrint(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->fn_vPrint();
}
