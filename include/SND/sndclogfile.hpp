#ifndef SND_SNDCLOGFILE_HPP
#define SND_SNDCLOGFILE_HPP

#include "FIL/Specif/PC_Path.h"
#include "SND/smap.hpp"
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"

namespace usnd
{
struct CLogFile
{
    SND_M_UsndNewDelete
    CLogFile(const char *szFile) : m_oName(szFile), m_p_stFile(NULL)
    {
        if (m_oName.m_oText.size() != 0)
            m_p_stFile = FIL_fn_p_stOpenFile(m_oName.m_oText.c_str(), "wb");
    }
    ~CLogFile()
    {
        if (m_p_stFile)
            fclose(m_p_stFile);
    }
    static bool fs_bPrint(CLogFile *poFile, const char *szFormat, ...);
    CStringHolder m_oName;
    FILE            *m_p_stFile;
    int              m_iUnknown10;
};

struct CLogFileMap : public smap<sstring, CLogFile *, less<sstring> >
{
    ~CLogFileMap();
    static CStringHolder fs_oMakeFileName(const char *szPath, const char *szName, const char *szExtension);
    static sstring fs_oMakeDirectoryName(const char *szPath);
    CLogFile *f_poCreateLogFile(const char *szPath, const char *szName, const char *szExtension);
    CLogFile *f_poFindLogFile(const char *szPath, const char *szName, const char *szExtension);
};
}

#endif
