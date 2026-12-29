#include "SND/sndflow.hpp"

using namespace usnd;

/* 0x004796F0 */
usnd::CStdFileSrcFlow::CStdFileSrcFlow(void)
{
    m_stFile.p_stFile = NULL;
}

/* 0x00479790 */
usnd::CStdFileSrcFlow::~CStdFileSrcFlow()
{
    f_vClose();
}

/* 0x004797D0 */
bool usnd::CStdFileSrcFlow::f_bOpen(const char *czName)
{
    return FUN_00485450(&m_stFile, czName, "rb") ? true : false;
}

/* 0x00479800 */
unsigned int usnd::CStdFileSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (m_stFile.p_stFile && pv_Data)
        return FUN_004854A0(pv_Data, uiSize, uiCount, &m_stFile);
    return 0;
}

/* 0x00479830 */
void usnd::CStdFileSrcFlow::f_vClose(void)
{
    if (m_stFile.p_stFile)
        FUN_00485460(&m_stFile);
}

/* 0x00479850 */
unsigned int usnd::CStdFileSrcFlow::fv_uiGetPos(void)
{
    int iPos;

    if (!m_stFile.p_stFile)
        return 0;
    iPos = FUN_00485490(&m_stFile);
    return iPos >= 0 ? iPos : 0;
}

unsigned int usnd::CStdFileSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    if (!m_stFile.p_stFile)
        return 0;
    switch (e_Mode)
    {
    case E_Begin:
        return FUN_00485470(&m_stFile, iOffset, SEEK_SET);
    case E_End:
        return FUN_00485470(&m_stFile, iOffset, SEEK_END);
    case E_Current:
        return FUN_00485470(&m_stFile, iOffset, SEEK_CUR);
    }
    return 0;
}

/* 0x00479870 */
bool usnd::CStdFileSrcFlow::fv_bIsEnd(void)
{
    if (m_stFile.p_stFile)
        return FUN_004854C0(&m_stFile) ? true : false;
    return false;
}
