#include <SDL3/SDL_stdinc.h>
#include "FIL/Specif/PC_Path.h"
#include "NET/netgameconfig.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 0x00572EF0 */
clSection::clSection(const char *szName, int iId)
{
    SDL_strlcpy(m_a128_cName, szName, sizeof(m_a128_cName));
    m_iId = iId;
    m_iNbElements = 0;
}

/* 0x00572F60 */
const char *clSection::fn_szGetText(const char *szKey, const char *szDefault)
{
    iterator oIt = find(szKey);

    return oIt != end() ? (*oIt).second->m_oValue.c_str() : szDefault;
}

/* 0x00573040 */
int clSection::fn_iGetInt(const char *szKey, int iDefault)
{
    iterator oIt = find(szKey);

    if (oIt != end() && (*oIt).second->m_oValue.size() != 0)
        return atoi((*oIt).second->m_oValue.c_str());
    return iDefault;
}

/* 0x00573110 */
void clSection::fn_vSetText(const char *szKey, const char *szValue)
{
    iterator oIt = find(szKey);

    if (oIt == end())
    {
        clElement *po_Element = new clElement(szValue, m_iNbElements);

        m_iNbElements++;
        (*this)[szKey] = po_Element;
    }
    else
        (*oIt).second->m_oValue = szValue;
}

/* 0x005739A0 */
/* a line "[NAME]": cuts it to the name */
static char *fn_szReadSection(char *szLine)
{
    char *szName = strchr(szLine, '[');
    char *szEnd = szName ? strchr(szName, ']') : NULL;

    if (!szEnd)
        return NULL;
    *szEnd = 0;
    return szName + 1;
}

/* 0x00573A60 */
/* a line "KEY=VALUE": cuts it to the key and gives the value */
static char *fn_szReadElement(char *szLine)
{
    char *szValue = strchr(szLine, '=');
    int   iSize;

    if (!szValue)
        return NULL;
    *szValue++ = 0;
    iSize = strlen(szValue);
    while (iSize > 0 && strchr("\r\n ", szValue[iSize - 1]))
        szValue[--iSize] = 0;
    return szValue;
}

/* 0x00573320 */
clConfigFile::clConfigFile(const char *szFile)
{
    char  a1024_cLine[1024];
    char *szText;
    FILE *p_stFile = szFile ? FIL_fn_p_stOpenFile(szFile, "r") : NULL;
    clSection *po_Section = NULL;

    m_iNbSections = 0;
    if (p_stFile == NULL)
        return;
    while (fgets(a1024_cLine, sizeof(a1024_cLine), p_stFile))
    {
        if ((szText = fn_szReadSection(a1024_cLine)) != NULL)
        {
            erase(szText);
            po_Section = new clSection(szText, m_iNbSections++);
            (*this)[szText] = po_Section;
        }
        else if ((szText = fn_szReadElement(a1024_cLine)) != NULL && po_Section)
            po_Section->fn_vSetText(a1024_cLine, szText);
    }
    fclose(p_stFile);
}

/* 0x005735E0 */
void clConfigFile::fn_vGetText(const char *szSection, const char *szKey, const char *szDefault, char *p_cValue, int iSize)
{
    iterator oIt = find(szSection);

    SDL_strlcpy(p_cValue, oIt != end() ? (*oIt).second->fn_szGetText(szKey, szDefault) : szDefault, iSize);
}

/* 0x005736E0 */
int clConfigFile::fn_iGetInt(const char *szSection, const char *szKey, int iDefault)
{
    iterator oIt = find(szSection);

    if (oIt == end())
        return iDefault;
    return (*oIt).second->fn_iGetInt(szKey, iDefault);
}

/* 0x005737B0 */
void clConfigFile::fn_vSetText(const char *szSection, const char *szKey, const char *szValue)
{
    iterator oIt = find(szSection);

    if (oIt != end())
        (*oIt).second->fn_vSetText(szKey, szValue);
    else
    {
        clSection *po_Section = new clSection(szSection, m_iNbSections);

        m_iNbSections++;
        po_Section->fn_vSetText(szKey, szValue);
        (*this)[szSection] = po_Section;
    }
}
