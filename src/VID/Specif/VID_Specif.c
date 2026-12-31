#include <SDL3/SDL.h>
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include "TMR/Specif/SDL_Timer.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Anal.h"
#include "VID/VID_Pub.h"
#include "VID/Specif/VID_Specif.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/GameITF.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/Render.h"
#include "SND/sndactor.h"
#include <string.h>

extern VID_tdstGeneral VID_g_stGeneralVideos;

/* the video that plays */
typedef struct VID_tdstPlayer_
{
    AVFormatContext *p_stFile;
    AVCodecContext  *p_stPicture;           /* the decoders of picture and sound; without a sound: NULL */
    AVCodecContext  *p_stSound;
    int              iPictureStream, iSoundStream;
    AVPacket        *p_stPacket;
    AVFrame         *p_stFrame;
    unsigned char   *p_ucPlanes;            /* the three planes of a picture, one after the other */
    int              iPlanesSize;
    unsigned char   *p_ucPixels;            /* the picture in the colours of the screen */
    SDL_AudioStream *p_stOutput;
    unsigned int     ulFrame;               /* number of the decoded picture */
    unsigned int     ulStart;               /* when the first one was shown */
    unsigned int     ulPaused;              /* when the game was paused */
} VID_tdstPlayer;

static VID_tdstPlayer gs_stPlayer;                       /* in the place of the Bink handle at 0x0080EFC0 */
static IPT_tdxHandleToEntryElement gs_hStopVideo;         /* 0x0080F024 */
void *gs_p_vVideoTexture;                                   /* 0x0080F028 */
int gs_lVideoSoundVolume;                                     /* 0x0080F030 */
unsigned int gs_ulVideoWidth;                            /* 0x0080F034 */
unsigned int gs_ulVideoHeight;                           /* 0x0080F038 */
struct
{
    int lTop;
    int lBottom;
    int lLeft;
    int lRight;
} gs_stVideoPlace;                                             /* 0x0080F03C, place of the video on the screen */
unsigned char gs_ucVideoIsFinished;                             /* 0x0080F04C */
unsigned int gs_ulNbLettersOfEsc = 0;                       /* 0x005C0258 */

static void VIDSPE_fn_vClose(void)
{
    VID_tdstPlayer *p_stPlayer = &gs_stPlayer;

    if (p_stPlayer->p_stOutput != NULL)
    {
        SDL_DestroyAudioStream(p_stPlayer->p_stOutput);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    avcodec_free_context(&p_stPlayer->p_stPicture);
    avcodec_free_context(&p_stPlayer->p_stSound);
    avformat_close_input(&p_stPlayer->p_stFile);
    av_packet_free(&p_stPlayer->p_stPacket);
    av_frame_free(&p_stPlayer->p_stFrame);
    SDL_free(p_stPlayer->p_ucPlanes);
    SDL_free(p_stPlayer->p_ucPixels);
    memset(p_stPlayer, 0, sizeof(*p_stPlayer));
}

/* the decoder of the first stream of a type; *p_iStream is its number */
static AVCodecContext *VIDSPE_fn_p_stOpenDecoder(enum AVMediaType eType, int *p_iStream)
{
    const AVCodec *p_stCodec;
    AVCodecContext *p_stContext;

    *p_iStream = av_find_best_stream(gs_stPlayer.p_stFile, eType, -1, -1, &p_stCodec, 0);
    if (*p_iStream < 0 || (p_stContext = avcodec_alloc_context3(p_stCodec)) == NULL)
        return NULL;
    if (avcodec_parameters_to_context(p_stContext, gs_stPlayer.p_stFile->streams[*p_iStream]->codecpar) < 0
        || avcodec_open2(p_stContext, p_stCodec, NULL) < 0)
        avcodec_free_context(&p_stContext);
    return p_stContext;
}

/* FALSE: there is no such file, or it cannot be read. Without a sound the pictures play alone */
static unsigned char VIDSPE_fn_bOpen(const char *szName, int lVolume)
{
    VID_tdstPlayer *p_stPlayer = &gs_stPlayer;
    char szPath[260];

    SDL_strlcpy(szPath, szName, sizeof(szPath));
    FIL_fn_vFindPath(szPath);
    av_log_set_level(AV_LOG_QUIET);
    if (avformat_open_input(&p_stPlayer->p_stFile, szPath, NULL, NULL) < 0)
        return FALSE;
    p_stPlayer->p_stPicture = VIDSPE_fn_p_stOpenDecoder(AVMEDIA_TYPE_VIDEO, &p_stPlayer->iPictureStream);
    p_stPlayer->p_stSound = VIDSPE_fn_p_stOpenDecoder(AVMEDIA_TYPE_AUDIO, &p_stPlayer->iSoundStream);
    p_stPlayer->p_stPacket = av_packet_alloc();
    p_stPlayer->p_stFrame = av_frame_alloc();
    if (p_stPlayer->p_stPicture == NULL || p_stPlayer->p_stPacket == NULL || p_stPlayer->p_stFrame == NULL
        || p_stPlayer->p_stFile->streams[p_stPlayer->iPictureStream]->avg_frame_rate.num <= 0)
    {
        VIDSPE_fn_vClose();
        return FALSE;
    }
    if (p_stPlayer->p_stSound != NULL && SDL_InitSubSystem(SDL_INIT_AUDIO))
    {
        SDL_AudioSpec stSpec;

        stSpec.format = SDL_AUDIO_F32;
        stSpec.channels = p_stPlayer->p_stSound->ch_layout.nb_channels;
        stSpec.freq = p_stPlayer->p_stSound->sample_rate;
        p_stPlayer->p_stOutput = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &stSpec, NULL, NULL);
        if (p_stPlayer->p_stOutput != NULL)
            SDL_SetAudioStreamGain(p_stPlayer->p_stOutput, (double)lVolume / 32768.0f);
        else
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    return TRUE;
}

/* decodes up to the next picture, which is in p_stFrame then; the sound on the way there goes to the output. FALSE: the end */
static unsigned char VIDSPE_fn_bNextFrame(void)
{
    VID_tdstPlayer *p_stPlayer = &gs_stPlayer;

    while (avcodec_receive_frame(p_stPlayer->p_stPicture, p_stPlayer->p_stFrame) < 0)
    {
        if (av_read_frame(p_stPlayer->p_stFile, p_stPlayer->p_stPacket) < 0)
            return FALSE;
        if (p_stPlayer->p_stPacket->stream_index == p_stPlayer->iPictureStream)
            avcodec_send_packet(p_stPlayer->p_stPicture, p_stPlayer->p_stPacket);
        else if (p_stPlayer->p_stOutput != NULL && p_stPlayer->p_stPacket->stream_index == p_stPlayer->iSoundStream)
        {
            avcodec_send_packet(p_stPlayer->p_stSound, p_stPlayer->p_stPacket);
            while (avcodec_receive_frame(p_stPlayer->p_stSound, p_stPlayer->p_stFrame) >= 0)
                if (p_stPlayer->p_stFrame->format == AV_SAMPLE_FMT_FLTP)
                    SDL_PutAudioStreamPlanarData(p_stPlayer->p_stOutput, (const void * const *)p_stPlayer->p_stFrame->extended_data,
                                                 p_stPlayer->p_stFrame->ch_layout.nb_channels, p_stPlayer->p_stFrame->nb_samples);
                else if (p_stPlayer->p_stFrame->format == AV_SAMPLE_FMT_FLT)
                    SDL_PutAudioStreamData(p_stPlayer->p_stOutput, p_stPlayer->p_stFrame->data[0],
                                           p_stPlayer->p_stFrame->nb_samples * p_stPlayer->p_stFrame->ch_layout.nb_channels * sizeof(float));
        }
        av_packet_unref(p_stPlayer->p_stPacket);
    }
    p_stPlayer->ulFrame++;
    return TRUE;
}

/* the time of a picture in ms after the first */
static unsigned int VIDSPE_fn_ulGetTime(unsigned int ulFrame)
{
    AVRational stRate = gs_stPlayer.p_stFile->streams[gs_stPlayer.iPictureStream]->avg_frame_rate;

    return (unsigned int)((unsigned long long)ulFrame * 1000 * stRate.den / stRate.num);
}

/* the game stands still, or goes on */
void VIDSPE_fn_vPause(unsigned char bPause)
{
    if (gs_stPlayer.p_stFile == NULL)
        return;
    if (bPause)
    {
        gs_stPlayer.ulPaused = TMR_fn_ulGetTicks();
        SDL_PauseAudioStreamDevice(gs_stPlayer.p_stOutput);
    }
    else
    {
        gs_stPlayer.ulStart += TMR_fn_ulGetTicks() - gs_stPlayer.ulPaused;
        SDL_ResumeAudioStreamDevice(gs_stPlayer.p_stOutput);
    }
}

/* 0x0040B760 */
void VIDSPE_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume)
{
    gs_lVideoSoundVolume = ulVideoSoundVolume * 206;
}

/* 0x0040BEF0 */
void VIDSPE_fn_vFlip(void)
{
    GLI_fn_vDrawBlitTexture(gs_ulVideoWidth, gs_ulVideoHeight, gs_stVideoPlace.lLeft, gs_stVideoPlace.lTop, gs_stVideoPlace.lRight, gs_stVideoPlace.lBottom);
    GLI_fn_vDoInstantFadeIn();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
}

/* 0x0040BFA0 */
void VIDSPE_fn_vLoseTexture(void)
{
    if (gs_stPlayer.p_stFile && gs_p_vVideoTexture)
        gs_p_vVideoTexture = NULL;
}

/* 0x0040BFD0 */
void VIDSPE_fn_vRestoreTexture(void)
{
    if (gs_stPlayer.p_stFile && !gs_p_vVideoTexture)
    {
        GLI_fn_vGetBlitTexture(&gs_p_vVideoTexture, gs_ulVideoWidth, gs_ulVideoHeight);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 3);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 3);
    }
}

/* 0x0040BC70. The decoded picture goes to the screen */
static void VIDSPE_fn_vShowFrame(void)
{
    AVFrame *p_stFrame = gs_stPlayer.p_stFrame;

    if (gs_p_vVideoTexture == NULL || p_stFrame->format != AV_PIX_FMT_YUV420P || p_stFrame->width != gs_ulVideoWidth || p_stFrame->height != gs_ulVideoHeight
        || av_image_copy_to_buffer(gs_stPlayer.p_ucPlanes, gs_stPlayer.iPlanesSize, (const uint8_t * const *)p_stFrame->data,
                                   p_stFrame->linesize, p_stFrame->format, p_stFrame->width, p_stFrame->height, 1) < 0)
        return;
    SDL_ConvertPixelsAndColorspace(p_stFrame->width, p_stFrame->height, SDL_PIXELFORMAT_IYUV, SDL_COLORSPACE_BT601_LIMITED, 0,
                                   gs_stPlayer.p_ucPlanes, p_stFrame->width, SDL_PIXELFORMAT_XRGB8888, SDL_COLORSPACE_SRGB, 0,
                                   gs_stPlayer.p_ucPixels, p_stFrame->width * 4);
    GLI_fn_vLoadTexture(gs_p_vVideoTexture, p_stFrame->width, p_stFrame->height, 1, GLI_ePixelX8R8G8B8, gs_stPlayer.p_ucPixels);
    VIDSPE_fn_vFlip();
}

/* 0x0040BB20 */
static void VIDSPE_fn_vPlayLoop(void)
{
    const bool *a_bKey = SDL_GetKeyboardState(NULL);
    unsigned char bMore = VIDSPE_fn_bNextFrame();

    while (!gs_ucVideoIsFinished)
    {
        gs_stPlayer.ulStart = TMR_fn_ulGetTicks();
        gs_stPlayer.ulFrame = 0;
        SDL_ResumeAudioStreamDevice(gs_stPlayer.p_stOutput);
        while (!gs_ucVideoIsFinished && bMore)
        {
            fn_vPumpWindowEvents();
            if (GAM_PC_fn_bExitEventOrEndOfGame())
                gs_ucVideoIsFinished = 1;
            if (TMR_fn_ulGetTicks() - gs_stPlayer.ulStart >= VIDSPE_fn_ulGetTime(gs_stPlayer.ulFrame))
            {
                VIDSPE_fn_vShowFrame();
                /* a picture whose successor is due as well is not shown, but the successor needs it */
                do
                    bMore = VIDSPE_fn_bNextFrame();
                while (bMore && TMR_fn_ulGetTicks() - gs_stPlayer.ulStart >= VIDSPE_fn_ulGetTime(gs_stPlayer.ulFrame + 1));
            }
            else
                SDL_Delay(1);
            if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
            {
                IPT_fn_vReadInput(0);
                if ((gs_hStopVideo && IPT_fn_bIsJustValidated(gs_hStopVideo)) || a_bKey[SDL_SCANCODE_ESCAPE] || a_bKey[SDL_SCANCODE_SPACE])
                    gs_ucVideoIsFinished = 1;
            }
            if (a_bKey[SDL_SCANCODE_E] && gs_ulNbLettersOfEsc == 0)
                gs_ulNbLettersOfEsc = 1;
            else if (a_bKey[SDL_SCANCODE_S] && gs_ulNbLettersOfEsc == 1)
                gs_ulNbLettersOfEsc = 2;
            else if (a_bKey[SDL_SCANCODE_C] && gs_ulNbLettersOfEsc == 2)
                gs_ulNbLettersOfEsc = 3;
            else if (gs_ulNbLettersOfEsc == 3)
            {
                gs_ulNbLettersOfEsc = 0;
                gs_ucVideoIsFinished = 1;
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !gs_ucVideoIsFinished
            && av_seek_frame(gs_stPlayer.p_stFile, gs_stPlayer.iPictureStream, 0, AVSEEK_FLAG_BACKWARD) >= 0)
        {
            avcodec_flush_buffers(gs_stPlayer.p_stPicture);
            if (gs_stPlayer.p_stSound != NULL)
                avcodec_flush_buffers(gs_stPlayer.p_stSound);
            bMore = VIDSPE_fn_bNextFrame();
        }
        if (!bMore)
            gs_ucVideoIsFinished = 1;
    }
}

/* 0x0040B780. A video that is missing or cannot be read is left out */
void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, int lVolume)
{
    char szFileName[260];
    GLD_tdstViewportAttributes stViewAttrib;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;
    double fRatio;
    unsigned int ulWidth, ulHeight;

    gs_hStopVideo = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    if (p_szDirectFileName == NULL)
    {
        SDL_snprintf(szFileName, sizeof(szFileName), "%s\\%s", fn_szGetVideosDataPath(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
        p_szDirectFileName = szFileName;
    }
    if (!VIDSPE_fn_bOpen(p_szDirectFileName, lVolume == -1 ? gs_lVideoSoundVolume : lVolume))
        return;
    gs_ucVideoIsFinished = 0;
    gs_ulVideoWidth = gs_stPlayer.p_stPicture->width;
    gs_ulVideoHeight = gs_stPlayer.p_stPicture->height;
    gs_stPlayer.iPlanesSize = av_image_get_buffer_size(AV_PIX_FMT_YUV420P, gs_ulVideoWidth, gs_ulVideoHeight, 1);
    gs_stPlayer.p_ucPlanes = gs_stPlayer.iPlanesSize > 0 ? SDL_malloc(gs_stPlayer.iPlanesSize) : NULL;
    gs_stPlayer.p_ucPixels = SDL_malloc(gs_ulVideoWidth * gs_ulVideoHeight * 4);
    GLI_fn_vGetBlitTexture(&gs_p_vVideoTexture, gs_ulVideoWidth, gs_ulVideoHeight);
    if (gs_p_vVideoTexture == NULL || gs_stPlayer.p_ucPlanes == NULL || gs_stPlayer.p_ucPixels == NULL)
    {
        gs_p_vVideoTexture = NULL;
        VIDSPE_fn_vClose();
        return;
    }
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, 1);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, 1);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    fRatio = (double)((double)stViewAttrib.dwWidth / (double)(gs_ulVideoWidth * 2));
    if (gs_ulVideoHeight * fRatio > stViewAttrib.dwHeight)  /* a screen wider than the video */
        fRatio = (double)stViewAttrib.dwHeight / (double)gs_ulVideoHeight;
    ulWidth = (unsigned int)(gs_ulVideoWidth * fRatio * 2.0f);
    ulHeight = (unsigned int)(gs_ulVideoHeight * fRatio);
    gs_stVideoPlace.lTop = (stViewAttrib.dwHeight - ulHeight) / 2;
    gs_stVideoPlace.lLeft = (stViewAttrib.dwWidth - ulWidth) / 2;
    gs_stVideoPlace.lBottom = gs_stVideoPlace.lTop + ulHeight;
    gs_stVideoPlace.lRight = gs_stVideoPlace.lLeft + ulWidth;
    GLI_fn_vInitInstantFadeIn(4);
    VIDSPE_fn_vPlayLoop();
    gs_p_vVideoTexture = NULL;
    VIDSPE_fn_vClose();
    GLI_fn_vDoCompleteFadeOut(4);
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, 3);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, 3);
}
