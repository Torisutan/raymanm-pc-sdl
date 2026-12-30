#include "SND/sndcprogramresobj.hpp"

/* 0x0047FF30 */
usnd::CProgramHdr::CProgramHdr(void)
{
    f_vSetDefaultValues();
}

/* 0x00480040 */
void usnd::CProgramHdr::f_vSetDefaultValues(void)
{
    m_uiHdrSize = 24;
    m_uiHandlerHdrSize = 8;
    m_uiMainStackSize = 0;
    m_uiConstrStackSize = 0;
    m_uiDestrStackSize = 0;
    m_uiNbHandlers = 0;
    m_uiNbFns = 0;
    m_uiGlobalsSize = 0;
    m_uiStringsPos = -1;
    m_uiStringsSize = 0;
    m_uiDestrPos = -1;
    m_uiDestrSize = 0;
    m_uiConstrPos = -1;
    m_uiConstrSize = 0;
    m_uiMainPos = -1;
    m_uiMainSize = 0;
    m_uiHandlersPos = -1;
    m_uiHandlersSize = 0;
    m_uiUnusedPos1 = -1;
    m_uiUnusedSize1 = 0;
    m_uiUnusedPos2 = -1;
    m_uiUnusedSize2 = 0;
    m_uiWithoutStackPos = -1;
    m_uiWithoutStackSize = 0;
}

/* 0x004800A0 */
void usnd::CProgramHdr::f_vInitHandlers(unsigned char *p_ucData)
{
    if (m_uiHandlersPos == -1)
        return;

    tdstNamedHandlerHdr *p_stHdrs = (tdstNamedHandlerHdr *)(p_ucData + m_uiHandlersPos);

    unsigned int uiNb = m_uiNbHandlers;

    for (unsigned int ui = 0; ui < uiNb; ui++)
        m_oHandlerIds.insert(CHandlerMap::V(sstring((const char *)(p_ucData + m_uiStringsPos + p_stHdrs[ui].m_uiNamePos)), ui));

    static const sstring so_SetVol("OnSetVol");
    static const sstring so_SetPitch("OnSetPitch");
    static const sstring so_SetPan("OnSetPan");
    static const sstring so_Set2DParams("OnSet2DParams");
    static const sstring so_Stop("OnStop");
    static const sstring so_Play("OnPlay");
    static const sstring so_Pause("OnPause");
    static const sstring so_Resume("OnResume");
    static const sstring so_IsPlaying("OnIsPlaying");

    for (unsigned int uiCmd = 0; uiCmd < 24; uiCmd++)
    {
        unsigned int uiHandler;

        switch (uiCmd)
        {
        case 0:
            uiHandler = f_uiGetHandlerId(so_Play);
            break;
        case 1:
            uiHandler = f_uiGetHandlerId(so_Stop);
            break;
        case 14:
            uiHandler = f_uiGetHandlerId(so_Set2DParams);
            break;
        case 6:
            uiHandler = f_uiGetHandlerId(so_SetVol);
            break;
        case 9:
            uiHandler = f_uiGetHandlerId(so_SetPitch);
            break;
        case 2:
            uiHandler = f_uiGetHandlerId(so_Pause);
            break;
        case 3:
            uiHandler = f_uiGetHandlerId(so_Resume);
            break;
        case 4:
            uiHandler = f_uiGetHandlerId(so_IsPlaying);
            break;
        default:
            uiHandler = -1;
            break;
        }
        if (uiHandler == m_oHandlerIds.size())
            uiHandler = -1;
        m_a24_iCmdHandlers[uiCmd] = uiHandler;
    }
}

/* 0x004804C0 */
unsigned int usnd::CProgramHdr::f_uiGetHandlerId(const sstring &ro_Name)
{
    CHandlerMap::iterator it;

    it = m_oHandlerIds.find(ro_Name);
    if (it == m_oHandlerIds.end())
        return m_oHandlerIds.size();
    return (*it).second;
}
