#include "CPA_std.h"
#include <windows.h>
#include "gam/actions/3ddata.h"
#include "GAM/ToolCam.h"
#include "GAM/ErrGame.h"
#include "AGO/AGO_pub.h"
#include "GLI/send.h"
#include "GAM/DspFix.h"
#include "GAM/GameDisp.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_UDraw.h"
#include "GLI/watrplan.h"
#include "IPO/IPO_RLI.h"
#include "MOR/u_morph.h"
#include "SCT/SectExt.h"
#include "SHW/ShwFunct.h"
#include "ERM/Specif/cpaer.h"

extern unsigned long SCT_g_ulDisplayingAgos;   /* 0x0076619C */

extern unsigned char g_ucDebugCamera;

/* 0x00442520 */
void GAM_fn_vCheckIfDebugCamera(HIE_tdstSuperObject** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}

extern unsigned char g_bInGameMenu;
char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex);

/* 0x00442540 */
void fn_vDisplayAll(unsigned char _ucViewPortIndex)
{
    tdstNodeCamera *p_stNodeCamera;
    int i;
    int j;
    struct tdstCineinfo_ *h_CineInfo;

    if (g_stEngineStructure.h_DbgCamCharacter && !g_ucDebugCamera && _ucViewPortIndex)
        return;
    GLI_vUpdateEffectData(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
    CAM_fn_vActualizeAViewport(_ucViewPortIndex);
    GAM_MultiVP_fn_bWriteFrameToViewPort(_ucViewPortIndex);
    GAM_MultiVP_fn_vDisplayAllInOneViewPort(_ucViewPortIndex);
    if (g_ucDebugCamera && !_ucViewPortIndex)
    {
        j = 0;
        LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
        {
            h_CineInfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
            if (CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                j++;
            if (j == g_ucDebugCamera && CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                ;
        }
    }
    if (g_ucDebugCamera)
        FUN_0040E390(0, 0, 0, 0);
    GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice);
}

/* 0x00442640 */
char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex)
{
    MTH3D_tdstVector stAbsolutePositionOfCamera;
    BOOL bWriteEnabled;
    HIE_tdstSuperObject *hSprObjCamera;
    HIE_tdstSuperObject *hCamCurrentSector;

    GLD_bBeginWriteToDevice(g_stEngineStructure.hGLDDevice);
    FUN_004141A0();
    if (!GLD_bRequestWriteToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], &bWriteEnabled))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPort);
        return 0;
    }
    if (bWriteEnabled)
    {
        GEO_fn_vMorphAddInMainLoop();
        hSprObjCamera = CAM_fn_hGetActiveCamera(_ucIndex);
        POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSprObjCamera), &stAbsolutePositionOfCamera);
        hCamCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo));
        CAM_fn_vApplyTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
        fn_vSendBackGroundColor(hCamCurrentSector);
        FUN_00402EA0(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        IPO_fn_vFrameInitForRLITables();
        SHW_fn_vInitShadowCounter();
        SCT_fn_vSendSectorWhereIAmToViewportWithMirror(&stAbsolutePositionOfCamera, g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], hCamCurrentSector, g_stEngineStructure.ulDisplayMode);
        IPO_fn_vFrameEndForRLITables();
        CAM_fn_vRestoreTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
        if (g_bInGameMenu)
            FUN_00402EA0(&g_stEngineStructure.a_stFixViewportAttr[_ucIndex]);
        else
            fn_bDisplaySky(hCamCurrentSector, hSprObjCamera, &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice);
        return 1;
    }
    return -1;
}

/* 0x00442880 */
void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex)
{
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    if (!GLD_bWriteToViewportFinished(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex]))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
    }
    SCT_g_ulDisplayingAgos = 1;
    if (_ucIndex == 0)
        AGO_vProcessAllParts(&g_stEngineStructure.a_stViewportAttr[0]);
    else
        AGO_vReDisplayAllParts(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    SCT_g_ulDisplayingAgos = 0;
    GLI_xSendListToViewport(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    fn_vDisplayFix(_ucIndex);
    CAM_vDisplayInfo();
}
