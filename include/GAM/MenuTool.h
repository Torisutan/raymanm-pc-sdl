/* GAM/MenuTool.h -- the front end's actors, variables and icons for the engine's own entries there. */
#ifndef GAM_MENUTOOL_H
#define GAM_MENUTOOL_H

tdstEngineObject *GAM_fn_p_stFindMenuActor(const char *szName);
double GAM_fn_xGetMenuVariable(tdstEngineObject *p_stActor, unsigned char ucVariable);
void GAM_fn_vSetMenuElement(tdstEngineObject *p_stActor, unsigned char ucVariable, int iIndex, int lValue);
void GAM_fn_vSetMenuVariable(tdstEngineObject *p_stActor, unsigned char ucVariable, int lValue);
unsigned char GAM_fn_bMakeMenuIcon(struct GLI_tdstMaterial_ *p_stIcon, char *szTexture);

#endif
