#include "SND/sndsampledata.hpp"

using namespace usnd;

/* 0x0048E4E0 */
usnd::CSampleDump::CSampleDump(void) : m_bWrite(false)
{
}

/* 0x0048E510 */
usnd::CSampleDump::~CSampleDump()
{
}

/* 0x0048E530 */
void usnd::CSampleDump::fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    m_poSource->fv_vGetData(ro_Data, m_uiSourceOutput, pi_End);
    if (m_bWrite)
        m_oFile.fv_uiWrite(ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uwNbBlockBytes, ro_Data.f_uiGetNbSamples());
}

/* 0x0048E580 */
void usnd::CSampleDump::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}
