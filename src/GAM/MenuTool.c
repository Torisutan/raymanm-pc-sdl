/* What the engine's own entries in the front end use (MenuLan.c, MenuHidden.c): the actors of its scripts, their variables, icons */
#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "AI/DsgMem.h"
#include "GAM/MenuTool.h"
#include "GAM/Micros.h"
#include "GAM/ObjType.h"
#include "GLI/mater_st.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Tex.h"
#include "ORB/ORBApi.h"
#include <string.h>

tdstEngineObject *GAM_fn_p_stFindMenuActor(const char *szName)
{
    HIE_tdxHandleToSuperObject hChild;
    tdstEngineObject          *p_stActor;
    char                      *szActor;
    int                        i;

    HIE_M_ForEachChildOf(gp_stDynamicWorld, hChild, i)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            continue;
        p_stActor = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(hChild);
        if (M_ObjectGetPersonalType(p_stActor) >= C_AlwaysObjectType)       /* made while the game runs: has no name */
            continue;
        szActor = fn_szFindPersonalTypeNameOfPersonalType(M_ObjectGetPersonalType(p_stActor));
        if (szActor != NULL && strcmp(szActor, szName) == 0)
            return p_stActor;
    }
    return NULL;
}

double GAM_fn_xGetMenuVariable(tdstEngineObject *p_stActor, unsigned char ucVariable)
{
    tdstGetSetParam stValue;

    fn_ucGetDsgVar(ucVariable, 0, p_stActor->h_Brain->p_stMind, &stValue);
    return stValue.eType == E_vt_Float ? stValue.uParam.xValue : (double)stValue.uParam.lValue;
}

void GAM_fn_vSetMenuElement(tdstEngineObject *p_stActor, unsigned char ucVariable, int iIndex, int lValue)
{
    tdstGetSetParam stValue;

    stValue.eType = E_vt_Integer;
    stValue.uParam.lValue = lValue;
    fn_ucSetDsgVar(ucVariable, (unsigned char)iIndex, p_stActor->h_Brain->p_stMind, &stValue);
}

void GAM_fn_vSetMenuVariable(tdstEngineObject *p_stActor, unsigned char ucVariable, int lValue)
{
    GAM_fn_vSetMenuElement(p_stActor, ucVariable, 0, lValue);
}

unsigned char GAM_fn_bMakeMenuIcon(struct GLI_tdstMaterial_ *p_stIcon, char *szTexture)
{
    struct GLI_tdstMaterial_ *p_stModel = (struct GLI_tdstMaterial_ *)ORB_fn_hButtonGetIcon();
    struct GLI_tdstTexture_  *p_stTexture = GLI_fn_p_stFindTexture(szTexture);

    if (p_stModel == NULL || p_stTexture == NULL)
        return 0;
    *p_stIcon = *p_stModel;
    p_stIcon->a_stMultiMaterial[0].pst_Texture = p_stTexture;
    return 1;
}
