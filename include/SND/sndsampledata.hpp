#ifndef SND_SNDSAMPLEDATA_HPP
#define SND_SNDSAMPLEDATA_HPP

#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndcprogramresobj.hpp"

namespace usnd
{
struct tdstSampleFormat
{
    tdstSampleFormat(void) : m_iFormat(0), m_uiNbChannels(0), m_uiFrequency(0), m_ucNbBits(0), m_uwNbBlockBytes(0) {}
    tdstSampleFormat(int iFormat, unsigned char ucNbChannels, unsigned int uiFrequency, unsigned char ucNbBits, unsigned short uwNbBlockBytes)
        : m_iFormat(iFormat), m_uiNbChannels(ucNbChannels), m_uiFrequency(uiFrequency), m_ucNbBits(ucNbBits), m_uwNbBlockBytes(uwNbBlockBytes) {}
    static const int ms_c_iPCM;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

struct tdstSampleBlock
{
    void *f_pvGetData(void) const { return m_pvData; }
    void *f_pvGetSample(unsigned int uiSample) const { return (unsigned char *)m_pvData + m_p_stFormat->m_uwNbBlockBytes * uiSample; }
    const tdstSampleFormat &f_roGetFormat(void) const { return *m_p_stFormat; }
    unsigned int f_uiGetNbSamples(void) const { return m_uiNbSamples; }
    void                   *m_pvData;
    unsigned int            m_uiNbSamples;
    const tdstSampleFormat *m_p_stFormat;
};

class CSampleSource
{
public:
    virtual void fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End) = 0;
};

class CSampleDest
{
public:
    void f_vConnect(CSampleSource *po_Source) { fv_vSetSource(po_Source, 0, 0); }
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput) = 0;
};

class CDeletableSampleSource : public CSampleSource
{
public:
    SND_M_UsndNewDelete
    virtual ~CDeletableSampleSource() {}
};

class CFlowSampleSource : public CDeletableSampleSource
{
public:
    CFlowSampleSource(CSrcFlow *po_Flow);
    virtual ~CFlowSampleSource();
    virtual void fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    CSrcFlow *m_poFlow;
};

class CRingBuffer
{
public:
    CRingBuffer(void);
    ~CRingBuffer();
    unsigned int f_uiGetWritePlace(void **p_pvData);
    void f_vDataWritten(unsigned int uiSize);
    unsigned int f_uiGetReadPlace(void **p_pvData);
    void f_vDataRead(unsigned int uiSize);
    bool f_bIsBufferFull(void);
    CCritSect    m_oCritSect;
    char        *m_pcBuffer;
    char        *m_pcRead;
    char        *m_pcWrite;
    unsigned int m_uiSize;
    bool         m_bEmpty;
    char        *m_pcEnd;
};

class CSampleAhead : public CSampleDest, public CSampleSource, public CNotifTarget
{
public:
    CSampleAhead(void);
    ~CSampleAhead();
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    virtual void fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    void f_vStartAhead(void);
    void f_vFillAhead(void);
    bool f_bIsReady(void);
    void f_vStopAhead(void);
    CRingBuffer  m_oRing;
    CTimer            m_oTimer;
    tdstSampleFormat  m_oFormat;
    CNotifTarget     *m_poTarget;
    CSampleSource *m_poSource;
    unsigned int      m_uiSourceOutput;
    bool              m_bEnd;
    bool              m_bDataRead;
};

class CSampleDump : public CSampleSource, public CSampleDest
{
public:
    CSampleDump(void);
    ~CSampleDump();
    virtual void fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    CStdFileDestFlow  m_oFile;
    unsigned int      m_uiSourceOutput;
    bool              m_bWrite;
    CSampleSource *m_poSource;
};

struct CMarkerNotifInfo
{
    CMarkerNotifInfo(CNotifTarget *po_Target, void *pv_Param) : m_poTarget(po_Target), m_pvParam(pv_Param) {}
    CNotifTarget *m_poTarget;
    void         *m_pvParam;
};
typedef smultimap_class<unsigned int, CMarkerNotifInfo, less<unsigned int> > tdoMarkers;

class CSampleMarkers : public CSampleDest, public CSampleSource
{
public:
    CSampleMarkers(void);
    ~CSampleMarkers();
    virtual void fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput);
    virtual void fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    tdstSampleBlock f_stGetPart(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End, unsigned int uiNbSamples, void *pv_Data);
    void f_vAddMarker(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param);
    void f_vSetEndTarget(CNotifTarget *po_Target, void *pv_Param);
    void f_vSetMarkers(tdoMarkers o_Markers);
    void f_vClearMarkers(void);
    void f_vSetMarkerPos(unsigned int uiPos);
    unsigned int f_uiGetPos(void);
    unsigned int      m_uiPos;
    unsigned int      m_uiSourceOutput;
    tdoMarkers        m_oMarkers;
    tdoMarkers        m_oReached;
    spair<CNotifTarget *, void *> m_oEnd;
    bool              m_bBegin;
    CSampleSource *m_poSource;
};
}

#endif
