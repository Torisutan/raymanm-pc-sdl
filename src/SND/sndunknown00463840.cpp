#include "SND/sndcunknown00463840.hpp"
#include "SND/sndoutput.hpp"

using namespace usnd;

/* 0x00463840 */
CUnknown00463840::CUnknown00463840(void) : m_stFormat(sUnknown0047DA30::ms_iUnknown00583F74, 2, 44100, 16, 4), m_iPeriod(20)
{
}

/* 0x00463870 */
void FUN_00463870(CUnknown00463840 *po_Init)
{
    FUN_0046E8D0(po_Init->m_iPeriod);
    FUN_0046E4E0(po_Init->m_stFormat);
}

/* 0x004638F0 */
void FUN_004638F0(void)
{
    FUN_0046E920();
    FUN_0046E590();
}

void CUnknown00463840::FUN_00402EA0(void)
{
}
