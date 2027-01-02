#ifndef INO_SPECIF_PC_INO_H
#define INO_SPECIF_PC_INO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Gamepads: opens the ones that have no device slot yet; whether a device still has its own; the wheel, in notches. */
void INO_fn_vOpenPads(void);
int INO_fn_bIsPadThere(INO_tdhDevice _hDevice);
void INO_fn_vSetPadLayout(INO_tdhDevice _hDevice, int _bPlayStation);
void INO_fn_vAddWheel(float _xWheel);
int INO_fn_bIsKeyDown(short _wKey);

/* PC-only internal: the reads of the devices themselves. */
short INO_PC_wReadMouseSDL(INO_tdstDevice *hDevice);
short INO_PC_wReadJoystickSDL(INO_tdstDevice *pDevice);
short INO_PC_wTranslateScanCodeToAscii(short sScan, INO_tdstDevice *pDevice);

unsigned int INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum);

unsigned short INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum);

INO_tdhDevice INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize);

short INO_PC_wInitMouseState(INO_tdstDevice *pDevice, short hDev);

#ifdef __cplusplus
}
#endif

#define INO_PC_M_pKeyboardState(hDev)  ((INO_tdstKeyboardState *)(hDev)->m_p_stState)

#define INO_PC_M_bKeyJustPressed(pKb, swKey)                                                \
    ((pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey]                                           \
     && !(pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])
#define INO_PC_M_bKeyJustReleased(pKb, swKey)                                               \
    (!(pKb)->a_ucTabKey[(pKb)->wCurrentTab][swKey]                                          \
     && (pKb)->a_ucTabKey[1 - (pKb)->wCurrentTab][swKey])

#define INO_PC_M_pJoyState(hDev)       ((INO_PC_tdstJoyState *)(hDev)->m_p_stState)

#define INO_PC_M_bJoystickButtonJustPressed(hDevice, ulFlag)                                       \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) == (ulFlag)                                 \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) != (ulFlag))
#define INO_PC_M_bJoystickButtonJustReleased(hDevice, ulFlag)                                      \
    ((INO_PC_M_pJoyState(hDevice)->ulButtons & (ulFlag)) != (ulFlag)                                 \
     && (INO_PC_ulGetHistoricRecordFirstDword((hDevice), 1) & (ulFlag)) == (ulFlag))

typedef struct INO_PC_tdstAxisDeviceCaps_ {
    unsigned char    m_ucNbButtons;
    unsigned int     m_ulCapsFlags;
    unsigned char    m_ucForceFeedBack;
    INO_tdstAxisCaps a_stAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstAxisDeviceCaps;

/* Joystick state (INO_PC_wReadJoystickSDL / Demo, INO_PC_fn_vUpdateAxisFlags). */
typedef struct INO_PC_tdstJoyState_ {
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned int    ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPadA[2];
    int             a_lAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstJoyState;

typedef struct INO_PC_tdstJoyRecord_ {
    unsigned int    ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPad6[2];
    unsigned int    ulTimeCount;
} INO_PC_tdstJoyRecord;

typedef struct INO_PC_tdstMouseRecord_ {
    unsigned int    ulButtons;
    unsigned int    ulTimeCount;
} INO_PC_tdstMouseRecord;

typedef struct INO_PC_tdstMouseState_
{
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned int    ulButtons;
    int             lRawX;
    int             lRawY;
    int             lRawZ;
    int             a5_lNotUsed14[5];
    short           hGLDDevice;
    unsigned char   aucPad3[2];
    float           fScale;
    float           fPosX;
    float           fPosY;
    short (*p_fnInitMouseState)(struct stDevice *pDevice, short hDev);
    float           fAxis;
} INO_PC_tdstMouseState;

#endif
