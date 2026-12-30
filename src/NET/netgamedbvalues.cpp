#include "NET/netgamedb.hpp"

/* 0x00560D60 */
clPlayerFields::clPlayerFields(const char *szSetProc, const char *szGetProc)
{
    m_poSet = new clFieldList(szSetProc, szGetProc);
    m_poGet = new clFieldList(szSetProc, szGetProc);
}

/* 0x00560E10 */
clPlayerFields::~clPlayerFields()
{
    delete m_poSet;
    delete m_poGet;
}

/* 0x00560E30 */
void clPlayerFields::fn_vAdd(const char *szName, int iType, const char *szValue, int iSize)
{
    m_poSet->fn_vAdd(szName, iType, szValue, iSize);
    m_poGet->fn_vAdd(szName, iType, szValue, iSize);
}

/* 0x00560E70 */
clAsyncDBQuery *clPlayerFields::fn_poNewSetQuery(const char *szPlayer, const char *p_cData, int iSize)
{
    m_poSet->fn_vSetData(p_cData, iSize);
    return new clSetInfoQuery(szPlayer, m_poSet);
}

/* 0x00560EF0 */
clAsyncDBQuery *clPlayerFields::fn_poNewGetQuery(int iPlayer, const char *szPlayer)
{
    return new clGetInfoQuery(iPlayer, szPlayer, m_poGet);
}
