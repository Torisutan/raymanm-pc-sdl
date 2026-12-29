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
tdstNodeInterpret *FUN_004FFD10(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_RM437)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054F960());
		return p_stTree;
	}
	if (eFuncId == eFunc_RM438)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054F980());
		return p_stTree;
	}
	if (eFuncId == eFunc_RM439)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054F9A0());
		return p_stTree;
	}
	if (eFuncId == eFunc_RM440)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054F9C0());
		return p_stTree;
	}
	if (eFuncId == eFunc_RM441)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054F9E0());
		return p_stTree;
	}
	if (eFuncId == eFunc_RM442)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FA00());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFDE0 */
tdstNodeInterpret *FUN_004FFDE0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Menu_GetFirstWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FA20());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetNextWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FA40());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetPreviousWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FA60());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetLastWindow)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FA80());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Menu_GetNumberOfWindows)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FAA0());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFE90 */
tdstNodeInterpret *FUN_004FFE90(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetOrbit)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FAF0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetBackPage)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FB10());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFEF0 */
tdstNodeInterpret *FUN_004FFEF0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Window_GetStatus)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FB60());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004FFF30 */
tdstNodeInterpret *FUN_004FFF30(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Orbit_GetFirstDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FBB0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetLastDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FC10());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetNextDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FBD0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetPreviousDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FBF0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetCurrentDisc)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FC30());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Orbit_GetNumberOfDiscs)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FC50());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500000 */
tdstNodeInterpret *FUN_00500000(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Disc_GetFirstButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FCB0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetLastButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FD10());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetNextButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FCD0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetPreviousButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FCF0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetCurrentButtonSet)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FD30());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetNumberOfButtonSets)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FD50());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005000D0 */
tdstNodeInterpret *FUN_005000D0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_ButtonSet_GetFirstButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FDB0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetLastButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FE10());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetNextButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FDD0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetPreviousButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FDF0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetCurrentButton)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FE30());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetNumberOfButtons)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0054FE50());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005001A0 */
tdstNodeInterpret *FUN_005001A0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_ButtonSet_GetStartAngle)
	{
		M_Full_GetSetParam_Float(p_stValue, FUN_00550DE0());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005001E0 */
tdstNodeInterpret *FUN_005001E0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetType)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_00550E10());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetFather)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_00550E20());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetStatus)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_00550E00());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetData)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_00550E30());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005002E0 */
tdstNodeInterpret *FUN_005002E0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, FUN_00550150());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, FUN_00550160());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Disc_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, FUN_00550170());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetName)
	{
		M_Full_GetSetParam_String(p_stValue, FUN_00550180());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Button_GetDescription)
	{
		M_Full_GetSetParam_String(p_stValue, FUN_00550190());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500390 */
tdstNodeInterpret *FUN_00500390(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Page_GetCameraWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, FUN_005501A0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetTargetWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, FUN_005501B0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetCenterWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, FUN_005501C0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Page_GetSideWP)
	{
		M_Full_GetSetParam_WayPoint(p_stValue, FUN_005501D0());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005004E0 */
tdstNodeInterpret *FUN_005004E0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetIconBasePoint)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, FUN_00550E40());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetTopLeftCorner)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, FUN_00550E70());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_Window_GetBottomRightCorner)
	{
		M_Full_GetSetParam_p_stVertex(p_stValue, FUN_00550E80());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500270 */
tdstNodeInterpret *FUN_00500270(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Button_GetStatusFlag)
	{
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, FUN_00550E50(M_ORB_lNumber(stParam)));
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500420 */
tdstNodeInterpret *FUN_00500420(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_ORB_Disc_GetSkin)
	{
		M_Full_GetSetParam_Perso(p_stValue, FUN_005501F0());
		return p_stTree;
	}
	if (eFuncId == eFunc_ORB_ButtonSet_GetSeparator)
	{
		M_Full_GetSetParam_Perso(p_stValue, FUN_00550200());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}
