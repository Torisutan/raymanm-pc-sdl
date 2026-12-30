#ifndef SND_SNDCPROGRAMHDR_HPP
#define SND_SNDCPROGRAMHDR_HPP

#include "SND/smap.hpp"
#include "SND/sstring.hpp"

namespace usnd
{
typedef smap_class<sstring, unsigned int, less<sstring> > CHandlerMap;

class CProgramHdr
{
public:
    CProgramHdr(void);
    void f_vSetDefaultValues(void);
    void f_vInitHandlers(unsigned char *p_ucData);
    inline unsigned int f_uiGetHandlerId(const sstring &ro_Name);
    unsigned int m_uiHdrSize;
    unsigned int m_uiHandlerHdrSize;
    unsigned int m_uiMainStackSize;
    unsigned int m_uiConstrStackSize;
    unsigned int m_uiDestrStackSize;
    unsigned int m_uiNbHandlers;
    unsigned int m_uiNbFns;
    unsigned int m_uiGlobalsSize;
    unsigned int m_uiStringsPos;
    unsigned int m_uiStringsSize;
    unsigned int m_uiDestrPos;
    unsigned int m_uiDestrSize;
    unsigned int m_uiConstrPos;
    unsigned int m_uiConstrSize;
    unsigned int m_uiMainPos;
    unsigned int m_uiMainSize;
    unsigned int m_uiHandlersPos;
    unsigned int m_uiHandlersSize;
    unsigned int m_uiUnusedPos1;
    unsigned int m_uiUnusedSize1;
    unsigned int m_uiUnusedPos2;
    unsigned int m_uiUnusedSize2;
    unsigned int m_uiWithoutStackPos;
    unsigned int m_uiWithoutStackSize;
    CHandlerMap  m_oHandlerIds;
    int          m_a24_iCmdHandlers[24];
};
}

#endif
