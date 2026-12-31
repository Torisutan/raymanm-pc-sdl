#if !defined(__GamOpt_h__)
#define __GamOpt_h__

#include <stdlib.h>

#if defined(__cplusplus)
extern "C"
{
#endif

#define C_ucNbSaveGameSlots 3
#define C_ucSaveGameSlotNameLength 8

#if defined(WIN32)
#define CPA_MAX_PATH _MAX_PATH
#endif

typedef struct tdstGameOptions_
{
 unsigned int ulDetails;
 unsigned int ulScreenSize;
 unsigned int ulPal60;
 unsigned int ulScreenSizeLoad;
 int s32VolumeSound;
 int s32VolumeVoice;
 int s32VolumeMusic;
 int s32VolumeAmbiance;
 int s32VolumeMenu;
} tdstGameOptions;

extern tdstGameOptions g_stGameOptions;

extern void fn_vValidateAllOption(void);
extern void fn_vChangeDetailsValue(unsigned int _ulValue);

void GAM_fn_vSetVolumeMusic(int s32_Value);
void GAM_fn_vSetVolumeSound(int s32_Value);
void GAM_fn_vSetVolumeVoice(int s32_Value);
void GAM_fn_vSetVolumeAmbiance(int s32_Value);
void GAM_fn_vSetVolumeMenu(int s32_Value);
void fn_vInitDefaultValuesForSoundVolumes(void);

#if defined(__cplusplus)
}
#endif

#endif
