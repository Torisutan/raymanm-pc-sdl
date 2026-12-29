#ifndef INO_SPECIF_PC_INO_H
#define INO_SPECIF_PC_INO_H

/* Gamepads: opens the ones that have no device slot yet; the wheel, in notches. */
void INO_fn_vOpenPads(void);
void INO_fn_vAddWheel(float _xWheel);

/* PC-only internal: the reads of the devices themselves. */
short __cdecl INO_PC_wReadMouseSDL(INO_tdstDevice *hDevice);
short __cdecl INO_PC_wReadJoystickSDL(INO_tdstDevice *pDevice);

unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum);

unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum);

short __cdecl INO_PC_wCheckInitReturnZero(void *_pvIgnored);

INO_tdhDevice __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize);

short __cdecl INO_PC_wInitMouseState(INO_tdstDevice *pDevice, short hDev);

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
    unsigned long    m_ulCapsFlags;
    unsigned char    m_ucForceFeedBack;
    INO_tdstAxisCaps a_stAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstAxisDeviceCaps;

/* Joystick state (INO_PC_wReadJoystickSDL / Demo, INO_PC_fn_vUpdateAxisFlags). */
typedef struct INO_PC_tdstJoyState_ {
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPadA[2];
    long            a_lAxis[INO_C_wNbMaxAxis];
} INO_PC_tdstJoyState;

typedef struct INO_PC_tdstJoyRecord_ {
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPad6[2];
    unsigned long   ulTimeCount;
} INO_PC_tdstJoyRecord;

typedef struct INO_PC_tdstMouseRecord_ {
    unsigned long   ulButtons;
    unsigned long   ulTimeCount;
} INO_PC_tdstMouseRecord;

typedef struct INO_PC_tdstMouseState_
{
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    long            lRawX;
    long            lRawY;
    long            lRawZ;
    long            a5_lUnknown_14[5];
    short           hGLDDevice;
    unsigned char   aucPad3[2];
    float           fScale;
    float           fPosX;
    float           fPosY;
    short (__cdecl *p_fnInitMouseState)(struct stDevice *pDevice, short hDev);
    float           fAxis;
} INO_PC_tdstMouseState;

#endif
