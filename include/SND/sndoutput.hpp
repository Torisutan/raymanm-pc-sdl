/*
 * SND/sndoutput.hpp -- the sound library's side of SDL: buffers of samples that play.
 */
#ifndef SND_SNDOUTPUT_HPP
#define SND_SNDOUTPUT_HPP

#include <SDL3/SDL.h>
#include "SND/sndsampledata.hpp"

namespace usnd
{
struct tdstSoundBuffer;

/* the device, and the thread that serves the running sounds */
bool fn_bOpenDevice(const tdstSampleFormat &ro_Format);
void fn_vCloseDevice(void);
void fn_vStartOutputThread(int iPeriod);
void fn_vStopOutputThread(void);

/* a buffer, its data (which goes on at the start of the buffer when it passes the end) */
tdstSoundBuffer *fn_p_stCreateBuffer(const tdstSampleFormat &ro_Format, unsigned int uiSize);
void fn_vDeleteBuffer(tdstSoundBuffer *p_stBuffer);
bool fn_bWriteBuffer(tdstSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize);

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
