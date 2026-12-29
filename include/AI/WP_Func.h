#include "MTH/MTH3D.h"
#include "AI/WP_Handl.h"

#if defined(__cplusplus)
extern "C"
{
#endif


#if !defined(ONLY_TYPES)
#ifdef _WP_D_DEFINE_WAYPOINTS_

#if !defined (__WP_WAYPOINTS_FUNCTIONS_PROTOS__)
#define __WP_WAYPOINTS_FUNCTIONS_PROTOS__


#if defined(AI_USE_SCRIPT)
SCR_tde_Anl_ReturnValue WP_fne_WayPoint_ScriptCallBackLoad(SCR_tdst_File_Description *,char *,char **, SCR_tde_Anl_Action);
SCR_tde_Anl_ReturnValue WP_fne_WayPoint_ScriptSubSectionCallBackLoad(SCR_tdst_File_Description *,char *,char **, SCR_tde_Anl_Action);
SCR_tdst_Link_Value* WP_fnh_WayPoint_GetLoaded(char*);
#endif

#if defined(AI_USE_SCRIPT)
void WP_fnv_WayPoint_InitLinkTable(void);
void WP_fnv_WayPoint_CloseLinkTable(void);

WP_tdhWayPoint WP_fnh_WayPoint_GetHandleFromLinkTable(SCR_tdst_Link_Value*);
#endif

#endif

#endif


#endif

#if defined(__cplusplus)
}
#endif
