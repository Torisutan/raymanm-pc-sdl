#include "SND/sndsampledata.hpp"

using namespace usnd;

/* 0x0047D990 */
usnd::CFlowSampleSource::CFlowSampleSource(CSrcFlow *po_Flow) : m_poFlow(po_Flow)
{
}

/* 0x0047D9D0 */
usnd::CFlowSampleSource::~CFlowSampleSource()
{
}

static inline unsigned int fs_uiRead(CSrcFlow *po_Flow, void *pv_Data, unsigned short uwNbBlockBytes, unsigned int uiNbBlocks)
{
    return po_Flow->fv_uiRead(pv_Data, uwNbBlockBytes, uiNbBlocks);
}

/* 0x0047D9E0 */
void usnd::CFlowSampleSource::fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    unsigned int uiNbRead = fs_uiRead(m_poFlow, ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uwNbBlockBytes, ro_Data.f_uiGetNbSamples());

    if (pi_End)
        *pi_End = m_poFlow->fv_bIsEnd() ? 1 : 0;
    if (uiNbRead != ro_Data.f_uiGetNbSamples())
        ro_Data.m_uiNbSamples = uiNbRead;
}
