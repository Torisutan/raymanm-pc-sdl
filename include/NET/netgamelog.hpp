#ifndef NET_NETGAMELOG_HPP
#define NET_NETGAMELOG_HPP

#include "NET/netgamesocket.hpp"
#include <stdio.h>
#include <sstream>

class clTraces : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum { C_iMaxTypes = 0x400 };
    clTraces(const char *szName, int iLevel, unsigned char ucMode);
    ~clTraces();
    bool fn_bTraceMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, clMessage *po_Message);
    bool fn_bTraceGSMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, unsigned char ucType, unsigned char ucSender, unsigned char ucReceiver, clDataList *po_Data);
    bool fn_bTraceText(int iLevel, const char *szName, const char *szKind, const char *szAction, const char *szText);
    void fn_vGetDate(char *szDate);
    bool fn_bIsTypeTraced(int iType);
    void fn_vOpenFile(void);
    void fn_vCheckAge(void);
    void FUN_0056FD50(const char *szText);
    char          m_a256_cName[256];
    int           m_iTime;
    int          *m_p_iTypes;
    int           m_iLevel;
    unsigned char m_ucMode;
    FILE         *m_p_stFile;
    bool          m_bPrint;
};

#endif
