#include "SND/sndflow.hpp"

using namespace usnd;

/* 0x00494970 */
usnd::CStdFileDestFlow::CStdFileDestFlow(void)
{
    m_stFile.p_stFile = NULL;
}

/* 0x00494A20 */
usnd::CStdFileDestFlow::~CStdFileDestFlow()
{
    f_vClose();
}

/* 0x00494A80 */
unsigned int usnd::CStdFileDestFlow::fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (m_stFile.p_stFile && pv_Data)
        return SND_fn_uiWriteStdFile(pv_Data, uiSize, uiCount, &m_stFile);
    return 0;
}

/* 0x00494AB0 */
unsigned int usnd::CStdFileDestFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    if (!m_stFile.p_stFile)
        return 0;
    switch (e_Mode)
    {
    case E_Begin:
        return SND_fn_iSeekStdFile(&m_stFile, iOffset, SEEK_SET);
    case E_End:
        return SND_fn_iSeekStdFile(&m_stFile, iOffset, SEEK_END);
    case E_Current:
        return SND_fn_iSeekStdFile(&m_stFile, iOffset, SEEK_CUR);
    }
    return 0;
}

unsigned int usnd::CStdFileDestFlow::fv_uiGetPos(void)
{
    int iPos;

    if (!m_stFile.p_stFile)
        return 0;
    iPos = SND_fn_iTellStdFile(&m_stFile);
    return iPos >= 0 ? iPos : 0;
}
