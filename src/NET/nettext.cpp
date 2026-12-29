#include "NET/netshared.hpp"
#include <string.h>

/* 0x0054D980 */
CUnknown0054D980::CUnknown0054D980(void)
{
}

/* 0x0054D9D0 */
CUnknown0054D980::~CUnknown0054D980()
{
}

/* 0x0054D9E0 */
void CUnknown0054D980::fv_vUnknown10(char *szText)
{
    CUnknown005451A0 *po_Bits = new CUnknown005451A0(strlen(szText) + 2);

    FUN_00544D20(po_Bits, szText, 8);
    FUN_00548080(po_Bits);
}
