#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

const CClassInfo &usnd::CProgramResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00472F70 */
const CClassInfo &usnd::CProgramResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().f_poDeclareClass("CProgramResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CProgramResData), 6, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00473080 */
CRTTIClass *usnd::CProgramResData::fs_poCreateObj(void)
{
    return new CProgramResData;
}

/* 0x00473160 */
const CClassInfo &usnd::CProgramResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00473190 */
usnd::CProgramResData::~CProgramResData()
{
    if (m_p_ucData)
        usnd_free(m_p_ucData);
    m_p_ucData = NULL;
}

/* 0x00473360 */
CResType &usnd::CProgramResData::fv_roGetResType(void)
{
    return CProgramResType::fs_roGetInst();
}

/* 0x00473370 */
CResObj *usnd::CProgramResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CProgramResObj(*this);

    if (g_poResDataNotifTarget)
        g_poResDataNotifTarget->fv_vResObjCreated(*this, po_Obj);
    return po_Obj;
}

/* 0x004730E0 */
usnd::CProgramResData::CProgramResData(void) : m_oReferencedRes(0), m_bDataAllocated(false), m_p_ucData(0)
{
}

/* 0x00473DA0 */
unsigned char *usnd::CProgramResData::f_pcGetDataPtr(void)
{
    return m_p_ucData;
}

/* 0x00473E80 */
void usnd::CProgramResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    for (slist< CIdObjPtr<CResData> >::iterator it = m_oReferencedRes.begin(); it != m_oReferencedRes.end(); ++it)
    {
        CResData *po_Obj = *it;

        if (po_Obj)
            ro_Objs.push_back(po_Obj);
    }
}

/* 0x004733E0 */
void usnd::CProgramResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiVersion;

    CResData::fv_vReadFromFlow(ro_Flow);
    uiVersion = m_uiVersion;
    if (uiVersion == 4)
    {
        sstring o_Comment;

        ReadFromFlow(ro_Flow, o_Comment);
        m_oComment = o_Comment;
    }
    else
        m_oComment = sstring("");
    m_bDataAllocated = false;
    if (uiVersion < 3)
        return;

    unsigned int uiHdrSize;

    ReadFromFlow(ro_Flow, uiHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHandlerHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiNbHandlers);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiNbFns);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiGlobalsSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiStringsPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiStringsSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHandlersPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHandlersSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnusedPos1);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnusedSize1);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnusedPos2);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiUnusedSize2);
    if (uiVersion < 6)
    {
        unsigned int uiNotUsed;

        ReadFromFlow(ro_Flow, uiNotUsed);
        ReadFromFlow(ro_Flow, uiNotUsed);
    }
    else
    {
        ReadFromFlow(ro_Flow, m_oHdr.m_uiWithoutStackPos);
        ReadFromFlow(ro_Flow, m_oHdr.m_uiWithoutStackSize);
    }

    unsigned int uiSize = f_uiGetDataSize();
    bool bAllocated = f_bAllocData();

    if (uiSize == 0)
    {
        m_bDataAllocated = false;
        return;
    }
    for (unsigned int ui = 0; ui < uiSize; ui++)
        ReadFromFlow(ro_Flow, m_p_ucData[ui]);
    m_bDataAllocated = bAllocated;

    unsigned int uiNb;

    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int uiObj = 0; uiObj < uiNb; uiObj++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        f_vAddReferencedRes(o_Id);
    }
    FIL_fn_vConvertNumbers(m_p_ucData + m_oHdr.m_uiHandlersPos, 4, m_oHdr.m_uiHandlersSize / 4);
    m_oHdr.f_vInitHandlers(m_p_ucData);
}

/* 0x00473700 */
void usnd::CProgramResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    unsigned int uiHdrSize = m_oHdr.m_uiHdrSize + m_oHdr.m_uiHandlerHdrSize * 8;

    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion == 4)
        WriteToFlow(ro_Flow, m_oComment);
    WriteToFlow(ro_Flow, uiHdrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHdrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHandlerHdrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiNbHandlers);
    WriteToFlow(ro_Flow, m_oHdr.m_uiNbFns);
    WriteToFlow(ro_Flow, m_oHdr.m_uiGlobalsSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiStringsPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiStringsSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHandlersPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHandlersSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnusedPos1);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnusedSize1);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnusedPos2);
    WriteToFlow(ro_Flow, m_oHdr.m_uiUnusedSize2);
    WriteToFlow(ro_Flow, m_oHdr.m_uiWithoutStackPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiWithoutStackSize);

    unsigned int uiSize = f_uiGetDataSize();

    if (uiSize)
    {
        FIL_fn_vConvertNumbers(m_p_ucData + m_oHdr.m_uiHandlersPos, 4, m_oHdr.m_uiHandlersSize / 4);
        for (unsigned int ui = 0; ui < uiSize; ui++)
        {
            char cByte = m_p_ucData[ui];

            WriteToFlow(ro_Flow, cByte);
        }
        FIL_fn_vConvertNumbers(m_p_ucData + m_oHdr.m_uiHandlersPos, 4, m_oHdr.m_uiHandlersSize / 4);
        unsigned int uiNb = m_oReferencedRes.size();

        WriteToFlow(ro_Flow, uiNb);

        slist< CIdObjPtr<CResData> >::iterator it;

        for (it = m_oReferencedRes.begin(); it != m_oReferencedRes.end(); ++it)
            (*it).f_vWriteToFlow(ro_Flow);
    }
}

/* 0x00473D30 */
unsigned int usnd::CProgramResData::f_uiGetDataSize(void) const
{
    if (m_oHdr.m_uiHandlersPos == -1)
        return 0;
    return m_oHdr.m_uiHandlersPos + m_oHdr.m_uiHandlersSize;
}

/* 0x00473D50 */
bool usnd::CProgramResData::f_bAllocData(void)
{
    unsigned int uiSize = f_uiGetDataSize();

    if (m_p_ucData)
        usnd_free(m_p_ucData);
    m_p_ucData = NULL;
    if (!uiSize)
        return true;
    m_p_ucData = (unsigned char *)usnd_malloc(uiSize);
    return m_p_ucData != NULL;
}

/* 0x00473DB0 */
void usnd::CProgramResData::f_vAddReferencedRes(const CUUID &ro_Id)
{
    m_oReferencedRes.push_back(CIdObjPtr<CResData>(ro_Id));
}
