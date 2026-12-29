#ifndef SND_SNDCUNKNOWN00478390_HPP
#define SND_SNDCUNKNOWN00478390_HPP

#include <windows.h>
#include "FIL/Specif/PC_Path.h"
#include "SND/smap.hpp"
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"

namespace usnd
{
struct CUnknown00477EA0
{
    SND_M_UsndNewDelete
    CUnknown00477EA0(const char *szFile) : m_oName(szFile), m_p_stFile(NULL)
    {
        if (m_oName.m_oText.size() != 0)
            m_p_stFile = FIL_fn_p_stOpenFile(m_oName.m_oText.c_str(), "wb");
    }
    ~CUnknown00477EA0()
    {
        if (m_p_stFile)
            fclose(m_p_stFile);
    }
    static bool FUN_00477EA0(CUnknown00477EA0 *poFile, const char *szFormat, ...);
    CUnknown0047E990 m_oName;
    FILE            *m_p_stFile;
    int              m_iUnknown10;
};

struct CUnknown00478390 : public smap<sstring, CUnknown00477EA0 *, less<sstring> >
{
    ~CUnknown00478390();
    static CUnknown0047E990 FUN_00477FE0(const char *szPath, const char *szName, const char *szExtension);
    static sstring FUN_004781A0(const char *szPath);
    CUnknown00477EA0 *FUN_00478530(const char *szPath, const char *szName, const char *szExtension);
    CUnknown00477EA0 *FUN_004786F0(const char *szPath, const char *szName, const char *szExtension);
};
}

#endif
