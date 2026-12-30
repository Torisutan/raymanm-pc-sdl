#ifndef NET_NETGAMELOG_HPP
#define NET_NETGAMELOG_HPP

#include "NET/netgamesocket.hpp"
#include <stdio.h>
#include <sstream>

class clTraces : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clTraces(const char *szName, int iLevel, unsigned char ucMode);
    ~clTraces();
    bool fn_bTraceMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, clMessage *po_Message);
    bool fn_bTraceGSMessage(int iLevel, const char *szName, const char *szKind, const char *szAction, unsigned char ucType, unsigned char ucSender, unsigned char ucReceiver, clDataList *po_Data);
    bool fn_bTraceText(int iLevel, const char *szName, const char *szKind, const char *szAction, const char *szText);
    void fn_vWrite(std::stringstream &r_oStream);
    void fn_vGetDate(char *szDate);
    void fn_vOpenFile(void);
    void fn_vCheckAge(void);
    char          m_a256_cName[256];
    int           m_iTime;
    int           m_iLevel;
    unsigned char m_ucMode;
    FILE         *m_p_stFile;
    bool          m_bPrint;
};

#endif
