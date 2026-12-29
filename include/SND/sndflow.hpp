#ifndef SND_SNDFLOW_HPP
#define SND_SNDFLOW_HPP

#include <stdio.h>
#include "SND/sndcflowcontext.hpp"
#include "SND/sndstdio.h"

extern "C" void *FUN_00468070(void *pv_Dest, const void *pv_Src, unsigned int uiSize);

namespace usnd
{
class CFlow
{
public:
    enum ESEEKMODE
    {
        E_Begin = 0,
        E_End = 1,
        E_Current = 2
    };
    virtual ~CFlow();
    virtual unsigned int fv_uiGetPos(void) = 0;
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode) = 0;
};

class CDestFlow : public virtual CFlow
{
public:
    virtual unsigned int fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount) = 0;
};

class CSrcFlow : public virtual CFlow
{
public:
    virtual bool fv_bIsEnd(void) = 0;
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount) = 0;
};

class CStdFileSrcFlow : public virtual CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CStdFileSrcFlow(void);
    virtual ~CStdFileSrcFlow();
    bool f_bOpen(const char *czName);
    void f_vClose(void);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    tdstStdFile m_stFile;
};

class CStdFileDestFlow : public virtual CDestFlow
{
public:
    SND_M_UsndNewDelete
    CStdFileDestFlow(void);
    virtual ~CStdFileDestFlow();
    void f_vClose(void)
    {
        if (m_stFile.p_stFile)
            FUN_00485460(&m_stFile);
    }
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual unsigned int fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    tdstStdFile m_stFile;
};

class CConfinedSrcFlow : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CConfinedSrcFlow(CSrcFlow &ro_Flow, unsigned int uiSize);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    CSrcFlow    &m_roFlow;
    unsigned int m_uiSize;
    unsigned int m_uiPos;
    unsigned int m_uiBegin;
};

class CUnknown0047E660 : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CUnknown0047E660(const void *pv_Data, unsigned int uiSize);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    unsigned int m_uiPos;
    unsigned int m_uiSize;
    const char  *m_pcData;
};
}

#endif
