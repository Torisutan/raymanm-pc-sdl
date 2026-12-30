#include "FIL/Specif/PC_Path.h"
#include "NET/netgameconfig.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 0x00572EF0 */
clSection::clSection(const char *szName, int iId)
{
    strcpy(m_a128_cName, szName);
    m_iId = iId;
    m_iNbElements = 0;
}

/* 0x00572F60 */
void clSection::fn_vGetText(const char *szKey, const char *szDefault, char *p_cValue, int iSize)
{
    iterator oIt = find(szKey);

    if (oIt != end())
        strncpy(p_cValue, (*oIt).second->m_oValue.c_str(), iSize);
    else
        strncpy(p_cValue, szDefault, iSize);
    p_cValue[iSize] = 0;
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

/* 0x00573320 */
clConfigFile::clConfigFile(const char *szFile)
{
    FILE *p_stFile;
    char  a128_cName[128];
    char  a128_cSection[128];
    char  a128_cKey[128];
    char  a1024_cLine[1024];

    m_iNbSections = 0;
    if (szFile != NULL)
    {
        p_stFile = FIL_fn_p_stOpenFile(szFile, "r");
        if (p_stFile != NULL)
        {
            strcpy(a128_cSection, "");
            while (fgets(a1024_cLine, 1024, p_stFile))
            {
                if (fn_bReadSection(a1024_cLine, a128_cName))
                {
                    clSection *po_Section = new clSection(a128_cName, m_iNbSections);

                    m_iNbSections++;
                    (*this)[a128_cName] = po_Section;
                    strcpy(a128_cSection, a128_cName);
                }
                else if (fn_bReadElement(a1024_cLine, a128_cKey, a128_cName))
                {
                    if (strcmp(a128_cSection, "") != 0)
                        fn_vSetText(a128_cSection, a128_cKey, a128_cName);
                }
            }
            fclose(p_stFile);
        }
    }
}

/* 0x005735E0 */
void clConfigFile::fn_vGetText(const char *szSection, const char *szKey, const char *szDefault, char *p_cValue, int iSize)
{
    iterator oIt = find(szSection);

    if (oIt != end())
        (*oIt).second->fn_vGetText(szKey, szDefault, p_cValue, iSize - 1);
    else
        strncpy(p_cValue, szDefault, iSize - 1);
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

/* 0x005739A0 */
bool clConfigFile::fn_bReadSection(const char *szLine, char *p_cName)
{
    int  iName = 0;
    bool bOpen = false;
    bool bClose = false;
    int  i;

    for (i = 0; i < (int)strlen(szLine); i++)
    {
        switch (szLine[i])
        {
        case '[':
            if (!bClose && !bOpen)
                bOpen = true;
            else
                p_cName[iName++] = szLine[i];
            break;
        case ']':
            if (!bClose && bOpen)
                bClose = true;
            else
                p_cName[iName++] = szLine[i];
            break;
        default:
            p_cName[iName++] = szLine[i];
            break;
        }
        if (bOpen && bClose)
            break;
    }
    p_cName[iName] = 0;
    if (bOpen && bClose)
        return true;
    strcpy(p_cName, "");
    return false;
}

/* 0x00573A60 */
bool clConfigFile::fn_bReadElement(const char *szLine, char *p_cKey, char *p_cValue)
{
    int i = 0;
    int iSize = strlen(szLine);

    while (szLine[i] != '=' && i < iSize)
    {
        p_cKey[i] = szLine[i];
        i++;
    }
    p_cKey[i] = 0;
    if (szLine[i] != '=')
    {
        strcpy(p_cKey, "");
        strcpy(p_cValue, "");
        return false;
    }
    strncpy(p_cValue, &szLine[i + 1], strlen(szLine) - strlen(p_cKey));
    i = strlen(p_cValue) - 1;
    while (p_cValue[i] == '\r' || p_cValue[i] == '\n' || p_cValue[i] == ' ')
    {
        p_cValue[i] = 0;
        i--;
    }
    return true;
}
