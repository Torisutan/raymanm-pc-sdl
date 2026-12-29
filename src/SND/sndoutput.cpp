#include "SND/sndcwavresdata.hpp"

using namespace usnd;

static const long DAT_00583F90[128] =
{
    -10000, -4216, -3632, -3284, -3035, -2841, -2682, -2547, -2431, -2327, -2235, -2152,
    -2075, -2005, -1940, -1880, -1823, -1770, -1720, -1672, -1627, -1584, -1543, -1504,
    -1467, -1431, -1396, -1363, -1331, -1300, -1271, -1242, -1214, -1187, -1160, -1135,
    -1110, -1086, -1063, -1040, -1017, -996, -974, -954, -934, -914, -894, -875,
    -857, -839, -821, -804, -786, -770, -753, -737, -721, -706, -690, -675,
    -660, -646, -632, -618, -604, -590, -577, -563, -550, -537, -525, -512,
    -500, -488, -476, -464, -452, -441, -429, -418, -407, -396, -385, -375,
    -364, -354, -343, -333, -323, -313, -303, -294, -284, -274, -265, -256,
    -247, -237, -228, -219, -211, -202, -193, -185, -176, -168, -159, -151,
    -143, -135, -127, -119, -111, -103, -95, -87, -80, -72, -65, -57,
    -50, -43, -35, -28, -21, -14, -7, 0
};
static const long DAT_00584190[129] =
{
    -9999, -8801, -7414, -6603, -6027, -5580, -5214, -4904, -4636, -4398, -4186, -3993,
    -3817, -3654, -3503, -3362, -3230, -3105, -2987, -2875, -2769, -2667, -2569, -2476,
    -2386, -2299, -2215, -2134, -2056, -1979, -1905, -1833, -1763, -1694, -1627, -1562,
    -1497, -1435, -1373, -1312, -1253, -1194, -1137, -1080, -1024, -968, -914, -860,
    -806, -754, -701, -649, -598, -547, -496, -445, -395, -345, -296, -246,
    -197, -147, -98, -49, 0, 49, 98, 147, 197, 246, 296, 345,
    395, 445, 496, 547, 598, 649, 701, 754, 806, 860, 914, 968,
    1024, 1080, 1137, 1194, 1253, 1312, 1373, 1435, 1497, 1562, 1627, 1694,
    1763, 1833, 1905, 1979, 2056, 2134, 2215, 2299, 2386, 2476, 2569, 2667,
    2769, 2875, 2987, 3105, 3230, 3362, 3503, 3654, 3817, 3993, 4186, 4398,
    4636, 4904, 5214, 5580, 6027, 6603, 7414, 8801, 9999
};

/* samples that can play. SDL's threads read them while they do */
struct usnd::tdstSoundBuffer
{
    SND_M_UsndNewDelete
    sUnknown0047DA30 m_stFormat;
    unsigned char   *m_p_ucData;
    unsigned int     m_uiSize;
    unsigned int     m_uiPos;
    bool             m_bLoop;
    bool             m_bPlaying;
    bool             m_bEnd;                /* the last sample is on its way */
    long             m_lVolume;
    long             m_lPan;                /* the same, > 0: so much less on the left */
    float            m_fRatio;              /* the speed */
    SDL_AtomicInt   *m_p_stNbHalves;
    SDL_AudioStream *m_p_stStream;          /* only from the start to the stop */
};

static SDL_AudioDeviceID gs_uiDevice = 0;
static SDL_Thread       *gs_p_stThread = NULL;

static float fn_fGetGain(long lHundredths)
{
    return SDL_powf(10.0f, (double)lHundredths / 2000.0f);
}

/* SDL asks for iMissing more bytes: stereo, 32-bit float, at the buffer's own frequency */
static void SDLCALL fn_vGiveSamples(void *pv_User, SDL_AudioStream *p_stStream, int iMissing, int iTotal)
{
    tdstSoundBuffer *p_stBuffer = (tdstSoundBuffer *)pv_User;
    const unsigned int uiBlock = p_stBuffer->m_stFormat.m_uwNbBlockBytes;
    const unsigned int uiRight = p_stBuffer->m_stFormat.m_uiNbChannels > 1 ? 1 : 0;
    const float fVolume = fn_fGetGain(p_stBuffer->m_lVolume);
    const float fLeft = fVolume * fn_fGetGain(p_stBuffer->m_lPan > 0 ? -p_stBuffer->m_lPan : 0);
    const float fRight = fVolume * fn_fGetGain(p_stBuffer->m_lPan < 0 ? p_stBuffer->m_lPan : 0);
    float a2_fOut[512][2];

    if (iMissing > 0 && p_stBuffer->m_bEnd && SDL_GetAudioStreamAvailable(p_stStream) == 0)
    {
        p_stBuffer->m_bPlaying = false;
        p_stBuffer->m_uiPos = 0;
    }
    while (iMissing > 0 && !p_stBuffer->m_bEnd)
    {
        /* up to the half or the end */
        unsigned int uiHalf = p_stBuffer->m_uiSize / 2;
        unsigned int uiStop = p_stBuffer->m_p_stNbHalves && p_stBuffer->m_uiPos < uiHalf ? uiHalf : p_stBuffer->m_uiSize;
        unsigned int uiNb = SDL_min((unsigned int)iMissing / sizeof(a2_fOut[0]) + 1, SDL_arraysize(a2_fOut));

        uiNb = SDL_min(uiNb, (uiStop - p_stBuffer->m_uiPos) / uiBlock);
        for (unsigned int ui = 0; ui < uiNb; ui++)
        {
            const unsigned char *p_ucSample = p_stBuffer->m_p_ucData + p_stBuffer->m_uiPos + ui * uiBlock;

            if (p_stBuffer->m_stFormat.m_ucNbBits == 8)
            {
                a2_fOut[ui][0] = (double)(p_ucSample[0] - 128) / 128.0f * fLeft;
                a2_fOut[ui][1] = (double)(p_ucSample[uiRight] - 128) / 128.0f * fRight;
            }
            else
            {
                a2_fOut[ui][0] = (double)((const short *)p_ucSample)[0] / 32768.0f * fLeft;
                a2_fOut[ui][1] = (double)((const short *)p_ucSample)[uiRight] / 32768.0f * fRight;
            }
        }
        SDL_PutAudioStreamData(p_stStream, a2_fOut, uiNb * sizeof(a2_fOut[0]));
        iMissing -= uiNb * sizeof(a2_fOut[0]);
        p_stBuffer->m_uiPos += uiNb * uiBlock;
        if (p_stBuffer->m_uiPos == uiStop)
        {
            if (p_stBuffer->m_p_stNbHalves)
                SDL_AddAtomicInt(p_stBuffer->m_p_stNbHalves, 1);
            if (uiStop == p_stBuffer->m_uiSize)
            {
                if (p_stBuffer->m_bLoop)
                    p_stBuffer->m_uiPos = 0;
                else
                {
                    p_stBuffer->m_bEnd = true;
                    SDL_FlushAudioStream(p_stStream);
                }
            }
        }
    }
}

/* 0x0046E4A0 */
static long FUN_0046E4A0(float f_Volume)
{
    return DAT_00583F90[SDL_clamp(-(int)((double)f_Volume * -127.0f), 0, 127)];
}

/* 0x0046E4C0 */
static long FUN_0046E4C0(float f_Pan)
{
    return DAT_00584190[SDL_clamp(-(int)((double)f_Pan * -128.0f), 0, 128)];
}

/* 0x0046E4E0. Without a sound card SDL's dummy device plays: the sounds take their time all the same */
bool usnd::FUN_0046E4E0(const sUnknown0047DA30 &ro_Format)
{
    SDL_AudioSpec stSpec = { SDL_AUDIO_F32, (int)ro_Format.m_uiNbChannels, (int)ro_Format.m_uiFrequency };

    if (SDL_InitSubSystem(SDL_INIT_AUDIO))
    {
        gs_uiDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &stSpec);
        if (gs_uiDevice)
            return true;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    if (SDL_InitSubSystem(SDL_INIT_AUDIO))
        gs_uiDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &stSpec);
    return gs_uiDevice != 0;
}

/* 0x0046E590 */
void usnd::FUN_0046E590(void)
{
    if (gs_uiDevice)
    {
        SDL_CloseAudioDevice(gs_uiDevice);
        gs_uiDevice = 0;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
}

/* 0x0046E630 */
tdstSoundBuffer *usnd::FUN_0046E630(const sUnknown0047DA30 &ro_Format, unsigned int uiSize)
{
    tdstSoundBuffer *p_stBuffer;

    if (!uiSize || !ro_Format.m_uwNbBlockBytes || !ro_Format.m_uiFrequency)
        return NULL;
    p_stBuffer = new tdstSoundBuffer;
    p_stBuffer->m_stFormat = ro_Format;
    p_stBuffer->m_p_ucData = (unsigned char *)usnd_malloc(uiSize);
    p_stBuffer->m_uiSize = uiSize;
    p_stBuffer->m_uiPos = 0;
    p_stBuffer->m_bLoop = false;
    p_stBuffer->m_bPlaying = false;
    p_stBuffer->m_bEnd = false;
    p_stBuffer->m_lVolume = 0;
    p_stBuffer->m_lPan = 0;
    p_stBuffer->m_fRatio = 1.0f;
    p_stBuffer->m_p_stNbHalves = NULL;
    p_stBuffer->m_p_stStream = NULL;
    return p_stBuffer;
}

void usnd::fn_vDeleteBuffer(tdstSoundBuffer *p_stBuffer)
{
    fn_vStop(p_stBuffer);
    usnd_free(p_stBuffer->m_p_ucData);
    delete p_stBuffer;
}

/* 0x0046E720 */
bool usnd::FUN_0046E720(tdstSoundBuffer *p_stBuffer, unsigned int uiPos, const void *pv_Data, unsigned int uiSize)
{
    unsigned int uiPart;

    if (uiPos >= p_stBuffer->m_uiSize || uiSize > p_stBuffer->m_uiSize)
        return false;
    uiPart = SDL_min(uiSize, p_stBuffer->m_uiSize - uiPos);
    SDL_LockAudioStream(p_stBuffer->m_p_stStream);
    FUN_00468070(p_stBuffer->m_p_ucData + uiPos, pv_Data, uiPart);
    FUN_00468070(p_stBuffer->m_p_ucData, (const unsigned char *)pv_Data + uiPart, uiSize - uiPart);
    SDL_UnlockAudioStream(p_stBuffer->m_p_stStream);
    return true;
}

bool usnd::fn_bPlay(tdstSoundBuffer *p_stBuffer, bool bLoop, SDL_AtomicInt *p_stNbHalves)
{
    SDL_AudioSpec stSpec = { SDL_AUDIO_F32, 2, (int)p_stBuffer->m_stFormat.m_uiFrequency };

    p_stBuffer->m_bLoop = bLoop;
    p_stBuffer->m_p_stNbHalves = p_stNbHalves;
    p_stBuffer->m_bEnd = false;
    p_stBuffer->m_p_stStream = SDL_CreateAudioStream(&stSpec, &stSpec);
    p_stBuffer->m_bPlaying = p_stBuffer->m_p_stStream != NULL;
    if (p_stBuffer->m_bPlaying && SDL_SetAudioStreamFrequencyRatio(p_stBuffer->m_p_stStream, p_stBuffer->m_fRatio)
        && SDL_SetAudioStreamGetCallback(p_stBuffer->m_p_stStream, fn_vGiveSamples, p_stBuffer)
        && SDL_BindAudioStream(gs_uiDevice, p_stBuffer->m_p_stStream))
        return true;
    fn_vStop(p_stBuffer);
    return false;
}

void usnd::fn_vStop(tdstSoundBuffer *p_stBuffer)
{
    SDL_DestroyAudioStream(p_stBuffer->m_p_stStream);   /* waits for the callback */
    p_stBuffer->m_p_stStream = NULL;
    p_stBuffer->m_bPlaying = false;
}

bool usnd::fn_bIsPlaying(tdstSoundBuffer *p_stBuffer)
{
    bool bPlaying;

    SDL_LockAudioStream(p_stBuffer->m_p_stStream);
    bPlaying = p_stBuffer->m_bPlaying;
    SDL_UnlockAudioStream(p_stBuffer->m_p_stStream);
    return bPlaying;
}

void usnd::fn_vSetVolume(tdstSoundBuffer *p_stBuffer, float f_Volume)
{
    SDL_LockAudioStream(p_stBuffer->m_p_stStream);
    p_stBuffer->m_lVolume = FUN_0046E4A0(f_Volume);
    SDL_UnlockAudioStream(p_stBuffer->m_p_stStream);
}

void usnd::fn_vSetPan(tdstSoundBuffer *p_stBuffer, float f_Pan)
{
    SDL_LockAudioStream(p_stBuffer->m_p_stStream);
    p_stBuffer->m_lPan = FUN_0046E4C0(f_Pan);
    SDL_UnlockAudioStream(p_stBuffer->m_p_stStream);
}

/* whole numbers from 100 to 200000, as DirectSound has them; SDL's limits are 1/100 and 100 times the buffer's own */
void usnd::fn_vSetFrequency(tdstSoundBuffer *p_stBuffer, float f_Frequency)
{
    float fRatio = (double)(float)(int)SDL_clamp(f_Frequency, 100.0f, 200000.0f) / p_stBuffer->m_stFormat.m_uiFrequency;

    fRatio = SDL_clamp(fRatio, 0.01f, 100.0f);
    if (fRatio != p_stBuffer->m_fRatio)
    {
        p_stBuffer->m_fRatio = fRatio;
        if (p_stBuffer->m_p_stStream)
            SDL_SetAudioStreamFrequencyRatio(p_stBuffer->m_p_stStream, fRatio);
    }
}

void usnd::fn_vSetPos(tdstSoundBuffer *p_stBuffer, unsigned int uiPos)
{
    p_stBuffer->m_uiPos = uiPos < p_stBuffer->m_uiSize ? uiPos : 0;
}

unsigned int usnd::fn_uiGetPos(tdstSoundBuffer *p_stBuffer)
{
    return p_stBuffer->m_uiPos;
}

slist_class<CUnknown0047DFF0 *> usnd::CUnknown0047DFF0::ms_oUnknown00626CA0;
CCritSect usnd::CUnknown0047DFF0::ms_oUnknown00626CA8;

const int usnd::CUnknown0047DFF0::ms_iUnknown0058439C = 1;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A0 = 2;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A4 = 3;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A8 = 4;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843AC = 5;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843B0 = 6;

static SDL_AtomicInt     DAT_00626CB0;
static CUnknown0047DFF0 *DAT_00626CB4 = NULL;
static CUnknown0047DFF0 *DAT_00626CB8 = NULL;
static CUnknown0047DFF0 *DAT_00626CBC = NULL;
static CUnknown0047DFF0 *DAT_00626CC0 = NULL;

/* 0x0046E950 */
void FUN_0046E950(unsigned int uiPeriod)
{
    while (true)
    {
        if (!SDL_GetAtomicInt(&DAT_00626CB0))
        {
            CUnknown0047DFF0::ms_oUnknown00626CA8.f_vEnter();

            slist<CUnknown0047DFF0 *>::iterator o_It = CUnknown0047DFF0::ms_oUnknown00626CA0.begin();

            while (!CUnknown0047DFF0::ms_oUnknown00626CA0.empty())
            {
                if (o_It == CUnknown0047DFF0::ms_oUnknown00626CA0.end())
                    break;

                CUnknown0047DFF0 *po_Sound = *o_It;

                if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843B0, CUnknown0047DFF0::ms_iUnknown005843B0))
                {
                    if (po_Sound->m_bUnknown20)
                    {
                        delete po_Sound;
                        o_It = CUnknown0047DFF0::ms_oUnknown00626CA0.erase(o_It);
                    }
                    else
                        ++o_It;
                }
                else
                {
                    if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843A0, CUnknown0047DFF0::ms_iUnknown005843A0))
                    {
                        po_Sound->m_poNext = DAT_00626CC0;
                        DAT_00626CC0 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown0058439C, CUnknown0047DFF0::ms_iUnknown005843A0))
                    {
                        po_Sound->m_poNext = DAT_00626CB4;
                        DAT_00626CB4 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843AC, CUnknown0047DFF0::ms_iUnknown005843B0))
                    {
                        po_Sound->m_poNext = DAT_00626CB8;
                        DAT_00626CB8 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843A4, CUnknown0047DFF0::ms_iUnknown005843A8))
                    {
                        po_Sound->m_poNext = DAT_00626CBC;
                        DAT_00626CBC = po_Sound;
                    }
                    ++o_It;
                }
            }
            CUnknown0047DFF0::ms_oUnknown00626CA8.f_vLeave();
            while (DAT_00626CB8)
            {
                DAT_00626CB8->f_vReleaseBuffer();
                DAT_00626CB8->m_uiPos = 0;
                DAT_00626CB8->f_vCallProc();
                DAT_00626CB8 = DAT_00626CB8->m_poNext;
            }
            while (DAT_00626CBC)
            {
                DAT_00626CBC->f_vReleaseBuffer();
                DAT_00626CBC = DAT_00626CBC->m_poNext;
            }
            while (DAT_00626CB4)
            {
                if (!DAT_00626CB4->fv_bUnknown4())
                {
                    SDL_SetAtomicInt(&DAT_00626CB4->m_stState, CUnknown0047DFF0::ms_iUnknown005843B0);
                    if (DAT_00626CB4->m_p_stBuffer)
                        DAT_00626CB4->f_vReleaseBuffer();
                    DAT_00626CB4->f_vCallProc();
                }
                DAT_00626CB4 = DAT_00626CB4->m_poNext;
            }
            while (DAT_00626CC0)
            {
                if (!DAT_00626CC0->fv_bUnknown8(false))
                {
                    SDL_SetAtomicInt(&DAT_00626CC0->m_stState, CUnknown0047DFF0::ms_iUnknown005843B0);
                    DAT_00626CC0->f_vReleaseBuffer();
                    DAT_00626CC0->f_vCallProc();
                }
                DAT_00626CC0 = DAT_00626CC0->m_poNext;
            }
            SDL_Delay(uiPeriod);
            continue;
        }
        break;
    }
}

/* 0x0046E7E0 */
static int SDLCALL FUN_0046E7E0(void *pv_Param)
{
    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_HIGH);
    FUN_0046E950(4);
    return 0;
}

/* 0x0046E8D0 */
void usnd::FUN_0046E8D0(int iPeriod)
{
    gs_p_stThread = SDL_CreateThread(FUN_0046E7E0, "sound", NULL);
}

/* 0x0046E920 */
void usnd::FUN_0046E920(void)
{
    SDL_SetAtomicInt(&DAT_00626CB0, 1);
    SDL_WaitThread(gs_p_stThread, NULL);
    gs_p_stThread = NULL;
}
