#include "COL/COL.h"
#include "AI.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "GAM.h"
#include "GAM/Always.h"
#include "GAM/Objinit.h"
#include "SPO.h"
#include "ORB/ORBApi.h"

#define M_ORB_lNumber(stValue) ((stValue).eType == 8 ? (long)(stValue).uParam.xValue : (stValue).uParam.lValue)

/* 0x004FFD10 */
tdstNodeInterpret *fn_p_stORBMenuGetCurrentFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Menu_GetCurrentPage)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentPage());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetCurrentWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentWindow());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetCurrentOrbit)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentOrbit());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetCurrentDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetCurrentButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetCurrentButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetCurrentButton());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFDE0 */
tdstNodeInterpret *fn_p_stORBMenuWindowFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Menu_GetFirstWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetFirstWindow());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetNextWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetNextWindow());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetPreviousWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetPreviousWindow());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetLastWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetLastWindow());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetNumberOfWindows)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lMenuGetNumberOfWindows());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFE90 */
tdstNodeInterpret *fn_p_stORBPageFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetOrbit)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lPageGetOrbit());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetBackPage)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lPageGetBackPage());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFEF0 */
tdstNodeInterpret *fn_p_stORBWindowGetStatusFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Window_GetStatus)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lWindowGetStatus());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFF30 */
tdstNodeInterpret *fn_p_stORBOrbitFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Orbit_GetFirstDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetFirstDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetLastDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetLastDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetNextDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetNextDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetPreviousDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetPreviousDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetCurrentDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetCurrentDisc());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetNumberOfDiscs)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lOrbitGetNumberOfDiscs());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500000 */
tdstNodeInterpret *fn_p_stORBDiscFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Disc_GetFirstButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetFirstButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetLastButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetLastButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetNextButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetNextButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetPreviousButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetPreviousButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetCurrentButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetCurrentButtonSet());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetNumberOfButtonSets)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lDiscGetNumberOfButtonSets());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005000D0 */
tdstNodeInterpret *fn_p_stORBButtonSetFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_ButtonSet_GetFirstButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetFirstButton());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetLastButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetLastButton());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetNextButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetNextButton());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetPreviousButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetPreviousButton());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetCurrentButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetCurrentButton());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetNumberOfButtons)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonSetGetNumberOfButtons());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005001A0 */
tdstNodeInterpret *fn_p_stORBButtonSetGetStartAngleFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_ButtonSet_GetStartAngle)
	{
		M_Full_GetSetParam_Float(p_stValue, ORB_fn_xButtonSetGetStartAngle());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005001E0 */
tdstNodeInterpret *fn_p_stORBButtonFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetType)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonGetType());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetFather)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonGetFather());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetStatus)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonGetStatus());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetData)
	{
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonGetData());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005002E0 */
tdstNodeInterpret *fn_p_stORBNameFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, ORB_fn_szPageGetName());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, ORB_fn_szWindowGetName());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, ORB_fn_szDiscGetName());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, ORB_fn_szButtonGetName());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetDescription)
	{
		M_Full_GetSetParam_String(p_stValue, ORB_fn_szButtonGetDescription());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500390 */
tdstNodeInterpret *fn_p_stORBPageWayPointFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetCameraWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, ORB_fn_hPageGetCameraWP());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetTargetWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, ORB_fn_hPageGetTargetWP());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetCenterWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, ORB_fn_hPageGetCenterWP());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetSideWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, ORB_fn_hPageGetSideWP());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005004E0 */
tdstNodeInterpret *fn_p_stORBVectorFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetIconBasePoint)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, ORB_fn_p_stButtonGetIconBasePoint());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetTopLeftCorner)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, ORB_fn_p_stWindowGetTopLeftCorner());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetBottomRightCorner)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, ORB_fn_p_stWindowGetBottomRightCorner());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500270 */
tdstNodeInterpret *fn_p_stORBButtonGetStatusFlagFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetStatusFlag)
	{
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, ORB_fn_lButtonGetStatusFlag(M_ORB_lNumber(stParam)));
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500420 */
tdstNodeInterpret *fn_p_stORBPersoFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Disc_GetSkin)
	{
		M_Full_GetSetParam_Perso(p_stValue, ORB_fn_hDiscGetSkin());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetSeparator)
	{
		M_Full_GetSetParam_Perso(p_stValue, ORB_fn_hButtonSetGetSeparator());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}
