#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const int usnd::CPCSound::ms_c_iStartAsked = 1;
const int usnd::CPCSound::ms_c_iPlaying = 2;
const int usnd::CPCSound::ms_c_iPauseAsked = 3;
const int usnd::CPCSound::ms_c_iPaused = 4;
const int usnd::CPCSound::ms_c_iStopAsked = 5;
const int usnd::CPCSound::ms_c_iStopped = 6;

static CPCSound *gs_poSoundsToStart = NULL;
static CPCSound *gs_poSoundsToStop = NULL;
static CPCSound *gs_poSoundsToPause = NULL;
static CPCSound *gs_poSoundsToUpdate = NULL;

/* 0x0046E950. One round of the output thread */
void usnd::fn_vServeSounds(void)
{
    CPCSound::ms_oSoundsCritSect.f_vEnter();

    slist<CPCSound *>::iterator o_It = CPCSound::ms_oSounds.begin();

    while (!CPCSound::ms_oSounds.empty())
    {
        if (o_It == CPCSound::ms_oSounds.end())
            break;

        CPCSound *po_Sound = *o_It;

        if (po_Sound->f_bChangeState(CPCSound::ms_c_iStopped, CPCSound::ms_c_iStopped))
        {
            if (po_Sound->m_bToDelete)
            {
                delete po_Sound;
                o_It = CPCSound::ms_oSounds.erase(o_It);
            }
            else
                ++o_It;
        }
        else
        {
            if (po_Sound->f_bChangeState(CPCSound::ms_c_iPlaying, CPCSound::ms_c_iPlaying))
            {
                po_Sound->m_poNext = gs_poSoundsToUpdate;
                gs_poSoundsToUpdate = po_Sound;
            }
            else if (po_Sound->f_bChangeState(CPCSound::ms_c_iStartAsked, CPCSound::ms_c_iPlaying))
            {
                po_Sound->m_poNext = gs_poSoundsToStart;
                gs_poSoundsToStart = po_Sound;
            }
            else if (po_Sound->f_bChangeState(CPCSound::ms_c_iStopAsked, CPCSound::ms_c_iStopped))
            {
                po_Sound->m_poNext = gs_poSoundsToStop;
                gs_poSoundsToStop = po_Sound;
            }
            else if (po_Sound->f_bChangeState(CPCSound::ms_c_iPauseAsked, CPCSound::ms_c_iPaused))
            {
                po_Sound->m_poNext = gs_poSoundsToPause;
                gs_poSoundsToPause = po_Sound;
            }
            ++o_It;
        }
    }
    CPCSound::ms_oSoundsCritSect.f_vLeave();
    while (gs_poSoundsToStop)
    {
        gs_poSoundsToStop->f_vReleaseBuffer();
        gs_poSoundsToStop->m_uiPos = 0;
        gs_poSoundsToStop->f_vCallProc();
        gs_poSoundsToStop = gs_poSoundsToStop->m_poNext;
    }
    while (gs_poSoundsToPause)
    {
        gs_poSoundsToPause->f_vReleaseBuffer();
        gs_poSoundsToPause = gs_poSoundsToPause->m_poNext;
    }
    while (gs_poSoundsToStart)
    {
        if (!gs_poSoundsToStart->fv_bStart())
        {
            gs_poSoundsToStart->m_iState = CPCSound::ms_c_iStopped;
            if (gs_poSoundsToStart->m_p_stBuffer)
                gs_poSoundsToStart->f_vReleaseBuffer();
            gs_poSoundsToStart->f_vCallProc();
        }
        gs_poSoundsToStart = gs_poSoundsToStart->m_poNext;
    }
    while (gs_poSoundsToUpdate)
    {
        if (!gs_poSoundsToUpdate->fv_bUpdate(false))
        {
            gs_poSoundsToUpdate->m_iState = CPCSound::ms_c_iStopped;
            gs_poSoundsToUpdate->f_vReleaseBuffer();
            gs_poSoundsToUpdate->f_vCallProc();
        }
        gs_poSoundsToUpdate = gs_poSoundsToUpdate->m_poNext;
    }
}
