#include "SND/sndcclassregistration.hpp"
#include "SND/sndclink.hpp"

/* 0x00464340 */
CClassRegistration &CClassRegistration::fs_roGetInst(void)
{
    static CClassRegistration o_Inst;
    return o_Inst;
}

/* 0x00464390 */
bool CClassRegistration::f_bRegisterClasses(void)
{
    if (m_bRegistered)
    {
        new CProgramResData;
        new CActorResData;
        new CEventResData;
        CFlowContextManager::fs_roGetInst();
        CMicroManager::fs_roGetInst();
        new CPCWaveFileIdObj;
        new CPCWavResData;
    }
    return true;
}
