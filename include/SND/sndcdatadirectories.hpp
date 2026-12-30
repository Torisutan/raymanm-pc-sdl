#ifndef SND_SNDCDATADIRECTORIES_HPP
#define SND_SNDCDATADIRECTORIES_HPP

#include <string.h>
#include "SND/sndcflowcontext.hpp"
#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndfile.h"
#include "SND/sndstdio.h"

namespace usnd
{
class CDirectoryName : public sstring
{
public:
    SND_M_UsndNewDelete
    CDirectoryName(const sstring &ro_Name) : sstring(ro_Name) {}
    bool f_bIsFileIn(const CDirectoryName &ro_Name, CDirectoryName &ro_Result) const
    {
        const char *szName = ro_Name.c_str();
        bool        bAbsolute = szName[0] == '\\' || szName[0] == '/' || (szName[0] && szName[1] == ':');
        bool        bFound = SND_fn_bIsFileExist(bAbsolute ? szName : (*this + ro_Name).c_str());

        if (bFound)
        {
            if (find(ro_Name) != (size_t)-1)
                ro_Result = *this;
            else if (ro_Name.find(*this) != (size_t)-1)
                ro_Result = ro_Name;
            else
            {
                ro_Result = *this;
                ro_Result += ro_Name;
            }
        }
        return bFound;
    }
};

class CDataDirectories
{
public:
    typedef bool (*tdfnCallback)(CDirectoryName *poDirectory, const CDirectoryName &ro_Name, CDirectoryName &ro_Result);
    CDataDirectories(void);
    ~CDataDirectories() { f_vClear(); }
    bool f_bAddDirectory(const char *szDirectory) { return f_bAdd(CDirectoryName(sstring(szDirectory))); }
    bool f_bRemoveDirectory(const char *szDirectory) { return f_bRemove(CDirectoryName(sstring(szDirectory))); }
    bool f_bResolveFileName(char *szPath, const char *szName)
    {
        CDirectoryName o_Result = sstring("");

        return f_bSearch(o_Result, CDirectoryName(sstring(szName))) && strcpy(szPath, o_Result.c_str());
    }
    bool f_bIsKnown(const CDirectoryName &ro_Name) { CDirectoryName o_Result(""); return f_bForEachDirectory(o_Result, ro_Name, fs_bIsSameDirectory); }
    bool f_bIsDirectoryKnown(const char *szDirectory)
    {
        return f_bIsKnown(CDirectoryName(sstring(szDirectory)));
    }
    static bool fs_bIsSameDirectory(CDirectoryName *poDirectory, const CDirectoryName &ro_Name, CDirectoryName &ro_Result);
    static bool fs_bIsFileInDirectory(CDirectoryName *poDirectory, const CDirectoryName &ro_Name, CDirectoryName &ro_Result);
    bool f_bForEachDirectory(CDirectoryName &ro_Result, const CDirectoryName &ro_Name, tdfnCallback pfnCallback);
    bool f_bAdd(CDirectoryName ro_Name);
    void f_vClear(void);
    bool f_bSearch(CDirectoryName &ro_Result, const CDirectoryName &ro_Name)
    {
        return f_bForEachDirectory(ro_Result, ro_Name, fs_bIsFileInDirectory) || m_oNoDirectory.f_bIsFileIn(ro_Name, ro_Result);
    }
    bool f_bRemove(const CDirectoryName &ro_Name);
    struct tdoDirectories : public slist<CDirectoryName *>
    {
        tdoDirectories(void) : slist<CDirectoryName *>(sallocator<CDirectoryName *>()) {}
    };
    tdoDirectories            m_oDirectories;
    CDirectoryName          m_oNoDirectory;
};
}

#endif
