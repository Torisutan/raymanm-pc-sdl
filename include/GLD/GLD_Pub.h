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
    unsigned long dwInitialHeight;
    unsigned long dwInitialWidth;
    unsigned long dwHeight;
    unsigned long dwWidth;
    unsigned long dwTopInPix;
    unsigned long dwBottomInPix;
    unsigned long dwLeftInPix;
    unsigned long dwRightInPix;
    unsigned long dwTopInPixForClip;
    unsigned long dwBottomInPixForClip;
    unsigned long dwLeftInPixForClip;
    unsigned long dwRightInPixForClip;
    unsigned long dwWidthInPercent;
    unsigned long dwHeightInPercent;
    unsigned long dwClipTopInPix;
    unsigned long dwClipBottomInPix;
    unsigned long dwClipLeftInPix;
    unsigned long dwClipRightInPix;
    unsigned long dwClipTopInPerMille;
    unsigned long dwClipBottomInPerMille;
    unsigned long dwClipLeftInPerMille;
    unsigned long dwClipRightInPerMille;
    int           iOffsetPosX;
    int           iOffsetPosY;
    char         *p_cVirtualScreen;
    long          lPitch;
    void         *p_vSpecificToXD;
    short         hDevice;
    short         hViewport;
} GLD_tdstViewportAttributes, *GLD_tdpstViewportAttributes;

typedef struct GLD_tdstDeviceAttributes_
{
    unsigned long           dwHeight;
    unsigned long           dwWidth;

    GLD_tdxValue    xInvPixelDimensionX ;
    GLD_tdxValue    xInvPixelDimensionY ;

    char            *p_cVirtualScreen;
    long            lPitch;
    short           *p_sZBuffer;

    unsigned long           dwFullScreenModeX;
    unsigned long           dwFullScreenModeY;
    unsigned long           dwFullScreenModeBpp;

    int            bFullScreen;
    unsigned int    uiTypeDriver;
} GLD_tdstDeviceAttributes, *GLD_tdpstDeviceAttributes;


extern    int GLD_bIsDeviceHandleValid( GLD_tdhDevice );
extern    void GLD_vInvalidateDeviceHandle( GLD_tdhDevice * );

extern    int GLD_bCreateDevice( GLD_tdpstDeviceAttributes, GLD_tdhDevice * );
extern    int GLD_bGetDeviceAttributes( GLD_tdhDevice, GLD_tdpstDeviceAttributes );
extern    int GLD_bRequestWriteToDevice( GLD_tdhDevice, GLD_tdpstDeviceAttributes, int * );
extern    int GLD_bWriteToDeviceFinished( GLD_tdhDevice );

extern int GLD_bBeginWriteToDevice( GLD_tdhDevice hNotUsed );
extern int GLD_bEndWriteToDevice( GLD_tdhDevice hNotUsed );
extern int GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);
#if defined(U64) || defined(NITRO)
extern int GLD_bFlipDevice( GLD_tdhDevice hDev );
#endif

extern    int GLD_bDeleteDevice( GLD_tdhDevice );
extern    int GLD_bClearDevice( GLD_tdhDevice );
extern    int GLD_bClearDeviceWithChoice( GLD_tdhDevice, short );
extern    int GLD_bSetBackgroundColorForDevice( GLD_tdhDevice, unsigned int );

extern    int GLD_bIsViewportHandleValid( GLD_tdhViewport );
extern    void GLD_vInvalidateViewportHandle( GLD_tdhViewport * );

extern    int GLD_bCreateViewport( GLD_tdhDevice, GLD_tdpstViewportAttributes, GLD_tdhViewport * );
extern    int GLD_bSetViewportPosition( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes );
extern    int GLD_bGetViewportAttributes( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes );
extern    int GLD_bRequestWriteToViewport( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes, int * );
extern    int GLD_bWriteToViewportFinished( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bRequestWriteToViewport2D( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes, int * );
extern    int GLD_bWriteToViewportFinished2D( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bRequestWriteToViewport3D( GLD_tdhDevice, GLD_tdhViewport, GLD_tdpstViewportAttributes, int * );
extern    int GLD_bWriteToViewportFinished3D( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bDeleteViewport( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bClearViewport( GLD_tdhDevice, GLD_tdhViewport );
extern    int GLD_bClearViewportWithChoice( GLD_tdhDevice, GLD_tdhViewport, short );
extern    int GLD_bGiveSpecificAttributesToViewport( GLD_tdhDevice, GLD_tdhViewport, void * );

extern int GLD_bReleaseViewportAndDevice(GLD_tdhDevice hDev, GLD_tdhViewport hVP);
extern void GLD_bHardwareSetContrast( float fContrast);
extern void GLD_bHardwareSetLuminosity( float fLuminosity);
extern void GLD_PrintUsedStaticMemory();
extern void GLD_vSetUpperBrightness(int bVisible, int iRate);
extern void GLD_vForceUpperBrightness(int bVisible);
extern void GLD_vWaitForBrightnessChange();
#ifdef NITRO
extern GXOamAttr *GLD_pGetObjAttrTable();
#endif
extern void GLD_vUpdateObjAttrInVBL(int bEnable);
extern void GLD_vClearObjAttrTable();
extern void GLD_vUploadObjAttrTable();
extern void GLD_vDisplayLoading(int bEnable, unsigned char ucLanguage);

#ifdef __cplusplus
};
#endif

#endif
