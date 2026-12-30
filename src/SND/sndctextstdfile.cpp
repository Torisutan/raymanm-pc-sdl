#include "SND/sndctextstdfile.hpp"
#include <string.h>

using namespace usnd;

/* 0x0046BC90 */
usnd::CTextStdFile::CTextStdFile(const char *szFileName) : CNamedStdFile(szFileName)
{
    m_p_cBlock1 = m_a_cBlocks;
    m_p_cBlock2 = m_a_cBlocks + E_BlockSize;
    m_p_cEnd = m_a_cBlocks + 2 * E_BlockSize;
    m_p_cPos = m_p_cBlock1;
    m_uiPos = 0;
    if (f_bFillBlock1())
        f_bFillBlock2();
}

/* 0x0046BD50 */
bool usnd::CTextStdFile::f_bFillBlock(char *p_cBlock)
{
    bool bFull = false;

    if (m_stFile.p_stFile)
        bFull = SND_fn_uiReadStdFile(p_cBlock, 1, E_BlockSize, &m_stFile) == E_BlockSize;
    return bFull;
}

/* 0x0046BD80 */
char *usnd::CTextStdFile::f_p_cFindLineEnd(void)
{
    char *p_cLf = strchr(m_p_cPos, '\n');
    char *p_cCr = strchr(m_p_cPos, '\r');
    char *p_cFound = NULL;

    if (p_cLf != m_p_cPos && p_cCr != m_p_cPos)
    {
        if (!p_cLf)
        {
            if (!p_cCr)
                p_cCr = m_p_cEnd;
        }
        else if (!p_cCr || p_cLf < p_cCr)
            p_cCr = p_cLf;
        p_cFound = p_cCr < m_p_cEnd ? p_cCr : m_p_cEnd;
    }
    return p_cFound;
}

/* 0x0046BDE0 */
bool usnd::CTextStdFile::f_bReadLine(sstring &ro_Line)
{
    bool bAnswer = false;

    if (m_stFile.p_stFile)
    {
        ro_Line = "";
        while (!bAnswer && m_uiPos < f_uiGetSize())
        {
            char        *p_cEnd = f_p_cFindLineEnd();
            unsigned int uiNb;

            if (p_cEnd)
            {
                uiNb = p_cEnd - m_p_cPos;
                ro_Line.append(m_p_cPos, m_p_cPos + uiNb);
            }
            else
            {
                p_cEnd = m_p_cPos + 1;
                uiNb = 1;
            }

            char *p_cNext = p_cEnd;

            if (m_p_cPos < m_p_cBlock2 && p_cEnd >= m_p_cBlock2)
                f_bFillBlock1();
            if (p_cEnd == m_p_cEnd)
            {
                f_bFillBlock2();
                p_cNext = m_p_cBlock1;
            }
            m_p_cPos = p_cNext;
            m_uiPos += uiNb;
            bAnswer = !ro_Line.empty() && f_bIsAtLineEnd();
        }
    }
    return bAnswer;
}
