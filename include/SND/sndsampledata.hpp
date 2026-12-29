#ifndef SND_SNDSAMPLEDATA_HPP
#define SND_SNDSAMPLEDATA_HPP

#include <windows.h>
#include "SND/sndflow.hpp"
#include "SND/sndthread.hpp"
#include "SND/sndcprogramresobj.hpp"

namespace usnd
{
struct sUnknown0047DA30
{
    sUnknown0047DA30(void) : m_iUnknown0(0), m_uiNbChannels(0), m_uiFrequency(0), m_ucNbBits(0), m_uwNbBlockBytes(0) {}
    sUnknown0047DA30(int iFormat, unsigned char ucNbChannels, unsigned int uiFrequency, unsigned char ucNbBits, unsigned short uwNbBlockBytes)
        : m_iUnknown0(iFormat), m_uiNbChannels(ucNbChannels), m_uiFrequency(uiFrequency), m_ucNbBits(ucNbBits), m_uwNbBlockBytes(uwNbBlockBytes) {}
    static const int ms_iUnknown00583F74;
    int            m_iUnknown0;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

struct sUnknown0047D810
{
    void *f_pvGetData(void) const { return m_pvData; }
    void *f_pvGetSample(unsigned int uiSample) const { return (unsigned char *)m_pvData + m_p_stFormat->m_uwNbBlockBytes * uiSample; }
    const sUnknown0047DA30 &f_roGetFormat(void) const { return *m_p_stFormat; }
    unsigned int f_uiUnknownGetNbSamples(void) const { return m_uiNbSamples; }
    void                   *m_pvData;
    unsigned int            m_uiNbSamples;
    const sUnknown0047DA30 *m_p_stFormat;
};

class CUnknown0058476C
{
public:
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End) = 0;
};

class CUnknown00584760
{
public:
    void f_vConnect(CUnknown0058476C *po_Source) { fv_vUnknown0(po_Source, 0, 0); }
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown) = 0;
};

class CUnknown00584770 : public CUnknown0058476C
{
public:
    SND_M_UsndNewDelete
    virtual ~CUnknown00584770() {}
};

class CUnknown0047D990 : public CUnknown00584770
{
public:
    CUnknown0047D990(CSrcFlow *po_Flow);
    virtual ~CUnknown0047D990();
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    CSrcFlow *m_poFlow;
};

class CUnknown0048E5A0
{
public:
    CUnknown0048E5A0(void);
    ~CUnknown0048E5A0();
    unsigned int FUN_0048E630(void **p_pvData);
    void FUN_0048E680(unsigned int uiSize);
    unsigned int FUN_0048E6D0(void **p_pvData);
    void FUN_0048E740(unsigned int uiSize);
    bool FUN_0048E790(void);
    CCritSect    m_oCritSect;
    char        *m_pcBuffer;
    char        *m_pcRead;
    char        *m_pcWrite;
    unsigned int m_uiSize;
    bool         m_bEmpty;
    char        *m_pcEnd;
};

class CUnknown0048E7B0 : public CUnknown00584760, public CUnknown0058476C, public CNotifTarget
{
public:
    CUnknown0048E7B0(void);
    ~CUnknown0048E7B0();
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    void FUN_0048EA10(void);
    void FUN_0048EA50(void);
    bool FUN_0048EAD0(void);
    void FUN_0048EAF0(void);
    CUnknown0048E5A0  m_oRing;
    CTimer            m_oTimer;
    sUnknown0047DA30  m_oFormat;
    CNotifTarget     *m_poTarget;
    CUnknown0058476C *m_poSource;
    unsigned int      m_uiUnknown50;
    bool              m_bEnd;
    bool              m_bUnknown55;
};

class CUnknown0048E4E0 : public CUnknown0058476C, public CUnknown00584760
{
public:
    CUnknown0048E4E0(void);
    ~CUnknown0048E4E0();
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    CStdFileDestFlow  m_oFile;
    unsigned int      m_uiUnknown24;
    bool              m_bWrite;
    CUnknown0058476C *m_poSource;
};

struct CMarkerNotifInfo
{
    CMarkerNotifInfo(CNotifTarget *po_Target, void *pv_Param) : m_poTarget(po_Target), m_pvParam(pv_Param) {}
    CNotifTarget *m_poTarget;
    void         *m_pvParam;
};
typedef smultimap_class<unsigned int, CMarkerNotifInfo, less<unsigned int> > tdoMarkers;

class CUnknown00486080 : public CUnknown00584760, public CUnknown0058476C
{
public:
    CUnknown00486080(void);
    ~CUnknown00486080();
    virtual void fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown);
    virtual void fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End);
    sUnknown0047D810 FUN_004864D0(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End, unsigned int uiNbSamples, void *pv_Data);
    void FUN_00486590(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param);
    void FUN_00486720(CNotifTarget *po_Target, void *pv_Param);
    void FUN_00486740(tdoMarkers o_Markers);
    void FUN_00486880(void);
    void FUN_004A6360(unsigned int uiPos);
    unsigned int f_uiGetPos(void);
    unsigned int      m_uiPos;
    unsigned int      m_uiUnknownC;
    tdoMarkers        m_oMarkers;
    tdoMarkers        m_oReached;
    spair<CNotifTarget *, void *> m_oEnd;
    bool              m_bBegin;
    CUnknown0058476C *m_poSource;
};
}

#endif
