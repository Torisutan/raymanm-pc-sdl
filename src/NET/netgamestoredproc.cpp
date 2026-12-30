#include "NET/netgamehostlists.hpp"
#include <string.h>
#include <iostream>
#include "NET/netgamesocket.h"

/* 0x00560910 */
void clProcArg::FUN_00560910(void)
{
    NET_fn_vPrintDebug("Arg : Type=%d COLZ=%d\n", m_iType, m_iSize);
}

/* 0x00560930 */
void clProcArgList::FUN_00560930(int iType, int iSize)
{
    push_back(new clProcArg(iType, iSize));
}

/* 0x005609A0 */
void clProcArgList::FUN_005609A0(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->FUN_00560910();
}

/* 0x005609D0 */
clStoredProc::clStoredProc(const char *szName)
{
    strcpy(m_a32_cName, szName);
    m_iNbArgs = 0;
    m_poArgs = new clProcArgList;
}

/* 0x00560A50 */
void clStoredProc::FUN_00560A50(int iType, int iSize)
{
    m_poArgs->FUN_00560930(iType, iSize);
    m_iNbArgs++;
}

/* 0x00560A70 */
void clStoredProc::FUN_00560A70(void)
{
    m_poArgs->FUN_005609A0();
}

/* 0x00560A80 */
clStoredProc *clStoredProcList::FUN_00560A80(const char *szName)
{
    clStoredProc *po_Proc = new clStoredProc(szName);

    push_back(po_Proc);
    return po_Proc;
}

/* 0x00560AE0 */
void clStoredProcList::FUN_00560AE0(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->FUN_00560A70();
}
