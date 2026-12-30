#ifndef SND_SNDCWAVRESDATA_HPP
#define SND_SNDCWAVRESDATA_HPP

#include <string.h>
#include <SDL3/SDL.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndsampledata.hpp"
#include "SND/sndoutput.hpp"

namespace usnd
{
struct tdstRiffHeader
{
    unsigned int m_uiId;
    int          m_iSize;
    unsigned int m_uiType;
};

struct tdstRiffChunk
{
    unsigned int m_uiId;
    int          m_iSize;
};

/* the format, as the file has it */
struct tdstWaveFormat
{
    unsigned short m_uwFormat;
    unsigned short m_uwNbChannels;
    unsigned int   m_uiFrequency;
    unsigned int   m_uiNbBytesPerSec;
    unsigned short m_uwNbBlockBytes;
    unsigned short m_uwNbBits;
};

struct tdstCuePoint
{
    unsigned int m_uiId;
    unsigned int m_uiPosition;
    unsigned int m_uiChunkId;
    unsigned int m_uiChunkStart;
    unsigned int m_uiBlockStart;
    unsigned int m_uiSampleOffset;
};

struct tdstLabeledText
{
    unsigned int   m_uiCueId;
    unsigned int   m_uiSampleLength;
    unsigned int   m_uiPurposeId;
    unsigned short m_uwCountry;
    unsigned short m_uwLanguage;
    unsigned short m_uwDialect;
    unsigned short m_uwCodePage;
};

class CEdiWaveFile
{
public:
    class CCueDescriptor
    {
    public:
        CCueDescriptor(void);
        ~CCueDescriptor();
        sstring          m_oLabel;
        tdstLabeledText *m_p_stText;
        tdstCuePoint     m_stCue;
    };
    SND_M_UsndNewDelete
    CEdiWaveFile(void);
    virtual ~CEdiWaveFile();
    virtual bool fv_bRead(const sstring &ro_Name, bool bLoad);
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual bool fv_bLoadData(CSrcFlow &ro_Flow) = 0;
    virtual void fv_vFreeData(void) = 0;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    void f_vReinit(void);
    unsigned int f_uiReadPaddingBytes(CSrcFlow &ro_Flow);
    void f_vWriteMarkerInfo(CDestFlow &ro_Flow);
    unsigned int f_uiGetMarkerInfoSize(bool bWithCues);
    int           m_iFormatSize;
    unsigned int  m_uiSize;
    void         *m_pvData;
    unsigned int  m_uiDataPos;
    int           m_iNbCues;
    typedef smultimap_class<unsigned int, sstring, less<unsigned int> > tdoMarkers;
    tdoMarkers    m_oMarkers;
    tdstWaveFormat *m_p_stFormat;
    CCueDescriptor *m_poCues;
};

class CWaveFile : public CEdiWaveFile
{
public:
    CWaveFile(void);
    virtual ~CWaveFile();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual bool fv_bLoadData(CSrcFlow &ro_Flow);
    virtual void fv_vFreeData(void);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
};

int fn_bMakeRelativePath(const char *czFrom, const char *czTo, char *czResult, unsigned int uiSize);
int fn_bMakeAbsolutePath(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize);

class CWaveFileIdObj : public CRefIdObj
{
public:
    CWaveFileIdObj(void);
    virtual ~CWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    CEdiWaveFile *f_poGetEdiWaveFile(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    float         m_fVolume;
    bool          m_bExternFile;
    bool          m_bStreamed;
    unsigned int  m_uiPosInFile;
    unsigned int  m_uiSizeInFile;
    CStringHolder m_oPath;
    CStringHolder m_oRelativePath;
    CEdiWaveFile *m_poEdiWaveFile;
    unsigned int  m_uiFileVersion;
};

class CWavResData : public CResData
{
public:
    CWavResData(void);
    virtual ~CWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    float        m_fVolume;
    float        m_fPitch;
    float        m_fPan;
    bool         m_bLoop;
    CUUID        m_oWaveFileId;
    bool         m_bMultiLanguage;
    typedef smap_class<unsigned int, CUUID, less<unsigned int> > tdoWaveFileIds;
    tdoWaveFileIds m_oWaveFileIds;
    bool         m_bStopWhenAsked;
    bool         m_bPositionable;
    CIdObjPtr<CWaveFileIdObj> m_oWaveFile;
};

class CPCStaticSample;

class CPCWaveFileIdObj : public CWaveFileIdObj
{
public:
    CPCWaveFileIdObj(void);
    virtual ~CPCWaveFileIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    CPCStaticSample *m_poPCSample;
};

class CSample : public CSampleDest
{
public:
    SND_M_UsndNewDelete
    virtual ~CSample() {}
    virtual void *fv_pvCreateHandle(void) = 0;
    virtual void fv_vDeleteHandle(void *pv_Handle) = 0;
    virtual bool fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User) { return false; }
    virtual bool fv_bPlay(void *pv_Handle) = 0;
    virtual void fv_vStop(void *pv_Handle) = 0;
    virtual void fv_vPause(void *pv_Handle) = 0;
    virtual void fv_vResume(void *pv_Handle) = 0;
    virtual bool fv_bIsHandlePlaying(void *pv_Handle) = 0;
    virtual void fv_vSetVolume(float f_Volume, void *pv_Handle) = 0;
    virtual float fv_fGetVolume(void *pv_Handle) = 0;
    virtual void fv_vSetPitch(float f_Pitch, void *pv_Handle) = 0;
    virtual float fv_fGetPitch(void *pv_Handle) = 0;
};

class CSample2D : public CSample
{
public:
    virtual void fv_vSetPan(float f_Pan, void *pv_Handle) = 0;
    virtual float fv_fGetPan(void *pv_Handle) = 0;
    virtual void fv_vSetSpace(float f_Space, void *pv_Handle) {}
    virtual float fv_fGetSpace(void *pv_Handle) { return 0.5f; }
};

/* the data of samples and the buffers that have it, counted by its users */
class CSampleBuffers
{
public:
    SND_M_UsndNewDelete
    CSampleBuffers(void *pv_Data, unsigned int uiNbSamples, const tdstSampleFormat &ro_Format)
        : m_p_ucData((unsigned char *)pv_Data), m_uiSize(ro_Format.m_uwNbBlockBytes * uiNbSamples), m_stFormat(ro_Format), m_oBuffers(0)
    {
        SDL_SetAtomicInt(&m_stNbUsers, 0);
    }
    CSampleBuffers(unsigned int uiNbSamples, const tdstSampleFormat &ro_Format)
        : m_p_ucData(NULL), m_uiSize(ro_Format.m_uwNbBlockBytes * uiNbSamples), m_stFormat(ro_Format)
    {
        SDL_SetAtomicInt(&m_stNbUsers, 0);
    }
    ~CSampleBuffers()
    {
        if (m_p_ucData)
            usnd_free(m_p_ucData);
        while (!m_oBuffers.empty())
        {
            fn_vDeleteBuffer(m_oBuffers.front());
            m_oBuffers.pop_front();
        }
    }
    CSampleBuffers *f_poAddUser(void)
    {
        SDL_AddAtomicInt(&m_stNbUsers, 1);
        return this;
    }
    void f_vRemoveUser(void) { if (SDL_AddAtomicInt(&m_stNbUsers, -1) <= 0) f_vDelete(); }
    void f_vDelete(void) { delete this; }
    unsigned char *f_p_ucGetData(void)
    {
        if (!m_p_ucData)
            m_p_ucData = (unsigned char *)usnd_malloc(m_uiSize);
        return m_p_ucData;
    }
    void f_vAddBuffer(tdstSoundBuffer *p_stBuffer) { m_oBuffers.push_front(p_stBuffer); }
    tdstSoundBuffer *f_p_stGetBuffer(void)
    {
        tdstSoundBuffer *p_stBuffer = NULL;

        if (!m_oBuffers.empty())
        {
            p_stBuffer = m_oBuffers.front();
            m_oBuffers.pop_front();
        }
        return p_stBuffer;
    }
    SDL_AtomicInt  m_stNbUsers;
    unsigned char *m_p_ucData;
    unsigned int   m_uiSize;
    tdstSampleFormat m_stFormat;
    struct tdoBuffers : public slist<tdstSoundBuffer *>
    {
        tdoBuffers(void) {}
        tdoBuffers(int) : slist<tdstSoundBuffer *>(0) {}
    };
    tdoBuffers m_oBuffers;
};

class CPCSound
{
public:
    static const int ms_c_iStartAsked;
    static const int ms_c_iPlaying;
    static const int ms_c_iPauseAsked;
    static const int ms_c_iPaused;
    static const int ms_c_iStopAsked;
    static const int ms_c_iStopped;
    SND_M_UsndNewDelete
    CPCSound(CSampleBuffers *po_Samples)
        : m_p_stBuffer(NULL), m_uiPos(0), m_pfn_vProc(NULL), m_pvUser(NULL), m_poSamples(po_Samples->f_poAddUser()),
          m_poNext(NULL), m_bToDelete(false), m_fVolume(1.0f), m_fPitch(1.0f), m_bLoop(false)
    {
        SDL_SetAtomicInt(&m_stState, ms_c_iStopped);
        ms_oSoundsCritSect.f_vEnter();
        ms_oSounds.push_front(this);
        ms_oSoundsCritSect.f_vLeave();
    }
    virtual ~CPCSound() { m_poSamples->f_vRemoveUser(); }
    virtual bool fv_bStart(void);
    virtual bool fv_bUpdate(bool bStart);
    bool f_bChangeState(int iFrom, int iTo)
    {
        return SDL_CompareAndSwapAtomicInt(&m_stState, iFrom, iTo);
    }
    void f_vStop(void)
    {
        if (f_bChangeState(ms_c_iPlaying, ms_c_iStopAsked) || f_bChangeState(ms_c_iPauseAsked, ms_c_iStopAsked))
            return;
        if (f_bChangeState(ms_c_iStartAsked, ms_c_iStopped))
        {
            if (m_pfn_vProc)
                m_pfn_vProc(m_pvUser);
        }
        else if (f_bChangeState(ms_c_iPaused, ms_c_iStopped))
        {
            if (m_pfn_vProc)
                m_pfn_vProc(m_pvUser);
        }
    }
    void f_vSetProc(void (*pfn_vProc)(void *), void *pv_User)
    {
        m_pvUser = pv_User;
        m_pfn_vProc = pfn_vProc;
    }
    bool f_bIsRunning(void) { return SDL_GetAtomicInt(&m_stState) != ms_c_iStopped; }
    void f_vReleaseBuffer(void)
    {
        fn_vStop(m_p_stBuffer);
        m_uiPos = fn_uiGetPos(m_p_stBuffer);
        m_poSamples->f_vAddBuffer(m_p_stBuffer);
        m_p_stBuffer = NULL;
    }
    void f_vCallProc(void)
    {
        if (m_pfn_vProc)
            m_pfn_vProc(m_pvUser);
    }
    void f_vUpdate(void)
    {
        fn_vSetVolume(m_p_stBuffer, m_fVolume);
        fn_vSetFrequency(m_p_stBuffer, (double)m_poSamples->m_stFormat.m_uiFrequency * m_fPitch);
    }
    tdstSoundBuffer *m_p_stBuffer;
    unsigned int        m_uiPos;
    SDL_AtomicInt       m_stState;
    void              (*m_pfn_vProc)(void *);
    void               *m_pvUser;
    CSampleBuffers   *m_poSamples;
    CPCSound   *m_poNext;
    bool                m_bToDelete;
    float               m_fVolume;
    float               m_fPitch;
    bool                m_bLoop;
    static slist_class<CPCSound *> ms_oSounds;
    static CCritSect                 ms_oSoundsCritSect;
};

class CPCStaticSound : public CPCSound
{
public:
    CPCStaticSound(CSampleBuffers *po_Samples) : CPCSound(po_Samples), m_fPan(0.5f) {}
    virtual bool fv_bUpdate(bool bStart);
    float m_fPan;
};

class CPCStaticSample : public CSample2D
{
public:
    CPCStaticSample(unsigned int uiNbSamples, const tdstSampleFormat &ro_Format);
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    virtual ~CPCStaticSample();
    virtual void *fv_pvCreateHandle(void);
    virtual void fv_vDeleteHandle(void *pv_Handle);
    virtual bool fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(void *pv_Handle);
    virtual void fv_vStop(void *pv_Handle);
    virtual void fv_vPause(void *pv_Handle);
    virtual void fv_vResume(void *pv_Handle);
    virtual bool fv_bIsHandlePlaying(void *pv_Handle);
    virtual void fv_vSetVolume(float f_Volume, void *pv_Handle);
    virtual float fv_fGetVolume(void *pv_Handle);
    virtual void fv_vSetPitch(float f_Pitch, void *pv_Handle);
    virtual float fv_fGetPitch(void *pv_Handle);
    virtual void fv_vSetPan(float f_Pan, void *pv_Handle);
    virtual float fv_fGetPan(void *pv_Handle);
    virtual bool fv_bLoadSamples(void);
    void f_vSetLoop(void);
    CPCStaticSound *f_poGetSound(void)
    {
        CPCStaticSound *po_Sound = m_oSounds.front();

        m_oSounds.pop_front();
        return po_Sound;
    }
    tdstSampleFormat m_oFormat;
    unsigned int     m_uiSourceOutput;
    unsigned int              m_uiNbSamples;
    bool                      m_bLoop;
    slist<CPCStaticSound *> m_oSounds;
    CSampleSource         *m_poSource;
    CSampleBuffers         *m_poSamples;
};

class CPCStreamSample;

class CPCStreamSound : public CPCSound
{
public:
    CPCStreamSound(CSampleBuffers *po_Samples)
        : CPCSound(po_Samples), m_fPan(0.5f), m_poStream(NULL), m_iNbBytes(0), m_bSecondHalf(true),
          m_bSilent(false)
    {
        SDL_SetAtomicInt(&m_stNbHalves, 0);
    }
    virtual bool fv_bStart(void);
    virtual bool fv_bUpdate(bool bStart);
    bool f_bFillHalf(unsigned int uiSize);
    bool f_bStart(CPCStreamSample *po_Stream)
    {
        g_oPlayCritSect.f_vEnter();
        m_poStream = po_Stream;
        m_bSecondHalf = true;
        g_oPlayCritSect.f_vLeave();
        m_bLoop = true;
        return f_bChangeState(ms_c_iStopped, ms_c_iStartAsked);
    }
    void f_vSetStream(CPCStreamSample *po_Stream)
    {
        g_oPlayCritSect.f_vEnter();
        m_poStream = po_Stream;
        g_oPlayCritSect.f_vLeave();
    }
    void f_vSetSilent(bool bSilent)
    {
        g_oPlayCritSect.f_vEnter();
        m_bSilent = bSilent;
        g_oPlayCritSect.f_vLeave();
    }
    float             m_fPan;
    CPCStreamSample *m_poStream;
    SDL_AtomicInt     m_stNbHalves;     /* +0x38: played and not yet filled again */
    int               m_iNbBytes;       /* given to the buffer and not yet played */
    bool              m_bSecondHalf;
    bool              m_bSilent;
};

class CPCStreamSample : public CSample2D
{
public:
    CPCStreamSample(unsigned int uiNbSamples, const tdstSampleFormat &ro_Format);
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    virtual ~CPCStreamSample();
    virtual void *fv_pvCreateHandle(void);
    virtual void fv_vDeleteHandle(void *pv_Handle);
    virtual bool fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(void *pv_Handle);
    virtual void fv_vStop(void *pv_Handle);
    virtual void fv_vPause(void *pv_Handle);
    virtual void fv_vResume(void *pv_Handle);
    virtual bool fv_bIsHandlePlaying(void *pv_Handle);
    virtual void fv_vSetVolume(float f_Volume, void *pv_Handle);
    virtual float fv_fGetVolume(void *pv_Handle);
    virtual void fv_vSetPitch(float f_Pitch, void *pv_Handle);
    virtual float fv_fGetPitch(void *pv_Handle);
    virtual void fv_vSetPan(float f_Pan, void *pv_Handle);
    virtual float fv_fGetPan(void *pv_Handle);
    unsigned int f_uiReadSamples(void *pv_Data);
    tdstSampleFormat m_oFormat;
    unsigned int     m_uiSourceOutput;
    unsigned int      m_uiNbSamples;
    CPCStreamSound *m_poSound;
    CSampleSource *m_poSource;
    CSampleBuffers *m_poSamples;
};

class CPCWavResData : public CWavResData
{
public:
    CPCWavResData(void);
    virtual ~CPCWavResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual CResObj *fv_poCreateResObj(void);
    void f_vResObjDestroyed(CResObj *po_Obj);
    void f_vLoadSample(void);
    void f_vFreeSample(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    int               m_iNbResObjs;
    CSample2D *m_poSample;
};

class C2DParams
{
public:
    C2DParams(void);
    float m_fPan;
    float m_fPitch;
    float m_fVol;
    float m_fSpace;
};

class CWavResObj : public CResObj
{
public:
    CWavResObj(CWavResData &ro_ResData);
    virtual ~CWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual bool fv_bIsPlaying(void);
    void f_vSetVolume(float f_Volume);
    float f_fGetVolume(void);
    void f_vSet2DParams(const C2DParams &ro_Params);
    C2DParams         m_o2DParams;
    void             *m_pvHandle;
    CSample2D *m_poSample;
};

class CPCWavResObj : public CWavResObj
{
public:
    CPCWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCWavResObj();
};

class CEndNotifier : public CNotifTarget
{
public:
    typedef void (*tdfnProc)(void *);
    static void *fs_pvGetUser(CNotifTarget *po_This);
    static tdfnProc fs_pfn_vGetProc(void);
    static void fs_vNotifyEnd(void *pv_This);
};

class CPCEmptyWavResObj : public CPCWavResObj
{
public:
    CPCEmptyWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCEmptyWavResObj() {}
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param) {}
};

class CPCStaticWavResObj : public CPCWavResObj, public CNotifTarget
{
public:
    CPCStaticWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStaticWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    CNotifTarget *m_poEndTarget;
};

class CPCStreamAheadSample : public CNotifTarget, public CSample2D
{
public:
    CPCStreamAheadSample(const tdstSampleFormat &ro_Format);
    virtual ~CPCStreamAheadSample();
    SND_M_UsndNewDelete
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    virtual void *fv_pvCreateHandle(void);
    virtual void fv_vDeleteHandle(void *pv_Handle);
    virtual bool fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User);
    virtual bool fv_bPlay(void *pv_Handle);
    virtual void fv_vStop(void *pv_Handle);
    virtual void fv_vPause(void *pv_Handle);
    virtual void fv_vResume(void *pv_Handle);
    virtual bool fv_bIsHandlePlaying(void *pv_Handle);
    virtual void fv_vSetVolume(float f_Volume, void *pv_Handle);
    virtual float fv_fGetVolume(void *pv_Handle);
    virtual void fv_vSetPitch(float f_Pitch, void *pv_Handle);
    virtual float fv_fGetPitch(void *pv_Handle);
    virtual void fv_vSetPan(float f_Pan, void *pv_Handle);
    virtual float fv_fGetPan(void *pv_Handle);
    CSampleAhead  m_oAhead;
    CSampleMarkers  m_oMarkers;
    CSampleMarkers  m_oMarkers2;
    CSampleDump  m_oDump;
    void             *m_pvHandle;
    bool              m_bWaiting;
    CPCStreamSample *m_poStream;
};

struct tdstMarkerTarget
{
    const sstring *m_po_Name;
    CNotifTarget  *m_poTarget;
};

class CPCStreamWavResObj : public CPCWavResObj, public CNotifTarget
{
public:
    CPCStreamWavResObj(CPCWavResData &ro_ResData);
    virtual ~CPCStreamWavResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vPlay(void);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    void f_vTakeOverStream(CPCStreamWavResObj *po_Other);
    void f_vSetMarkerTarget(const sstring *po_Name, CNotifTarget *po_Target);
    CSrcFlow         *m_poFlow;
    CSrcFlow         *m_poFile;
    CDeletableSampleSource *m_poSource;
    CPCStreamWavResObj *m_poNext;
    CNotifTarget     *m_poEndTarget;
    int               a6_iUnknown40[6];
    tdoMarkers        m_oMarkers;
    tdoMarkers        m_oMarkers64;
    CNotifTarget     *m_poLoopTarget;
    CNotifTarget     *m_poAllTarget;
    CNotifTarget     *m_poNameTarget;
    const sstring    *m_poName;
    int               m_iPos;
    CPCStreamWavResObj *m_poNextStream;
    static CPCStreamWavResObj *ms_poFirstStream;   /* all of them: one that goes is taken out of the others' m_poNext */
};
}

#endif
