#include "SND/sndcdatadirectories.hpp"

using namespace usnd;

/* 0x0046DA30 */
bool usnd::CDataDirectories::fs_bIsSameDirectory(CDirectoryName *poDirectory, const CDirectoryName &ro_Name, CDirectoryName &ro_Result)
{
    return *poDirectory == ro_Name;
}

/* 0x0046DA60 */
bool usnd::CDataDirectories::fs_bIsFileInDirectory(CDirectoryName *poDirectory, const CDirectoryName &ro_Name, CDirectoryName &ro_Result)
{
    return poDirectory->f_bIsFileIn(ro_Name, ro_Result);
}

/* 0x0046DB60 */
usnd::CDataDirectories::CDataDirectories(void) : m_oNoDirectory(sstring(""))
{
    char szDirectory[0x100];

    if (SND_fn_bGetCurrentDirectory(szDirectory, sizeof(szDirectory)))
        f_bAddDirectory(szDirectory);
}

/* 0x0046DCE0 */
bool usnd::CDataDirectories::f_bForEachDirectory(CDirectoryName &ro_Result, const CDirectoryName &ro_Name, tdfnCallback pfnCallback)
{
    bool bFound = false;

    for (slist<CDirectoryName *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
    {
        if (pfnCallback(*o_It, ro_Name, ro_Result))
        {
            bFound = true;
            break;
        }
    }
    return bFound;
}

/* 0x0046DD30 */
bool usnd::CDataDirectories::f_bAdd(CDirectoryName ro_Name)
{
    CDirectoryName o_Result = sstring("");
    bool             bAdded = false;
    char             cLast = ro_Name.at(ro_Name.size() - 1);

    if (cLast != '.')
    {
        if (cLast != '\\')
            ro_Name.append(1, '\\');
        ro_Name.append(1, '.');
    }
    if (f_bSearch(o_Result, ro_Name))
    {
        o_Result.erase(o_Result.size() - 1, 1);
        if (!f_bIsKnown(o_Result))
            m_oDirectories.push_back(new CDirectoryName(o_Result));
        bAdded = true;
    }
    return bAdded;
}

/* 0x0046E000 */
void usnd::CDataDirectories::f_vClear(void)
{
    for (slist<CDirectoryName *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
        delete *o_It;
    m_oDirectories.clear();
}

/* 0x0046E060 */
bool usnd::CDataDirectories::f_bRemove(const CDirectoryName &ro_Name)
{
    CDirectoryName o_Result = sstring("");
    bool             bRemoved = false;

    if (f_bSearch(o_Result, ro_Name))
    {
        for (slist<CDirectoryName *>::iterator o_It = m_oDirectories.begin(); o_It != m_oDirectories.end(); ++o_It)
        {
            if (**o_It == o_Result)
            {
                delete *o_It;
                m_oDirectories.erase(o_It);
                bRemoved = true;
            }
        }
    }
    return bRemoved;
}

/* 0x0046E190 */
const size_t &usnd::fn_ro_uiMin(const size_t &ro_A, const size_t &ro_B) { return ro_B < ro_A ? ro_B : ro_A; }
