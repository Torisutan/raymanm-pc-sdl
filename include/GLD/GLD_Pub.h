#ifndef __GLD_PUB_H
#define __GLD_PUB_H

#include "MTH/MTH3D.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef short   GLD_tdhDevice;
typedef short   GLD_tdhViewport;
typedef MTH_tdxReal GLD_tdxValue;

#include "GLD/GLD_Pu1.h"

#define GLD_C_lScreenDimInPixX     1024
#define GLD_C_lScreenDimInPixY     768
#define GLD_C_xScreenDimInMetersX  MTH_M_xFloatToReal( 0.32f )
#define GLD_C_xScreenDimInMetersY  MTH_M_xFloatToReal( 0.24f )

#define C_DRIVER_HARD   (1)
#define C_DRIVER_SOFT   (1<<1)
#define C_DRIVER_MONO   (1<<2)
#define C_DRIVER_RGB    (1<<3)

#define GLD_C_CLEAR_NOTHING       0
#define GLD_C_CLEAR_BACKBUF       1
#define GLD_C_CLEAR_ZBUF          2

typedef struct GLD_tdstViewportAttributes_
{
    unsigned int dwInitialHeight;
    unsigned int dwInitialWidth;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwTopInPix;
    unsigned int dwBottomInPix;
    unsigned int dwLeftInPix;
    unsigned int dwRightInPix;
    unsigned int dwTopInPixForClip;
    unsigned int dwBottomInPixForClip;
    unsigned int dwLeftInPixForClip;
    unsigned int dwRightInPixForClip;
    unsigned int dwWidthInPercent;
    unsigned int dwHeightInPercent;
    unsigned int dwClipTopInPix;
    unsigned int dwClipBottomInPix;
    unsigned int dwClipLeftInPix;
    unsigned int dwClipRightInPix;
    unsigned int dwClipTopInPerMille;
    unsigned int dwClipBottomInPerMille;
    unsigned int dwClipLeftInPerMille;
    unsigned int  dwClipRightInPerMille;
    int           iOffsetPosX;
    int           iOffsetPosY;
    char         *p_cVirtualScreen;
    int           lPitch;
    void         *p_vSpecificToXD;
    short         hDevice;
    short         hViewport;
    int           bInterface;           /* 4:3 in the middle of its place, whatever the screen has */
    int           iInterfacePosX;       /* what iOffsetPosX and iOffsetPosY hold of that */
    int           iInterfacePosY;
} GLD_tdstViewportAttributes, *GLD_tdpstViewportAttributes;

typedef struct GLD_tdstDeviceAttributes_
{
    unsigned int            dwHeight;
    unsigned int            dwWidth;

    GLD_tdxValue    xInvPixelDimensionX ;
    GLD_tdxValue    xInvPixelDimensionY ;

    char            *p_cVirtualScreen;
    int             lPitch;
    short           *p_sZBuffer;

    unsigned int            dwFullScreenModeX;
    unsigned int            dwFullScreenModeY;
    unsigned int            dwFullScreenModeBpp;

    int            bFullScreen;
    unsigned int    uiTypeDriver;
} GLD_tdstDeviceAttributes, *GLD_tdpstDeviceAttributes;

extern    int GLD_bIsDeviceHandleValid( GLD_tdhDevice );

extern    int GLD_bCreateDevice( GLD_tdpstDeviceAttributes, GLD_tdhDevice * );
extern    int GLD_bGetDeviceAttributes( GLD_tdhDevice, GLD_tdpstDeviceAttributes );

extern int GLD_bBeginWriteToDevice( GLD_tdhDevice hNotUsed );
extern int GLD_bEndWriteToDevice( GLD_tdhDevice hNotUsed );
extern int GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);

extern    int GLD_bDeleteDevice( GLD_tdhDevice );
extern    int GLD_bClearDevice( GLD_tdhDevice );
extern    int GLD_bClearDeviceWithChoice( GLD_tdhDevice, short );
extern    int GLD_bSetBackgroundColorForDevice( GLD_tdhDevice, unsigned int );

extern    int GLD_bCreateViewport( GLD_tdhDevice, GLD_tdpstViewportAttributes, GLD_tdhViewport * );
void GLD_fn_vGetInterfacePlace(int iScreenWidth, int iScreenHeight, int *p_iLeft, int *p_iTop, int *p_iWidth, int *p_iHeight);
void GLD_fn_vGetInterfacePlaceOfViewport(const GLD_tdstViewportAttributes *p_stViewAttrib, int *p_iLeft, int *p_iTop, int *p_iWidth, int *p_iHeight);
extern    int GLD_bSetViewportPosition( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes );
extern    int GLD_bGetViewportAttributes( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes );
extern    int GLD_bRequestWriteToViewport( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes, int * );
extern    int GLD_bWriteToViewportFinished( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bDeleteViewport( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bClearViewportWithChoice( GLD_tdhDevice, GLD_tdhViewport, short );
extern    int GLD_bGiveSpecificAttributesToViewport( GLD_tdhDevice, GLD_tdhViewport, void * );

extern int GLD_bReleaseViewportAndDevice(GLD_tdhDevice hDev, GLD_tdhViewport hVP);

#ifdef __cplusplus
};
#endif

#endif
