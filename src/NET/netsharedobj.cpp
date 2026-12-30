#include "NET/netshared.hpp"

extern "C"
{
#include "GAM/Chat.h"
#include "GAM/ObjType.h"
}

CChatPort *NET_g_poChatPort = NULL;

/* 0x004A2760 */
CBitWriter *NET_fn_poWriteVector4(CBitWriter *po_Bits, const MTH4D_tdstVector &r_stVector)
{
    NET_fn_vWriteReal(po_Bits, r_stVector.xX, 8, 8);
    NET_fn_vWriteReal(po_Bits, r_stVector.xY, 8, 8);
    NET_fn_vWriteReal(po_Bits, r_stVector.xZ, 8, 8);
    NET_fn_vWriteReal(po_Bits, r_stVector.xW, 8, 8);
    return po_Bits;
}

/* 0x004A27C0 */
CBitWriter *NET_fn_poWriteMatrix4(CBitWriter *po_Bits, const MTH4D_tdstMatrix &r_stMatrix)
{
    return NET_fn_poWriteVector4(NET_fn_poWriteVector4(NET_fn_poWriteVector4(NET_fn_poWriteVector4(po_Bits, r_stMatrix.stCol_0), r_stMatrix.stCol_1), r_stMatrix.stCol_2), r_stMatrix.stCol_3);
}

/* 0x004A2800 */
CBitReader *NET_fn_poReadVector4(CBitReader *po_Bits, MTH4D_tdstVector &r_stVector)
{
    r_stVector.xX = NET_fn_dReadReal(po_Bits, 8, 8);
    r_stVector.xY = NET_fn_dReadReal(po_Bits, 8, 8);
    r_stVector.xZ = NET_fn_dReadReal(po_Bits, 8, 8);
    r_stVector.xW = NET_fn_dReadReal(po_Bits, 8, 8);
    return po_Bits;
}

/* 0x004A2850 */
CBitReader *NET_fn_poReadMatrix4(CBitReader *po_Bits, MTH4D_tdstMatrix &r_stMatrix)
{
    return NET_fn_poReadVector4(NET_fn_poReadVector4(NET_fn_poReadVector4(NET_fn_poReadVector4(po_Bits, r_stMatrix.stCol_0), r_stMatrix.stCol_1), r_stMatrix.stCol_2), r_stMatrix.stCol_3);
}

/* 0x004A2890 */
CBitWriter *NET_fn_poWriteMatrix(CBitWriter *po_Bits, const MAT_tdstTransformation &r_stMatrix)
{
    NET_fn_vWriteBits(po_Bits, r_stMatrix.eType, 4);
    switch (r_stMatrix.eType)
    {
    case MAT_eTransform_Uninitialized:
    case MAT_eTransform_Identity:
        break;
    case MAT_eTransform_Rotation:
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_0.xX, 4, 10);
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_0.xY, 4, 10);
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_1.xX, 4, 10);
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_1.xY, 4, 10);
    case MAT_eTransform_Translation:
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xX, 12, 4);
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xY, 12, 4);
        NET_fn_vWriteReal(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xZ, 12, 4);
        break;
    default:
        NET_fn_poWriteVector4(NET_fn_poWriteMatrix4(po_Bits, r_stMatrix.stTransformMatrix), r_stMatrix.stScaleVector);
        break;
    }
    return po_Bits;
}

/* 0x004A2990 */
CBitReader *NET_fn_poReadMatrix(CBitReader *po_Bits, MAT_tdstTransformation &r_stMatrix)
{
    static const MAT_tdstTransformation s_stIdentity =
    {
        MAT_eTransform_Identity,
        { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } },
        { 1.0f, 1.0f, 1.0f, 1.0f }
    };
    MAT_tdeTranformationType eType = (MAT_tdeTranformationType)NET_fn_ulReadBits(po_Bits, 4);

    if (eType > MAT_eTransform_Undefined)
        NET_fn_vThrowError("Unknown type of matrix received");
    r_stMatrix = s_stIdentity;
    r_stMatrix.eType = eType;
    switch (eType)
    {
    case MAT_eTransform_Uninitialized:
    case MAT_eTransform_Identity:
        break;
    case MAT_eTransform_Rotation:
        r_stMatrix.stTransformMatrix.stCol_0.xX = NET_fn_dReadReal(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_0.xY = NET_fn_dReadReal(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_1.xX = NET_fn_dReadReal(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_1.xY = NET_fn_dReadReal(po_Bits, 4, 10);
    case MAT_eTransform_Translation:
        r_stMatrix.stTransformMatrix.stCol_3.xX = NET_fn_dReadReal(po_Bits, 12, 4);
        r_stMatrix.stTransformMatrix.stCol_3.xY = NET_fn_dReadReal(po_Bits, 12, 4);
        r_stMatrix.stTransformMatrix.stCol_3.xZ = NET_fn_dReadReal(po_Bits, 12, 4);
        break;
    default:
        NET_fn_poReadVector4(NET_fn_poReadMatrix4(po_Bits, r_stMatrix.stTransformMatrix), r_stMatrix.stScaleVector);
        break;
    }
    return po_Bits;
}

/* 0x004A2A70 */
CBitWriter *NET_fn_poWritePerso(CBitWriter *po_Bits, HIE_tdxHandleToSuperObject hSuperObject)
{
    if (!hSuperObject)
    {
        NET_fn_vWriteBits(po_Bits, 0, 1);
        NET_fn_vWriteBits(po_Bits, 0, 16);
        return po_Bits;
    }

    tdstEngineObject *p_stObject = hSuperObject->hLinkedObject.p_stCharacter;
    long              lId = p_stObject->h_StandardGame->otObjectPersonalType;

    if (lId < 0x10000)
    {
        NET_fn_vWriteBits(po_Bits, 1, 1);
        NET_fn_vWriteBits(po_Bits, lId, 16);
    }
    else
    {
        CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Net->p_vSharedSlot;

        if (!po_Shared)
            throw CSlaveSlotFactoryException();
        lId = po_Shared->m_ulId;
        NET_fn_vWriteBits(po_Bits, 0, 1);
        NET_fn_vWriteBits(po_Bits, lId, 16);
    }
    return po_Bits;
}

/* 0x004A2BB0 */
CBitReader *NET_fn_poReadPerso(CBitReader *po_Bits, HIE_tdxHandleToSuperObject *p_hSuperObject)
{
    bool          bPersonalType = NET_fn_ulReadBits(po_Bits, 1) != 0;
    unsigned long ulId = NET_fn_ulReadBits(po_Bits, 16);

    tdstEngineObject *p_stObject = NULL;

    if (bPersonalType)
        p_stObject = fn_p_stFindObjectByItsPersonalType(ulId, gp_stDynamicWorld);
    else if (ulId != 0)
    {
        CPersoSlot *po_Shared = NET_g_poPersoPort->fn_poGetPersoSlot(ulId);

        if (po_Shared != NULL)
            p_stObject = po_Shared->m_p_stObject;
    }
    *p_hSuperObject = p_stObject != NULL ? fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame) : NULL;
    return po_Bits;
}

/* 0x004A2C40 */
CPersoSlot::CPersoSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso)
    : m_poVars(po_Vars), m_p_stObject(hPerso->hLinkedObject.p_stCharacter), m_bUpdated(false)
{
}

/* 0x004A2CA0 */
CPersoSlot::CPersoSlot(unsigned long ulType, unsigned long ulId, CBitReader *po_Bits)
    : CSlot(ulType, ulId), m_poVars(NULL), m_p_stObject(NULL), m_bUpdated(false)
{
}

/* 0x004A2CD0 */
CPersoSlot::~CPersoSlot()
{
    if (m_p_stObject && m_p_stObject->h_Net)
        m_p_stObject->h_Net->p_vSharedSlot = NULL;
}

/* 0x004A2D30 */
void CPersoSlot::fv_vAttach(CSharedVarList *po_Vars, struct tdstEngineObject_ *p_stObject)
{
    m_p_stObject = p_stObject;
    m_poVars = po_Vars;
}

/* 0x004A2DE0 */
/* a variable that is not known here has no known size: nothing behind it can be read */
void CPersoSlot::fv_vReadSection(CNetNumber oVar, CBitReader *po_Bits)
{
    if (!m_poVars || oVar.m_ulNumber >= m_poVars->m_oVars.size())
        po_Bits->m_iNbBits = 0;
    else
    {
        CSharedVar *po_Var = m_poVars->m_oVars[oVar.m_ulNumber];

        po_Var->fv_vRead(po_Bits);
        po_Var->m_bUpdated = true;
    }
    m_bUpdated = true;
}

/* 0x004A2D50 */
bool CPersoSlot::fn_bWasVarUpdated(long lVarId)
{
    return m_poVars->fn_poGetVar(lVarId)->fn_bWasUpdated();
}

/* 0x004A2E20 */
void CPersoSlot::fn_vReadVars(CBitReader *po_Bits)
{
    if (m_poVars)
        m_poVars->fn_vRead(po_Bits);
    m_bUpdated = true;
}

/* 0x004A2E40 */
void CPersoSlot::fv_vUpdate(unsigned long ulTime)
{
    if (m_poVars)
    {
        if (m_iState == 1)
            m_poVars->fn_vSendChanged(this, ulTime);
        else if (m_p_stObject)
            m_poVars->fn_vUpdate();
    }
}

/* 0x004A2E70 */
void CPersoSlot::fv_vWriteSection(CNetNumber oVar, CBitWriter *po_Bits)
{
    m_poVars->m_oVars[oVar.m_ulNumber]->fv_vWrite(po_Bits);
}

/* 0x004A2E90 */
CDeadReckoningVar *CPersoSlot::fn_poGetDeadReckoning(unsigned long ulVarId)
{
    return (CDeadReckoningVar *)m_poVars->fn_poGetVar(ulVarId);
}

/* 0x004A2F20 */
void CPersoSlot::fn_vRelease(void)
{
    switch (m_iState)
    {
    case 0:
        fn_vDelete();
        break;
    case 1:
        fn_vDelete();
        break;
    case 4:
        m_p_stObject = NULL;
        delete this;
        break;
    default:
        m_p_stObject = NULL;
        break;
    }
}

/* 0x004A30B0 */
struct tdstEngineObject_ *CPersoSlot::fn_p_stGetObject(void)
{
    return m_p_stObject;
}

/* 0x004A2F40 */
CAlwaysSlot::CAlwaysSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso)
    : CPersoSlot(po_Vars, hPerso), m_p_ucData(NULL), m_uiNbBytes(0)
{
    tdstEngineObject *p_stObject = m_p_stObject;

    m_lAlways = p_stObject->h_StandardGame->otObjectPersonalType - 0x10000;

    HIE_tdxHandleToSuperObject hGenerator = (HIE_tdxHandleToSuperObject)g_stAlways.d_hAlwaysGenerator[m_lAlways];
    CBitWriter           oBits(512);
    unsigned long              ulNbBits = po_Vars->fn_ulGetNbBits();
    MAT_tdstTransformation    *p_stMatrix = hPerso->hLocalMatrix;
    CBitWriter          *po_Bits = NET_fn_poWritePerso(NET_fn_poWriteMatrix(&oBits, *p_stMatrix), hGenerator);

    NET_fn_vWritePieces(po_Bits, ulNbBits, 6);
    po_Vars->fn_vWrite(&oBits);

    CNetGroups oFlags;

    oFlags.m_ulFlags |= 1;

    int iMode = p_stObject->h_Net->cOwner == 9;

    fn_vCreate(fn_otStandardGameGetModelType(fn_p_stGetObject()->h_StandardGame), iMode, oFlags, &oBits);
}

/* 0x004A30F0 */
/* without a generator, a model or a free place there is no object, and the slot only takes what comes for it */
CAlwaysSlot::CAlwaysSlot(unsigned long ulType, unsigned long ulId, CBitReader *po_Bits)
    : CPersoSlot(ulType, ulId, po_Bits), m_p_ucData(NULL), m_uiNbBytes(0)
{
    MAT_tdstTransformation    stMatrix;
    HIE_tdxHandleToSuperObject hGenerator;
    unsigned long              ulNbBits = NET_fn_ulReadPieces(NET_fn_poReadPerso(NET_fn_poReadMatrix(po_Bits, stMatrix), &hGenerator), 6);

    if (ulNbBits > (unsigned long)po_Bits->m_iNbBits)
        NET_fn_vThrowError("Variables longer than their message");
    m_lAlways = -1;
    if (hGenerator == NULL)
        return;
    m_uiNbBytes = (ulNbBits + 7) >> 3;
    m_p_ucData = (unsigned char *)NET_fn_p_vMalloc(m_uiNbBytes);
    po_Bits->fn_vReadAt(m_p_ucData, 0, ulNbBits);
    NET_g_poPersoPort->m_poNewAlways = this;

    HIE_tdxHandleToSuperObject hObject = fn_p_stAllocateAlways(ulType, gp_stDynamicWorld, hGenerator, 0, &stMatrix);

    if (hObject != NULL && hObject->hLinkedObject.p_stCharacter->h_Net != NULL)
    {
        hObject->hLinkedObject.p_stCharacter->h_Net->p_vSharedSlot = this;
        CPersoSlot::fv_vAttach(NULL, hObject->hLinkedObject.p_stCharacter);
    }
    NET_g_poPersoPort->m_poNewAlways = NULL;
}

/* 0x004A3210 */
CAlwaysSlot::~CAlwaysSlot()
{
    if (m_lAlways != -1)
        g_stAlways.d_hAlwaysGenerator[m_lAlways] = 0;
    if (m_p_ucData)
        NET_fn_vFree(m_p_ucData);
}

/* 0x004A3250 */
bool CAlwaysSlot::fv_bDelete(bool bByOwner)
{
    if (m_lAlways != -1)
    {
        g_stAlways.d_hAlwaysGenerator[m_lAlways] = 0;
        m_lAlways = -1;
    }
    else if (m_p_stObject)
        g_stAlways.d_hAlwaysGenerator[m_p_stObject->h_StandardGame->otObjectPersonalType - 0x10000] = 0;
    if (!bByOwner && m_p_stObject)
    {
        if (m_p_stObject->h_Net->lFlags & 8)
            return false;
        fn_vKillAlwaysByPersonalType(m_p_stObject->h_StandardGame->otObjectPersonalType);
    }
    return true;
}

/* 0x004A32C0 */
void CAlwaysSlot::fv_vAttach(CSharedVarList *po_Vars, struct tdstEngineObject_ *p_stObject)
{
    CPersoSlot::fv_vAttach(po_Vars, p_stObject);

    CBitReader oBits(m_p_ucData, m_uiNbBytes);

    fn_vReadVars(&oBits);
    NET_fn_vFree(m_p_ucData);
    m_p_ucData = NULL;
}

/* 0x004A3320 */
CNamedPersoSlot::CNamedPersoSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso) : CPersoSlot(po_Vars, hPerso)
{
    tdstEngineObject *p_stObject = m_p_stObject;
    int               iMode = 0;
    char              szName[16];

    sprintf(szName, "%d", (int)p_stObject->h_StandardGame->otObjectPersonalType);

    CNetGroups oFlags;

    oFlags.m_ulFlags |= 1;
    if (p_stObject->h_Net->cOwner == 9)
        iMode = 1;
    else if ((unsigned char)p_stObject->h_Net->cOwner == NET_fn_lGetPlayerID())
        iMode = 5;
    fn_vCreateNamed(fn_otStandardGameGetModelType(p_stObject->h_StandardGame), iMode, oFlags, szName);
}

/* 0x004A3440 */
bool CNamedPersoSlot::fv_bDelete(bool bByOwner)
{
    return true;
}

/* 0x004A3450 */
CChatPort::CChatPort(void)
{
    NET_g_poChatPort = this;
}

/* 0x004A34A0 */
CChatPort::~CChatPort()
{
    NET_g_poChatPort = NULL;
}

/* 0x004A34C0 */
void CChatPort::fv_vReceive(CBitReader *po_Bits)
{
    char szName[32];
    char szText[256];

    NET_fn_uiReadText(po_Bits, szName, sizeof(szName), 8);
    NET_fn_uiReadText(po_Bits, szText, sizeof(szText), 8);
    CHAT_fn_vAddLine(szName, szText);
}

/* 0x004A3510 */
void CChatPort::fv_vSendText(char *szText)
{
    CTextPort::fv_vSendText(szText);
}
