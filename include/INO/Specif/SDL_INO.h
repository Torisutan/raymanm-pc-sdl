/* INO/Specif/SDL_INO.h -- the slots of the devices, and what INO asks of the system (SDL). */
#ifndef INO_SPECIF_SDL_INO_H
#define INO_SPECIF_SDL_INO_H

#include "INO/INO.h"

#define INO_PC_C_cNbMaxEffect            3
#define INO_PC_C_cNbMaxPrecreatedEffect  20
#define INO_PC_C_wNbMaxPad               16      /* pads that IPT has */
#define INO_PC_C_lAxisRange              32767

typedef struct INO_stForceFeedBack_ {
    unsigned int  m_ulInUseUntil;           /* 0 = free, 0xFFFFFFFF = no end */
    float         m_xFadeInStartValue;
    float         m_xFadeInTime;
    float         m_xConstantValue;
    float         m_xConstantTime;
    float         m_xFadeOutStopValue;
    float         m_xFadeOutTime;
    int           m_bSmallMotor;
} INO_stForceFeedBack;

typedef struct INO_PC_tdstDeviceSlot_ {
    unsigned short       uwType;            /* 0 = none */
    INO_tdstDevice      *p_stDevice;
    INO_stForceFeedBack  m_stForceFeedBack[INO_PC_C_cNbMaxEffect];
    INO_stForceFeedBack  m_stForceFeedBackPrecreated[INO_PC_C_cNbMaxPrecreatedEffect];
    INO_stForceFeedBack *p_stRunningFFB;    /* one at a time (DIES_SOLO) */
    unsigned int         ulStartTime;       /* of the running one */
    unsigned int         ulElapsedTime;
} INO_PC_tdstDeviceSlot;

extern INO_PC_tdstDeviceSlot INO_PC_g_a_stSlot[INO_C_wNbMaxDevice];
extern short                 INO_PC_g_bInited;

INO_PC_tdstDeviceSlot *INO_PC_fn_p_stFindSlot(INO_tdhDevice hDev);
float INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice);

void INO_SDL_fn_vInit(void *_p_vWindow);
void INO_SDL_fn_vRelease(void);
void INO_SDL_fn_vClosePad(INO_PC_tdstDeviceSlot *_p_stSlot);
void INO_SDL_fn_vRumble(INO_PC_tdstDeviceSlot *_p_stSlot, float _xValue, int _bSmallMotor);
void INO_SDL_fn_vResetMousePosition(void);
void INO_PC_fn_vAccumulateMouseAxes(INO_tdstDevice *pDevice);

#endif
