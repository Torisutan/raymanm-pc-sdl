#ifndef SND_SNDCTEXTSTDFILE_HPP
#define SND_SNDCTEXTSTDFILE_HPP

#include "SND/sndstdio.h"
#include "SND/sstring.hpp"

namespace usnd
{
class CNamedStdFile
{
public:
    CNamedStdFile(const char *szFileName) : m_oFileName(szFileName)
    {
        m_stFile.p_stFile = NULL;
        if (m_oFileName.size() != 0)
            SND_fn_bOpenStdFile(&m_stFile, m_oFileName.c_str(), "rb");
    }
    ~CNamedStdFile()
    {
        if (m_stFile.p_stFile)
            SND_fn_iCloseStdFile(&m_stFile);
    }
    unsigned int f_uiGetSize(void)
    {
        unsigned int uiSize = -1;

        if (m_stFile.p_stFile)
        {
            long lPos = SND_fn_iTellStdFile(&m_stFile);

            uiSize = SND_fn_iSeekStdFile(&m_stFile, 0, SEEK_END);
            SND_fn_iSeekStdFile(&m_stFile, lPos, SEEK_SET);
        }
        return uiSize;
    }
    sstring m_oFileName;
    tdstStdFile m_stFile;
};

class CTextStdFile : public CNamedStdFile
{
public:
    enum { E_BlockSize = 0x400 };
    CTextStdFile(const char *szFileName);
    bool f_bFillBlock(char *p_cBlock);
    bool f_bFillBlock1(void) { return f_bFillBlock(m_p_cBlock1); }
    bool f_bFillBlock2(void) { return f_bFillBlock(m_p_cBlock2); }
    bool f_bIsAtLineEnd(void) const { return *m_p_cPos == '\n' || *m_p_cPos == '\r'; }
    char *f_p_cFindLineEnd(void);
    bool f_bReadLine(sstring &ro_Line);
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
