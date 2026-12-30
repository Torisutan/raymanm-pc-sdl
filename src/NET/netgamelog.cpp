#include "FIL/Specif/PC_Path.h"
#include "NET/netgamelog.hpp"
#include "NET/netsession.h"

/* 0x0056EDA0 */
clTraces::clTraces(const char *szName, int iLevel, unsigned char ucMode)
{
    m_iTime = time(NULL);
    strcpy(m_a256_cName, szName ? szName : "");
    m_ucMode = ucMode;
    m_p_stFile = NULL;
    if (szName)
        fn_vOpenFile();
    m_p_iTypes = NULL;
    if (iLevel < 0)
    {
        m_iLevel = -iLevel;
        m_bPrint = true;
    }
    else
    {
        m_iLevel = iLevel;
        m_bPrint = false;
    }
}

/* 0x0056EE70 */
clTraces::~clTraces()
{
    if (m_p_stFile)
        fclose(m_p_stFile);
    if (m_p_iTypes)
        NET_fn_vFree(m_p_iTypes);
}

/* 0x0056EEA0 */
bool clTraces::fn_bTraceMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, clMessage *po_Message)
{
    short wType;
    std::stringstream oStream;
    char  a128_cDate[128];
    char  a128_cName[128];

    fn_vCheckAge();
    if (iLevel <= m_iLevel)
    {
        if (!fn_bIsTypeTraced(po_Message->m_ucType))
            return true;
        if (po_Message->m_ucType == 0xD1 && po_Message->m_ucKind == 0)
        {
            if (!((clGSMessage *)po_Message)->m_poData->fn_bGetShort(&wType, 0))
            {
                clDataList oList;

                ((clGSMessage *)po_Message)->m_poData->fn_bGetList(&oList, 1);
                oList.fn_bGetShort(&wType, 0);
            }
            if (!fn_bIsTypeTraced((unsigned short)wType))
                return true;
        }
        fn_vGetDate(a128_cDate);
        if (strcmp(szName, ""))
            sprintf(a128_cName, "[%s]", szName);
        else
            sprintf(a128_cName, "[%s]", szKind);
        oStream << a128_cDate << " [" << szAction << "] " << a128_cName << " ";
        po_Message->fv_vPrintTo(oStream);
        oStream << std::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                fn_vOpenFile();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    return false;
}

/* 0x0056F230 */
bool clTraces::fn_bTraceGSMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, unsigned char ucType, unsigned char ucSender, unsigned char ucReceiver, clDataList *po_Data)
{
    std::stringstream oStream;
    char  a128_cDate[128];
    char  a128_cName[128];
    char  a128_cOther[128];
    clGSMessage *po_Message;

    fn_vCheckAge();
    if (iLevel <= m_iLevel)
    {
        if (!fn_bIsTypeTraced(ucType))
            return true;
        if (ucType == 0xD1)
        {
            short wType;

            if (!po_Data->fn_bGetShort(&wType, 0))
            {
                clDataList oList;

                po_Data->fn_bGetList(&oList, 1);
                oList.fn_bGetShort(&wType, 0);
            }
            if (!fn_bIsTypeTraced((unsigned short)wType))
                return true;
        }
        fn_vGetDate(a128_cDate);
        if (strcmp(szName, ""))
            sprintf(a128_cName, "[%s]", szName);
        else
            sprintf(a128_cName, "[%s]", szKind);
        if (strcmp(szAction, "SEND"))
        {
            switch (ucSender)
            {
            case 1: strcpy(a128_cOther, "ROUTER"); break;
            case 2: strcpy(a128_cOther, "ARENA"); break;
            case 3: strcpy(a128_cOther, "WAITMOD"); break;
            case 4: strcpy(a128_cOther, "PLAYER"); break;
            case 5: strcpy(a128_cOther, "ALLPLAYERS"); break;
            case 6: strcpy(a128_cOther, "DATABASE"); break;
            case 7: strcpy(a128_cOther, "PLAYERLIST"); break;
            case 9: strcpy(a128_cOther, "GAME"); break;
            case 10: strcpy(a128_cOther, "ADMIN"); break;
            }
        }
        else if (strcmp(szAction, "RCV"))
        {
            switch (ucReceiver)
            {
            case 1: strcpy(a128_cOther, "ROUTER"); break;
            case 2: strcpy(a128_cOther, "ARENA"); break;
            case 11: strcpy(a128_cOther, "PROXY"); break;
            case 8: strcpy(a128_cOther, "CLIENT"); break;
            case 3: strcpy(a128_cOther, "WAITMOD"); break;
            case 4: strcpy(a128_cOther, "PLAYER"); break;
            case 5: strcpy(a128_cOther, "ALLPLAYERS"); break;
            case 6: strcpy(a128_cOther, "DATABASE"); break;
            case 7: strcpy(a128_cOther, "PLAYERLIST"); break;
            case 9: strcpy(a128_cOther, "GAME"); break;
            case 10: strcpy(a128_cOther, "ADMIN"); break;
            }
        }
        oStream << a128_cDate << " " << "[" << szAction << "] [" << a128_cOther << "] " << a128_cName << " ";
        po_Message = new clGSMessage(ucType, 0, ucSender, ucReceiver, po_Data);
        po_Message->fv_vPrintTo(oStream);
        delete po_Message;
        oStream << std::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                fn_vOpenFile();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    else
        return false;
}

/* 0x0056F8F0 */
bool clTraces::fn_bTraceText(int iLevel, const char *szName, const char *szKind, const char *szAction, const char *szText)
{
    std::stringstream oStream;
    char        a128_cDate[128];
    const char *szWho;

    fn_vCheckAge();
    if (iLevel <= m_iLevel)
    {
        fn_vGetDate(a128_cDate);
        szWho = strcmp(szName, "") ? szName : szKind;
        oStream << a128_cDate << " " << "[" << szAction << "] [" << szWho << "] [" << szText << "]\n" << std::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                fn_vOpenFile();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    else
        return false;
}

/* 0x0056FB60 */
void clTraces::fn_vGetDate(char *szDate)
{
    time_t     tTime;
    struct tm *p_stTime;

    tTime = time(NULL);
    p_stTime = gmtime(&tTime);
    sprintf(szDate, "[%.2d/%.2d/%.2d, %.2d:%.2d:%.2d]", p_stTime->tm_mday, p_stTime->tm_mon + 1, p_stTime->tm_year + 1900, p_stTime->tm_hour, p_stTime->tm_min, p_stTime->tm_sec);
}

/* 0x0056FBB0 */
bool clTraces::fn_bIsTypeTraced(int iType)
{
    int i;

    if (m_p_iTypes)
    {
        for (i = 0; i < C_iMaxTypes && m_p_iTypes[i]; i++)
        {
            if (m_p_iTypes[i] == iType)
                return true;
        }
        return false;
    }
    return true;
}

/* 0x0056FBF0 */
void clTraces::fn_vOpenFile(void)
{
    if (m_p_stFile)
        fclose(m_p_stFile);
    if (strcmp(m_a256_cName, ""))
    {
        switch (m_ucMode)
        {
        case 0:
            m_p_stFile = FIL_fn_p_stOpenFile(m_a256_cName, "a");
            break;
        case 1:
            m_p_stFile = FIL_fn_p_stOpenFile(m_a256_cName, "w");
            break;
        }
    }
}

/* 0x0056FC90 */
void clTraces::fn_vCheckAge(void)
{
    char a256_cOldName[256 + 4];

    if (time(NULL) - m_iTime > 86400)
    {
        if (strcmp(m_a256_cName, ""))
        {
            if (m_p_stFile)
                fclose(m_p_stFile);
            m_p_stFile = NULL;
            sprintf(a256_cOldName, "%s.old", m_a256_cName);
            rename(m_a256_cName, a256_cOldName);
            fn_vOpenFile();
        }
        m_iTime = time(NULL);
    }
}

void clTraces::FUN_0056FD50(const char *szText)
{
}
