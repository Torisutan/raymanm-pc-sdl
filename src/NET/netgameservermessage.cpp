#include "NET/netgamehost.hpp"
#include <string.h>
#include "NET/netsession.h"

/* 0x0055BBE0 */
clServerMessage::clServerMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize)
{
    m_p_cData = (char *)NET_fn_p_vMalloc(iSize);
    memcpy(m_p_cData, p_cData, iSize);
    m_iSize = iSize;
    m_ucType = ucType;
    m_uwPlayer = uwPlayer;
}

/* 0x0055BC40 */
clServerMessage::~clServerMessage()
{
    if (m_p_cData)
        NET_fn_vFree(m_p_cData);
}
