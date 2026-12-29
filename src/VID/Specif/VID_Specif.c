#include "CPA_std.h"
#include <SDL3/SDL.h>
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <stdio.h>
#include <string.h>
#include "ERM/CpaError.h"
#include "TMR/Specif/SDL_Timer.h"
#include "GLD/GLD_Pub.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Anal.h"
#include "VID/VID_Pub.h"
#include "VID/Specif/VID_Specif.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/GameITF.h"
#include "GAM/specif/PC/LoadGame.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/SDL_Render.h"
#include "SND/sndactor.h"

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
    unsigned long    ulFrame;               /* number of the decoded picture */
    unsigned long    ulStart;               /* when the first one was shown */
    unsigned long    ulPaused;              /* when the game was paused */
} VID_tdstPlayer;

static VID_tdstPlayer gs_stPlayer;                       /* in the place of the Bink handle at 0x0080EFC0 */
static IPT_tdxHandleToEntryElement DAT_0080F024;         /* 0x0080F024 */
SDL_GPUTexture *DAT_0080F028;                         /* 0x0080F028 */
long DAT_0080F030;                                    /* 0x0080F030 */
unsigned long DAT_0080F034;                           /* 0x0080F034 */
unsigned long DAT_0080F038;                          /* 0x0080F038 */
struct
{
    long lTop;
    long lBottom;
    long lLeft;
    long lRight;
} DAT_0080F03C;                                             /* 0x0080F03C, place of the video on the screen */
unsigned char DAT_0080F04C;                             /* 0x0080F04C */
unsigned long DAT_005C0258 = 0;                      /* 0x005C0258 */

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
static unsigned char VIDSPE_fn_bOpen(const char *szName, long lVolume)
{
    VID_tdstPlayer *p_stPlayer = &gs_stPlayer;
    char szPath[MAX_PATH];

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
static unsigned long VIDSPE_fn_ulGetTime(unsigned long ulFrame)
{
    AVRational stRate = gs_stPlayer.p_stFile->streams[gs_stPlayer.iPictureStream]->avg_frame_rate;

    return (unsigned long)((unsigned long long)ulFrame * 1000 * stRate.den / stRate.num);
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
void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    DAT_0080F030 = ulVideoSoundVolume * 206;
}

/* 0x0040BEF0 */
void FUN_0040BEF0(void)
{
    FUN_004245A0(DAT_0080F034, DAT_0080F038, DAT_0080F03C.lLeft, DAT_0080F03C.lTop, DAT_0080F03C.lRight, DAT_0080F03C.lBottom);
    FUN_0040FAA0();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
}

/* 0x0040BFA0 */
void FUN_0040BFA0(void)
{
    if (gs_stPlayer.p_stFile && DAT_0080F028)
        DAT_0080F028 = NULL;
}

/* 0x0040BFD0 */
void FUN_0040BFD0(void)
{
    if (gs_stPlayer.p_stFile && !DAT_0080F028)
    {
        FUN_004243D0(&DAT_0080F028, DAT_0080F034, DAT_0080F038);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 3);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 3);
    }
}

/* 0x0040BC70. The decoded picture goes to the screen */
static void FUN_0040BC70(void)
{
    AVFrame *p_stFrame = gs_stPlayer.p_stFrame;

    if (DAT_0080F028 == NULL || p_stFrame->format != AV_PIX_FMT_YUV420P || p_stFrame->width != DAT_0080F034 || p_stFrame->height != DAT_0080F038
        || av_image_copy_to_buffer(gs_stPlayer.p_ucPlanes, gs_stPlayer.iPlanesSize, (const uint8_t * const *)p_stFrame->data,
                                   p_stFrame->linesize, p_stFrame->format, p_stFrame->width, p_stFrame->height, 1) < 0)
        return;
    SDL_ConvertPixelsAndColorspace(p_stFrame->width, p_stFrame->height, SDL_PIXELFORMAT_IYUV, SDL_COLORSPACE_BT601_LIMITED, 0,
                                   gs_stPlayer.p_ucPlanes, p_stFrame->width, SDL_PIXELFORMAT_XRGB8888, SDL_COLORSPACE_SRGB, 0,
                                   gs_stPlayer.p_ucPixels, p_stFrame->width * 4);
    GLI_fn_vLoadTexture(DAT_0080F028, p_stFrame->width, p_stFrame->height, 1, SDL_PIXELFORMAT_XRGB8888, gs_stPlayer.p_ucPixels);
    FUN_0040BEF0();
}

/* 0x0040BB20 */
static void FUN_0040BB20(void)
{
    const bool *a_bKey = SDL_GetKeyboardState(NULL);
    unsigned char bMore = VIDSPE_fn_bNextFrame();

    while (!DAT_0080F04C)
    {
        gs_stPlayer.ulStart = TMR_fn_ulGetTicks();
        gs_stPlayer.ulFrame = 0;
        SDL_ResumeAudioStreamDevice(gs_stPlayer.p_stOutput);
        while (!DAT_0080F04C && bMore)
        {
            FUN_004014A0();
            if (GAM_PC_fn_bExitEventOrEndOfGame())
                DAT_0080F04C = 1;
            if (TMR_fn_ulGetTicks() - gs_stPlayer.ulStart >= VIDSPE_fn_ulGetTime(gs_stPlayer.ulFrame))
            {
                FUN_0040BC70();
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
                if ((DAT_0080F024 && IPT_fn_bIsJustValidated(DAT_0080F024)) || a_bKey[SDL_SCANCODE_ESCAPE] || a_bKey[SDL_SCANCODE_SPACE])
                    DAT_0080F04C = 1;
            }
            if (a_bKey[SDL_SCANCODE_E] && DAT_005C0258 == 0)
                DAT_005C0258 = 1;
            else if (a_bKey[SDL_SCANCODE_S] && DAT_005C0258 == 1)
                DAT_005C0258 = 2;
            else if (a_bKey[SDL_SCANCODE_C] && DAT_005C0258 == 2)
                DAT_005C0258 = 3;
            else if (DAT_005C0258 == 3)
            {
                DAT_005C0258 = 0;
                DAT_0080F04C = 1;
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !DAT_0080F04C
            && av_seek_frame(gs_stPlayer.p_stFile, gs_stPlayer.iPictureStream, 0, AVSEEK_FLAG_BACKWARD) >= 0)
        {
            avcodec_flush_buffers(gs_stPlayer.p_stPicture);
            if (gs_stPlayer.p_stSound != NULL)
                avcodec_flush_buffers(gs_stPlayer.p_stSound);
            bMore = VIDSPE_fn_bNextFrame();
        }
        if (!bMore)
            DAT_0080F04C = 1;
    }
}

/* 0x0040B780. A video that is missing or cannot be read is left out */
void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, long lVolume)
{
    char szFileName[MAX_PATH];
    GLD_tdstViewportAttributes stViewAttrib;
    unsigned char ucVideoNumber = VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber;
    double fRatio;
    unsigned long ulWidth, ulHeight;

    DAT_0080F024 = IPT_fn_hGetEntryActionHandle("StopVideo");
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
    if (p_szDirectFileName == NULL)
    {
        SDL_snprintf(szFileName, sizeof(szFileName), "%s\\%s", FUN_0050CB80(), VID_g_stGeneralVideos.p_stVideos[ucVideoNumber].p_szVideoFileName);
        p_szDirectFileName = szFileName;
    }
    if (!VIDSPE_fn_bOpen(p_szDirectFileName, lVolume == -1 ? DAT_0080F030 : lVolume))
        return;
    DAT_0080F04C = 0;
    DAT_0080F034 = gs_stPlayer.p_stPicture->width;
    DAT_0080F038 = gs_stPlayer.p_stPicture->height;
    gs_stPlayer.iPlanesSize = av_image_get_buffer_size(AV_PIX_FMT_YUV420P, DAT_0080F034, DAT_0080F038, 1);
    gs_stPlayer.p_ucPlanes = gs_stPlayer.iPlanesSize > 0 ? SDL_malloc(gs_stPlayer.iPlanesSize) : NULL;
    gs_stPlayer.p_ucPixels = SDL_malloc(DAT_0080F034 * DAT_0080F038 * 4);
    FUN_004243D0(&DAT_0080F028, DAT_0080F034, DAT_0080F038);
    if (DAT_0080F028 == NULL || gs_stPlayer.p_ucPlanes == NULL || gs_stPlayer.p_ucPixels == NULL)
    {
        DAT_0080F028 = NULL;
        VIDSPE_fn_vClose();
        return;
    }
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, 1);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, 1);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    fRatio = (double)((double)stViewAttrib.dwWidth / (double)(DAT_0080F034 * 2));
    ulWidth = (unsigned long)(DAT_0080F034 * fRatio * 2.0f);
    ulHeight = (unsigned long)(DAT_0080F038 * fRatio);
    DAT_0080F03C.lTop = (stViewAttrib.dwHeight - ulHeight) / 2;
    DAT_0080F03C.lLeft = (stViewAttrib.dwWidth - ulWidth) / 2;
    DAT_0080F03C.lBottom = DAT_0080F03C.lTop + ulHeight;
    DAT_0080F03C.lRight = DAT_0080F03C.lLeft + ulWidth;
    GLI_fn_vInitInstantFadeIn(4);
    FUN_0040BB20();
    DAT_0080F028 = NULL;
    VIDSPE_fn_vClose();
    GLI_fn_vDoCompleteFadeOut(4);
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    GLD_bClearViewportWithChoice(0, 0, 3);
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GLD_bClearViewportWithChoice(0, 0, 3);
}
