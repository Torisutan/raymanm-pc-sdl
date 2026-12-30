#ifndef NET_NETGAMECONFIG_HPP
#define NET_NETGAMECONFIG_HPP

#include "NET/netgame.hpp"

class clElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clElement(const char *szValue, int iId) : m_oValue(szValue), m_iId(iId) {}

    tString m_oValue;
    int     m_iId;
};

class clSection : public clPointerMap<tString, clElement *>
{
public:
    clSection(const char *szName, int iId);
    void fn_vGetText(const char *szKey, const char *szDefault, char *p_cValue, int iSize);
    int  fn_iGetInt(const char *szKey, int iDefault);
    void fn_vSetText(const char *szKey, const char *szValue);

    virtual ~clSection() {}
    int  m_iId;
    int  m_iNbElements;
    char m_a128_cName[128];
};

class clConfigFile : public clPointerMap<tString, clSection *>
{
public:
    clConfigFile(const char *szFile);
    virtual ~clConfigFile() {}
    void fn_vGetText(const char *szSection, const char *szKey, const char *szDefault, char *p_cValue, int iSize);
    int  fn_iGetInt(const char *szSection, const char *szKey, int iDefault);
    void fn_vSetText(const char *szSection, const char *szKey, const char *szValue);
    bool fn_bReadSection(const char *szLine, char *p_cName);
    bool fn_bReadElement(const char *szLine, char *p_cKey, char *p_cValue);

    int  m_iNbSections;
    int  m_a2_iUnknown18[2];
};

#endif
