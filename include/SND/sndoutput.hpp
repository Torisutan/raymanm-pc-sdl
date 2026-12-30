/*
 * SND/sndoutput.hpp -- the what the sound library asks of the system: buffers of samples that play.
 */
#ifndef SND_SNDOUTPUT_HPP
#define SND_SNDOUTPUT_HPP

#include <atomic>
#include "SND/sndsampledata.hpp"

namespace usnd
{
struct tdstSoundBuffer;

/* the device, and the thread that serves the running sounds */
bool fn_bOpenDevice(const tdstSampleFormat &ro_Format);
void fn_vCloseDevice(void);
void fn_vStartOutputThread(int iPeriod);
void fn_vStopOutputThread(void);
void fn_vServeSounds(void);         /* what the thread does every few milliseconds */

/* a buffer, its data (which goes on at the start of the buffer when it passes the end) */
tdstSoundBuffer *fn_p_stCreateBuffer(const tdstSampleFormat &ro_Format, unsigned int uiSize);
void fn_vDeleteBuffer(tdstSoundBuffer *p_stBuffer);
bool fn_bWriteBuffer(tdstSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize);

/* only the thread of the running sounds calls these. *p_iNbHalves counts the halves of the buffer that have been played */
bool fn_bPlay(tdstSoundBuffer *p_stBuffer, bool bLoop, std::atomic<int> *p_iNbHalves);
void fn_vStop(tdstSoundBuffer *p_stBuffer);
bool fn_bIsPlaying(tdstSoundBuffer *p_stBuffer);
void fn_vSetVolume(tdstSoundBuffer *p_stBuffer, float f_Volume);
void fn_vSetPan(tdstSoundBuffer *p_stBuffer, float f_Pan);
void fn_vSetFrequency(tdstSoundBuffer *p_stBuffer, float f_Frequency);
void fn_vSetPos(tdstSoundBuffer *p_stBuffer, unsigned int uiPos);
unsigned int fn_uiGetPos(tdstSoundBuffer *p_stBuffer);
}

#endif
