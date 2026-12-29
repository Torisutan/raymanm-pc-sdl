/*
 * SND/sndoutput.hpp -- the sound library's side of SDL: buffers of samples that play. The names are not known.
 */
#ifndef SND_SNDOUTPUT_HPP
#define SND_SNDOUTPUT_HPP

#include <SDL3/SDL.h>
#include "SND/sndsampledata.hpp"

namespace usnd
{
struct tdstSoundBuffer;

/* the device, and the thread that serves the running sounds */
bool FUN_0046E4E0(const sUnknown0047DA30 &ro_Format);
void FUN_0046E590(void);
void FUN_0046E8D0(int iPeriod);
void FUN_0046E920(void);

/* a buffer, its data (which goes on at the start of the buffer when it passes the end) */
tdstSoundBuffer *FUN_0046E630(const sUnknown0047DA30 &ro_Format, unsigned int uiSize);
void fn_vDeleteBuffer(tdstSoundBuffer *p_stBuffer);
bool FUN_0046E720(tdstSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize);

/* only the thread of the running sounds calls these. *p_stNbHalves counts the halves of the buffer that have been played */
bool fn_bPlay(tdstSoundBuffer *p_stBuffer, bool bLoop, SDL_AtomicInt *p_stNbHalves);
void fn_vStop(tdstSoundBuffer *p_stBuffer);
bool fn_bIsPlaying(tdstSoundBuffer *p_stBuffer);
void fn_vSetVolume(tdstSoundBuffer *p_stBuffer, float f_Volume);
void fn_vSetPan(tdstSoundBuffer *p_stBuffer, float f_Pan);
void fn_vSetFrequency(tdstSoundBuffer *p_stBuffer, float f_Frequency);
void fn_vSetPos(tdstSoundBuffer *p_stBuffer, unsigned int uiPos);
unsigned int fn_uiGetPos(tdstSoundBuffer *p_stBuffer);
}

#endif
