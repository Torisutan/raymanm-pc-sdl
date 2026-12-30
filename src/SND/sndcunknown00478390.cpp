#include "SND/sndcunknown00478390.hpp"
#include <stdio.h>
#include <string.h>

using namespace usnd;

/* 0x00477EA0 */
bool usnd::CUnknown00477EA0::FUN_00477EA0(CUnknown00477EA0 *poFile, const char *szFormat, ...)
{
    bool bResult = false;

    if (szFormat && poFile->m_p_stFile && (int)strlen(szFormat) > 0)
    {
        char         szText[1024];
        char         szPart[1024];
        int          iLength = 0;
        int         *piArgument = (int *)&szFormat;
        const char  *szCurrent = szFormat;

        while (true)
        {
            const char *szNext = strchr(szCurrent + 1, '%');

            if (!szNext)
                szNext = szCurrent + strlen(szCurrent);
            if (*szCurrent == '%')
            {
                const char *szSpace = strchr(szCurrent + 1, ' ');

                if (szSpace && szSpace < szNext)
                    szNext = szSpace;
            }

            int iCount = szNext - szCurrent;

            if (iCount <= 0)
                break;
            if (*szCurrent != '%')
            {
                memcpy(szText + iLength, szCurrent, iCount);
                iLength += iCount;
            }
            else
            {
                memcpy(szPart, szCurrent, iCount);
                szPart[iCount] = 0;
                iLength += sprintf(szText + iLength, szPart, *++piArgument);
            }
            szCurrent = szNext;
        }

        bResult = fwrite(szText, 1, iLength, poFile->m_p_stFile) == (size_t)iLength;
    }
    return bResult;
}

/* 0x00477FE0 */
CUnknown0047E990 usnd::CUnknown00478390::FUN_00477FE0(const char *szPath, const char *szName, const char *szExtension)
{
    sstring o_Name("");

    if (szName)
    {
        o_Name = szName;
        if (szExtension && !strrchr(szName, '.'))
            o_Name.push_back('.');
        o_Name += szExtension;
    }
    else if (szPath)
    {
        const char *szPoint = strrchr(szPath, '.');
        const char *szSlash = strrchr(szPath, '\\');

        if (szPoint && szSlash)
            o_Name += szSlash + 1;
    }
    return o_Name;
}

/* 0x004781A0 */
sstring usnd::CUnknown00478390::FUN_004781A0(const char *szPath)
{
    sstring o_Name("");

    if (szPath)
    {
        const char *szPoint = strrchr(szPath, '.');
        const char *szSlash = strrchr(szPath, '\\');
        const char *szEnd = strrchr(szPath, 0);

        if (szSlash == szEnd)
            o_Name = szPath;
        else if (!szPoint)
        {
            o_Name = szPath;
            o_Name += '\\';
        }
        else
            o_Name.append(szPath, 0, szSlash - szPath + 1);
    }
    return o_Name;
}

/* 0x00478390 */
usnd::CUnknown00478390::~CUnknown00478390()
{
    for (iterator it = begin(); it != end(); it++)
        delete (*it).second;
}

/* 0x00478530 */
CUnknown00477EA0 *usnd::CUnknown00478390::FUN_00478530(const char *szPath, const char *szName, const char *szExtension)
{
    CUnknown0047E990  o_Name(FUN_00477FE0(szPath, szName, szExtension));
    sstring           o_Path(FUN_004781A0(szPath));
    CUnknown00477EA0 *poFile = NULL;
    iterator          o_It;

    if (!o_Name.m_oText.empty() && !o_Path.empty())
    {
        o_It = find(o_Name.m_oText);

        if (o_It != end())
            poFile = (*o_It).second;
        else
        {
            poFile = new CUnknown00477EA0((o_Path + o_Name.m_oText).c_str());
            insert(V(o_Name.m_oText, poFile));
        }
    }
    return poFile;
}

/* 0x004786F0 */
CUnknown00477EA0 *usnd::CUnknown00478390::FUN_004786F0(const char *szPath, const char *szName, const char *szExtension)
{
    CUnknown0047E990  o_Name(FUN_00477FE0(szPath, szName, szExtension));
    sstring           o_Path(FUN_004781A0(szPath));
    CUnknown00477EA0 *poFile = NULL;

    if (!o_Name.m_oText.empty() && !o_Path.empty())
    {
        iterator o_It = find(o_Name.m_oText);

        if (o_It != end())
            poFile = (*o_It).second;
    }
    return poFile;
}
