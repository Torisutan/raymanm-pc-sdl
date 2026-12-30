#include "SND/sndsampledata.hpp"

using namespace usnd;


/* 0x0048E5A0 */
usnd::CRingBuffer::CRingBuffer(void) : m_pcBuffer(NULL), m_pcRead(NULL), m_pcWrite(NULL), m_bEmpty(true), m_pcEnd(NULL)
{
}

/* 0x0048E5C0 */
usnd::CRingBuffer::~CRingBuffer()
{
}

/* 0x0048E630 */
unsigned int usnd::CRingBuffer::f_uiGetWritePlace(void **p_pvData)
{
    CCritSectUser o_User(m_oCritSect);
    unsigned int uiSize;

    *p_pvData = m_pcWrite;
    if (m_pcWrite < m_pcRead)
        uiSize = m_pcRead - m_pcWrite;
    else
        uiSize = m_pcEnd - m_pcWrite;
    return uiSize;
}

/* 0x0048E680 */
void usnd::CRingBuffer::f_vDataWritten(unsigned int uiSize)
{
    CCritSectUser o_User(m_oCritSect);

    m_pcWrite += uiSize;
    if (m_pcWrite == m_pcEnd)
        m_pcWrite = m_pcBuffer;
    if (uiSize > 0)
        m_bEmpty = false;
}

/* 0x0048E6D0 */
unsigned int usnd::CRingBuffer::f_uiGetReadPlace(void **p_pvData)
{
    CCritSectUser o_User(m_oCritSect);
    unsigned int uiSize;

    *p_pvData = m_pcRead;
    if (m_pcRead < m_pcWrite)
        uiSize = m_pcWrite - m_pcRead;
    else
    {
        if (m_bEmpty)
            return 0;
        uiSize = m_pcEnd - m_pcRead;
    }
    return uiSize;
}

/* 0x0048E740 */
void usnd::CRingBuffer::f_vDataRead(unsigned int uiSize)
{
    CCritSectUser o_User(m_oCritSect);

    m_pcRead += uiSize;
    if (m_pcRead == m_pcEnd)
        m_pcRead = m_pcBuffer;
    if (m_pcRead == m_pcWrite)
        m_bEmpty = true;
}

/* 0x0048E790 */
bool usnd::CRingBuffer::f_bIsBufferFull(void)
{
    return !m_bEmpty && m_pcWrite == m_pcRead;
}
