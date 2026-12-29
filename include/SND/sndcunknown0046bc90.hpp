#ifndef SND_SNDCUNKNOWN0046BC90_HPP
#define SND_SNDCUNKNOWN0046BC90_HPP

#include <windows.h>
#include "FIL/Specif/PC_Path.h"
#include "SND/sstring.hpp"

namespace usnd
{
class CUnknown00460530
{
public:
    CUnknown00460530(const char *szFileName) : m_oFileName(szFileName), m_p_stFile(NULL)
    {
        if (m_oFileName.size() != 0)
            m_p_stFile = FIL_fn_p_stOpenFile(m_oFileName.c_str(), "rb");
    }
    ~CUnknown00460530()
    {
        if (m_p_stFile)
            fclose(m_p_stFile);
    }
    unsigned int f_uiGetSize(void) const
    {
        unsigned int uiSize = -1;

        if (m_p_stFile)
        {
            long lPos = ftell(m_p_stFile);

            fseek(m_p_stFile, 0, SEEK_END);
            uiSize = ftell(m_p_stFile);
            fseek(m_p_stFile, lPos, SEEK_SET);
        }
        return uiSize;
    }
    sstring m_oFileName;
    FILE   *m_p_stFile;
};

class CUnknown0046BC90 : public CUnknown00460530
{
public:
    enum { E_BlockSize = 0x400 };
    CUnknown0046BC90(const char *szFileName);
    bool FUN_0046BD50(char *p_cBlock);
    bool f_bFillBlock1(void) { return FUN_0046BD50(m_p_cBlock1); }
    bool f_bFillBlock2(void) { return FUN_0046BD50(m_p_cBlock2); }
    bool f_bIsAtLineEnd(void) const { return *m_p_cPos == '\n' || *m_p_cPos == '\r'; }
    char *FUN_0046BD80(void);
    bool FUN_0046BDE0(sstring &ro_Line);
    int          m_a_iUnknown10[2];
    char        *m_p_cBlock1;
    char        *m_p_cBlock2;
    char        *m_p_cEnd;
    char         m_a_cBlocks[2 * E_BlockSize];
    char        *m_p_cPos;
    unsigned int m_uiPos;
};
}

#endif
