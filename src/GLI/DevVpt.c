#include "GLI/Specif/PC_DevVpt.h"
#include "GAM.h"
#include "GLD/ErrGLD.h"

#include "GLD/Specif/DevVpt.h"
#include "GLD/Specif/MacroGLD.h"
#include "GLI/Specif/PC_Device.h"

GLD_tdpstDevice g_pstGLDDevices[ C_NB_MAX_DEVICES ];

unsigned char g_ucGLDModuleId = C_ucModuleNotInitialized;

static unsigned short GLD_gs_wTimerForSmoothSyncro = 0xBEEFu;

/* GLD_RenderingCounter: frame counter; its address goes to the renderer. */
unsigned int         GLD_RenderingCounter = 0;
unsigned int         GLI_g_ulFrameLength = 0;
int                  GLI_gs_lBackGroundColor = 0;
static unsigned char g_ucDftSynchro = 0;
static float         GLD_g_fTimerRatio = 0;
static unsigned int  GLD_PC_s_bSmoothWaitArmed = 0;
static unsigned int GLD_PC_s_ulSmoothWaitFrames = 0;

#include "GLI/Specif/PC_DevInfo.h"
tdstGliCaps GLI_g_stCaps;

static unsigned char g_ucSynchroLowLimit = 70;

#include "GLI/DevVpt.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/u_Draw.h"
#include <stdlib.h>
#include <string.h>

static int     fn_bGetVPHandle( GLD_tdhDevice, GLD_tdhViewport * );

/* 0x0040CD80 */
void GLD_vCloseErr(void)
{
    GLD_bReleaseViewportAndDevice(0, 0);
    exit(-4);
}

/* 0x0040CDA0 */
int GLD_fn_bInitGLD(void)
{
    int           iSlot;
    GLD_tdpstDevice *ppDeviceTable;

    Erm_fn_vSetCallBackForExit(GLD_vCloseErr);

    if (g_ucGLDModuleId == C_ucModuleNotInitialized) {
        g_ucGLDModuleId = Erm_fn_ucInitErrMsg();
    }

    Mmg_fn_v_InitMmg(g_ucGLDModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, 0);

    ppDeviceTable = g_pstGLDDevices;
    for (iSlot = 0; iSlot < C_NB_MAX_DEVICES; iSlot++) {
        ppDeviceTable[iSlot] = NULL;
    }

    if ((short)TMR_fn_wInitLibrary() == C_wTimerError) {
        Erm_M_UpdateLastError(GLD, C_ucErmDefaultChannel, E_uwGLD_CD_InitTimerLibFailed, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, _szPersonalMsg_);
        return 0;
    }

    GLD_PC_fn_vRestartFrameTimer();
    return 1;
}

/* 0x0040CE40 */
int GLD_bIsDeviceHandleValid(GLD_tdhDevice hDev)
{
    if (hDev >= 0 && hDev < C_NB_MAX_DEVICES) {
        return g_pstGLDDevices[hDev] != 0;
    }
    return FALSE;
}

/* 0x0040CE70 */
GLD_tdstViewport * GLD_pGetViewport(GLD_tdhDevice hDev, GLD_tdhViewport hOldVP)
{
    GLD_tdpstDevice p_stDevice = g_pstGLDDevices[hDev];
    return p_stDevice->pstViewports[hOldVP];
}

/* 0x0040CE90 */
GLD_tdstDevice * GLD_pGetDevice(GLD_tdhDevice hDev)
{
    return g_pstGLDDevices[hDev];
}

/* 0x0040CEA0 */
int GLD_bClearDevice(short hDev)
{
    return GLD_bClearDeviceWithChoice(hDev, 3);
}

/* 0x0040CEF0 */
int GLD_bClearViewportWithChoice(GLD_tdhDevice hDev_unused, GLD_tdhViewport hViewport_unused, short choice)
{
    GLI_DRV_vClearDevice(choice & 2, choice & 1, GLI_gs_lBackGroundColor);
    return 1;
}

/* 0x0040CEB0 */
int GLD_bClearDeviceWithChoice(GLD_tdhDevice hNotUsed, short choice)
{
    GLI_DRV_vClearDevice(choice & 2, choice & 1, 0);
    return TRUE;
}

/* 0x0040CF20 */
int GLD_bCreateDevice(GLD_tdstDeviceAttributes *pstDevAttrib, short *p_hDev)
{
    short          sScan;
    GLD_tdpstDevice pDevice;
    unsigned char  ucChannel;
    static  int   bFirstTime = TRUE;

    if ( bFirstTime )
    {
        if ( !GLD_fn_bInitGLD() )
            return FALSE;
        bFirstTime = FALSE;
    }

    if (pstDevAttrib->bFullScreen != 0) {
        for (sScan = 0; sScan < C_NB_MAX_DEVICES; sScan++) {
            GLD_tdstDevice *p_stExistingDev = g_pstGLDDevices[sScan];
            if (p_stExistingDev != NULL &&
                p_stExistingDev->stDevAttrib.bFullScreen != 0) {
                pstDevAttrib->bFullScreen = 0;
                break;
            }
        }
    }

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));
    pDevice = (GLD_tdpstDevice)fn_p_vGenAlloc(sizeof(GLD_tdstDevice), Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));

    memset(pDevice, 0, sizeof(GLD_tdstDevice));

    pstDevAttrib->dwWidth  = pstDevAttrib->dwFullScreenModeX;
    pstDevAttrib->dwHeight = pstDevAttrib->dwFullScreenModeY;

    {
        GLD_PC_lFindFreeDeviceHandle(p_hDev);
    }

    g_pstGLDDevices[*p_hDev] = pDevice;

    pstDevAttrib->xInvPixelDimensionX = 0.0003125f;
    pstDevAttrib->xInvPixelDimensionY = 0.0003125f;
    pstDevAttrib->p_cVirtualScreen    = NULL;
    pstDevAttrib->lPitch              = -1;

    memcpy(&pDevice->stDevAttrib, pstDevAttrib, sizeof(GLD_tdstDeviceAttributes));

    pDevice->lWriteInProgress   = 0;
    pDevice->a7_dwPCReserved[6] = 0;

    return 1;
}

/* 0x0040D020 */
int GLD_PC_lFindFreeDeviceHandle(short *p_hDev)
{
    short sSlot;

    for (sSlot = 0; sSlot < C_NB_MAX_DEVICES; sSlot++) {
        if (g_pstGLDDevices[sSlot] == NULL) {
            *p_hDev = sSlot;
            return 1;
        }
    }
    *p_hDev = -1;
    return 0;
}

/* The interface is 4:3, in the middle of the screen: where a place of the screen lies in it. With several players each has the part
   of the one interface that belongs to the own viewport. */
void GLD_fn_vGetInterfacePlace(int iScreenWidth, int iScreenHeight, int *p_iLeft, int *p_iTop, int *p_iWidth, int *p_iHeight)
{
    int iWidth = iScreenWidth, iHeight = iScreenHeight;

    if (iScreenWidth * 3 > iScreenHeight * 4)
        iWidth = iScreenHeight * 4 / 3;
    else if (iScreenWidth * 3 < iScreenHeight * 4)
        iHeight = iScreenWidth * 3 / 4;
    *p_iLeft = (iScreenWidth - iWidth) / 2 + *p_iLeft * iWidth / iScreenWidth;
    *p_iTop = (iScreenHeight - iHeight) / 2 + *p_iTop * iHeight / iScreenHeight;
    *p_iWidth = *p_iWidth * iWidth / iScreenWidth;
    *p_iHeight = *p_iHeight * iHeight / iScreenHeight;
}

/* the interface's part of a player's viewport */
void GLD_fn_vGetInterfacePlaceOfViewport(const GLD_tdstViewportAttributes *p_stViewAttrib, int *p_iLeft, int *p_iTop, int *p_iWidth, int *p_iHeight)
{
    GLD_tdpstDevice p_stDev = GLD_pGetDevice(0);

    *p_iLeft = p_stViewAttrib->dwLeftInPixForClip;
    *p_iTop = p_stViewAttrib->dwTopInPixForClip;
    *p_iWidth = p_stViewAttrib->dwWidth;
    *p_iHeight = p_stViewAttrib->dwHeight;
    GLD_fn_vGetInterfacePlace(p_stDev->stDevAttrib.dwWidth, p_stDev->stDevAttrib.dwHeight, p_iLeft, p_iTop, p_iWidth, p_iHeight);
}

/* 0x0040D050 */
void fn_vUpdateViewportSizesInPixels( GLD_tdstDevice *p_stDev, GLD_tdstViewport *p_stVP )
{

    int    iLeft, iTop, iRight, iBottom, iClipLeft, iClipRight, iClipTop, iClipBottom, iWidth, iHeight;
    iWidth = 1 + (p_stVP->stViewAttrib.dwWidthInPercent * (p_stDev->stDevAttrib.dwWidth-1)) / 100;
    iHeight = 1 + (p_stVP->stViewAttrib.dwHeightInPercent * (p_stDev->stDevAttrib.dwHeight-1)) / 100;

    p_stVP->stViewAttrib.dwWidth  = iWidth;
    p_stVP->stViewAttrib.dwHeight = iHeight;
    p_stVP->stViewAttrib.iOffsetPosX -= p_stVP->stViewAttrib.iInterfacePosX;
    p_stVP->stViewAttrib.iOffsetPosY -= p_stVP->stViewAttrib.iInterfacePosY;

    p_stVP->stViewAttrib.dwTopInPixForClip = 0;
    p_stVP->stViewAttrib.dwLeftInPixForClip = 0;
    p_stVP->stViewAttrib.dwBottomInPixForClip = iHeight - 1;
    p_stVP->stViewAttrib.dwRightInPixForClip = iWidth - 1;

    iLeft = p_stVP->stViewAttrib.dwLeftInPixForClip + p_stVP->stViewAttrib.iOffsetPosX;
    iRight = p_stVP->stViewAttrib.dwRightInPixForClip + p_stVP->stViewAttrib.iOffsetPosX;
    iTop = p_stVP->stViewAttrib.dwTopInPixForClip + p_stVP->stViewAttrib.iOffsetPosY;
    iBottom = p_stVP->stViewAttrib.dwBottomInPixForClip + p_stVP->stViewAttrib.iOffsetPosY;

    if((iRight < 0) || (iLeft > (int) (p_stDev->stDevAttrib.dwWidth - 1)))
        p_stVP->stViewAttrib.dwLeftInPixForClip = p_stVP->stViewAttrib.dwRightInPixForClip = 0;
    else if((iBottom < 0) || (iTop > (int) (p_stDev->stDevAttrib.dwHeight-1)))
        p_stVP->stViewAttrib.dwTopInPixForClip = p_stVP->stViewAttrib.dwBottomInPixForClip = 0;
    else
    {
        if(iLeft < 0)
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = 0;
            p_stVP->stViewAttrib.dwRightInPixForClip = iRight;
        }
        else if(iRight > (int) (p_stDev->stDevAttrib.dwWidth - 1))
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = iLeft;
            p_stVP->stViewAttrib.dwRightInPixForClip = p_stDev->stDevAttrib.dwWidth - 1;
        }
        else
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = iLeft;
            p_stVP->stViewAttrib.dwRightInPixForClip = iRight;
        }
        if(iTop < 0)
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = 0;
            p_stVP->stViewAttrib.dwBottomInPixForClip = iBottom;
        }
        else if(iBottom > (int) (p_stDev->stDevAttrib.dwHeight - 1))
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = iTop;
            p_stVP->stViewAttrib.dwBottomInPixForClip = p_stDev->stDevAttrib.dwHeight - 1;
        }
        else
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = iTop;
            p_stVP->stViewAttrib.dwBottomInPixForClip = iBottom;
        }
    }

    iClipTop = (iHeight * p_stVP->stViewAttrib.dwClipTopInPerMille) / 1000;
    iClipBottom = (iHeight * p_stVP->stViewAttrib.dwClipBottomInPerMille) / 1000;
    iClipLeft = (iWidth * p_stVP->stViewAttrib.dwClipLeftInPerMille) / 1000;
    iClipRight = (iWidth * p_stVP->stViewAttrib.dwClipRightInPerMille) / 1000;
    iClipTop += iTop;
    iClipBottom += iTop;
    iClipLeft += iLeft;
    iClipRight += iLeft;

    if(iClipLeft < 0)
        iClipLeft = 0;
    if(iClipTop < 0)
        iClipTop = 0;

    if(iClipRight > (int) (p_stDev->stDevAttrib.dwWidth))
        iClipRight = (p_stDev->stDevAttrib.dwWidth);
    if(iClipBottom > (int) (p_stDev->stDevAttrib.dwHeight))
        iClipBottom = (p_stDev->stDevAttrib.dwHeight);

    p_stVP->stViewAttrib.dwClipTopInPix = iClipTop;
    p_stVP->stViewAttrib.dwClipBottomInPix = iClipBottom;
    p_stVP->stViewAttrib.dwClipLeftInPix = iClipLeft;
    p_stVP->stViewAttrib.dwClipRightInPix = iClipRight;

    p_stVP->stViewAttrib.iInterfacePosX = p_stVP->stViewAttrib.iInterfacePosY = 0;
    if (p_stVP->stViewAttrib.bInterface)    /* the drawing is still cut at the whole place */
    {
        GLD_fn_vGetInterfacePlace(p_stDev->stDevAttrib.dwWidth, p_stDev->stDevAttrib.dwHeight,
            &iLeft, &iTop, &iWidth, &iHeight);
        p_stVP->stViewAttrib.iInterfacePosX = iLeft - p_stVP->stViewAttrib.iOffsetPosX;
        p_stVP->stViewAttrib.iInterfacePosY = iTop - p_stVP->stViewAttrib.iOffsetPosY;
        p_stVP->stViewAttrib.dwWidth = iWidth;
        p_stVP->stViewAttrib.dwHeight = iHeight;
        p_stVP->stViewAttrib.iOffsetPosX = iLeft;
        p_stVP->stViewAttrib.iOffsetPosY = iTop;
    }

    p_stVP->bIsLocked = 0;

    p_stVP->stViewAttrib.dwLeftInPix   = p_stVP->stViewAttrib.dwTopInPix = 0;
    p_stVP->stViewAttrib.dwRightInPix  = p_stVP->stViewAttrib.dwWidth;
    p_stVP->stViewAttrib.dwBottomInPix = p_stVP->stViewAttrib.dwHeight;
}

/* 0x0040D210 */
int GLD_bGetDeviceAttributes(GLD_tdhDevice hDev, GLD_tdpstDeviceAttributes pstDevAttrib)
{
    GLD_tdpstDevice p_stDev;

    p_stDev = GLD_pGetDevice(hDev);
    if (p_stDev == NULL) {
        return 0;
    }
    memcpy(pstDevAttrib, &p_stDev->stDevAttrib, sizeof(GLD_tdstDeviceAttributes));
    return 1;
}

/* 0x0040D3F0 */
int GLD_bGetViewportAttributes(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP, GLD_tdpstViewportAttributes pstViewAttrib)
{
    GLD_tdhDevice hDev;
    GLD_tdhViewport hOldVP;
    GLD_tdpstViewport pstView;

    hDev = M_GLD_ParentDeviceHandle(hVP);
    hOldVP = M_GLD_OldViewportHandle(hVP);
    pstView = GLD_pGetViewport(hDev, hOldVP);
    pstView->stViewAttrib.lPitch = -1;
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(GLD_tdstViewportAttributes));
    return 1;
}

/* 0x0040D460 */
int GLD_bBeginWriteToDevice(GLD_tdhDevice hNotUsed)
{
    return GLI_fn_lBeginWrite();
}

/* 0x0040D470 */
int GLD_bEndWriteToDevice(GLD_tdhDevice hNotUsed)
{
    return TRUE;
}

/* 0x0040D480 */
int GLD_bRequestWriteToViewport(GLD_tdhDevice hNotUsed,
                                          GLD_tdhViewport hVP,
                                          GLD_tdpstViewportAttributes pstViewAttrib,
                                          int *pbCanWrite)
{
    GLD_tdhDevice       hDev;
    GLD_tdhViewport     hOldVP;
    GLD_tdpstDevice     p_stDev;
    GLD_tdpstViewport   pstView;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);

    *pbCanWrite = TRUE;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(GLD_tdstViewportAttributes));

    p_stDev->lWriteInProgress = 1;
    GLI_vSetScissors(pstViewAttrib);
    GLI_fn_lSetViewMatrix(((GLI_tdstSpecificAttributesFor3D *)pstViewAttrib->p_vSpecificToXD)->p_stCam);

    return TRUE;
}

/* 0x0040D260 */
int GLD_bCreateViewport(GLD_tdhDevice  hDev,
                                  GLD_tdpstViewportAttributes pstViewAttrib,
                                  GLD_tdhViewport *p_hVP)
{

    GLD_tdpstDevice  p_stDev;
    GLD_tdpstViewport pstView;
    GLD_tdhViewport  hOldVP;

    p_stDev = GLD_pGetDevice((short)hDev);
    if (!fn_bGetVPHandle(hDev, &hOldVP)) {
        *p_hVP = -1;
        memset(pstViewAttrib, 0xCC, sizeof(GLD_tdstViewportAttributes));
        Erm_M_UpdateLastError(GLD, C_ucErmDefaultChannel, E_uwGLD_CRV_MaxNumberReached, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, _szPersonalMsg_);
        return 0;
    }

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic,Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));
    pstView = (GLD_tdpstViewport)fn_p_vGenAlloc(
                  sizeof(GLD_tdstViewport), Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));
    if (!pstView) {
        *p_hVP = -1;
        memset(pstViewAttrib, 0xCC, sizeof(GLD_tdstViewportAttributes));
        return 0;
    }

    memset(pstView, 0, sizeof(GLD_tdstViewport));
    memcpy(&pstView->stViewAttrib, pstViewAttrib, sizeof(GLD_tdstViewportAttributes));

    fn_vUpdateViewportSizesInPixels(p_stDev, pstView);

    pstView->stViewAttrib.dwInitialHeight = pstView->stViewAttrib.dwHeight;
    pstView->stViewAttrib.dwInitialWidth = pstView->stViewAttrib.dwWidth;

    pstView->stViewAttrib.p_vSpecificToXD = NULL;
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    pstView->stViewAttrib.lPitch = -1;
    pstView->bIsLocked = 0;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(GLD_tdstViewportAttributes));

    g_pstGLDDevices[hDev]->pstViewports[hOldVP] = pstView;

    *p_hVP = M_GLD_NewViewportHandleFromOld(hDev, hOldVP);
    return 1;
}

static int fn_bGetVPHandle( GLD_tdhDevice hDev, GLD_tdhViewport *phVP )
{
    GLD_tdhViewport   hVP;
    GLD_tdpstDevice   pstDevice;

    pstDevice = GLD_pGetDevice(hDev);

    for ( hVP=0; hVP < C_NB_MAX_VPT_IN_DEV; hVP++ )
    {
        if ( !(pstDevice->pstViewports)[ hVP ] )
        {
            *phVP = hVP;
            return 1;
        }
    }

    *phVP = -1;
    return 0;
}

/* 0x0040D510 */
int GLD_bWriteToViewportFinished(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice   hDev;
    GLD_tdpstDevice p_stDev;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    p_stDev->lWriteInProgress = 0;
    return TRUE;
}

/* 0x0040D540 */
void GLD_PC_fn_vRestartFrameTimer(void)
{
    if (GLD_gs_wTimerForSmoothSyncro == 0xBEEFu) {
        unsigned int ulFrequency;

        GLD_gs_wTimerForSmoothSyncro = TMR_fn_wCreateTimer(1);
        TMR_fn_wGetTimerFrequency(GLD_gs_wTimerForSmoothSyncro, &ulFrequency);
        GLD_g_fTimerRatio = 1000.0f / (double)ulFrequency;
    }

    GLD_PC_s_ulSmoothWaitFrames = 0;
    GLD_PC_s_bSmoothWaitArmed = 0;
    TMR_fn_wResetTimer((short)GLD_gs_wTimerForSmoothSyncro);
    TMR_fn_wStartTimer((short)GLD_gs_wTimerForSmoothSyncro);
}

/* 0x0040D5C0 */
int GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev, enum Synchro eSynchro)
{
    GLD_RenderingCounter++;
    GLI_DRV_vFlipDevice();
    TMR_fn_wResetTimer((short)GLD_gs_wTimerForSmoothSyncro);
    TMR_fn_wStartTimer((short)GLD_gs_wTimerForSmoothSyncro);
    return 1;
}

/* 0x0040D6A0 */
int GLD_bDeleteViewport(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice       hDev;
    GLD_tdhViewport     hOldVP;
    GLD_tdpstDevice     p_stDev;
    GLD_tdpstViewport   pstView;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);

    memset(pstView, 0xCC, sizeof(GLD_tdstViewport));

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));
    fn_vGenFree(pstView, Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));

    p_stDev->pstViewports[hOldVP] = NULL;

    return TRUE;
}

/* 0x0040D610 */
int GLD_bSetViewportPosition(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP, GLD_tdpstViewportAttributes pstViewAttrib)
{
    GLD_tdhDevice     hDev;
    GLD_tdhViewport   hOldVP;
    GLD_tdpstDevice   p_stDev;
    GLD_tdpstViewport pstView;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);
    memset(pstView, 0, sizeof(GLD_tdstViewport));
    memcpy(&pstView->stViewAttrib, pstViewAttrib, sizeof(GLD_tdstViewportAttributes));
    fn_vUpdateViewportSizesInPixels(p_stDev, pstView);
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    pstView->stViewAttrib.lPitch = -1;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(GLD_tdstViewportAttributes));
    return 1;
}

/* 0x0040D750 */
int GLD_bDeleteDevice(short hDev)
{
    GLD_tdpstDevice pDevice;
    GLD_tdhViewport hVP;

    pDevice = GLD_pGetDevice(hDev);

    for (hVP = 0; hVP < C_NB_MAX_VPT_IN_DEV; hVP++) {
        if (pDevice->pstViewports[hVP]) {
            memset(pDevice->pstViewports[hVP], 0xCC, sizeof(GLD_tdstViewport));
            pDevice->pstViewports[hVP] = NULL;
        }
    }

    memset(pDevice, 0xCC, sizeof(GLD_tdstDevice));

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));
    fn_vGenFree(pDevice, Mmg_fn_ucGiveChannelId(Mmg_fn_ulGetCurrentThreadId(), 0));

    g_pstGLDDevices[hDev] = NULL;
    return 1;
}

/* 0x0040D8F0 */
int GLD_bGiveSpecificAttributesToViewport(GLD_tdhDevice hNotUsed,
                                                    GLD_tdhViewport hVP,
                                                    void          *p_vSpecAttrib)
{
    GLD_tdhDevice   hDev;
    GLD_tdhViewport hOldVP;
    GLD_tdpstViewport pstView;

    hDev = M_GLD_ParentDeviceHandle(hVP);

    hOldVP = M_GLD_OldViewportHandle(hVP);
    pstView = (GLD_tdpstViewport)GLD_pGetViewport(hDev, hOldVP);
    pstView->stViewAttrib.p_vSpecificToXD = p_vSpecAttrib;

    return 1;
}

/* 0x0040D940 */
int GLD_bReleaseViewportAndDevice(GLD_tdhDevice hDev, GLD_tdhViewport hVP)
{
    GLD_bDeleteViewport(hDev, hVP);
        ;
    GLD_bDeleteDevice(hDev);
    return TRUE;
}

/* 0x0040D980 */
void GLD_fn_vSetViewport(GLD_tdpstViewportAttributes pstViewAttrib)
{
    GLI_vSetScissors(pstViewAttrib);
    GLI_fn_lSetViewMatrix(((GLI_tdstSpecificAttributesFor3D *)pstViewAttrib->p_vSpecificToXD)->p_stCam);
}
