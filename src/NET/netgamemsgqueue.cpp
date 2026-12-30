#include "NET/netgamesocket.hpp"
#include "NET/netgame.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

/* 0x005727C0 */
clRcvElement::clRcvElement(unsigned char ucKind, unsigned char ucPriority, short wSender, clMessage *po_Message)
{
    m_ucKind = ucKind;
    m_ucPriority = ucPriority;
    m_wSender = wSender;
    m_poMessage = po_Message;
}

/* 0x00572800 */
clRcvElement::~clRcvElement()
{
    delete m_poMessage;
}

/* 0x00572810 */
clRcvMsgQueue::clRcvMsgQueue(void)
{
    m_wNb = 0;
}

/* 0x00572880 */
bool clRcvMsgQueue::fn_bAddMessage(short wSender, const char *p_cData)
{
    clMessage    *po_Message;
    clRcvElement *po_New;
    clRcvElement *po_Element;
    unsigned char ucPriority;
    bool          bLast;
    bool          bDone;
    bool          bFound;
    bool          bBefore;
    bool          bSame;
    bool          bElementLast;
    unsigned char ucElementPriority;
    iterator      oIt;

    switch (NET_fn_ucGetHeadKind(p_cData))
    {
        case 0:
            po_Message = NET_fn_poReadGSMessage((char *)p_cData);
            break;
        case 1:
            po_Message = NET_fn_poReadGameMessage((char *)p_cData);
            break;
        default:
            po_Message = NULL;
            break;
    }
    if (!po_Message)
    {
        NET_fn_vPrintDebug("Erreur decodage message\n");
        return false;
    }
    po_New = new clRcvElement(po_Message->m_ucKind, po_Message->m_ucPriority, wSender, po_Message);
    ucPriority = po_Message->m_ucPriority & 0x1F;
    bLast = (po_Message->m_ucPriority & 0x20) > 0;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone;)
    {
        po_Element = *oIt;
        bSame = po_Message->m_ucKind == po_Element->m_ucKind;
        ucElementPriority = po_Element->m_ucPriority & 0x1F;
        bSame &= ucPriority == ucElementPriority;
        bSame &= wSender == po_Element->m_wSender;
        bElementLast = (po_Element->m_ucPriority & 0x20) > 0;
        if (bElementLast & bSame)
        {
            oIt = erase(oIt);
            m_wNb--;
            bDone = true;
        }
        else
            ++oIt;
    }
    bFound = false;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        po_Element = *oIt;
        ucElementPriority = po_Element->m_ucPriority & 0x1F;
        bElementLast = (po_Element->m_ucPriority & 0x20) > 0;
        bBefore = ucPriority > ucElementPriority;
        if (!bBefore && ucPriority == ucElementPriority)
        {
            bBefore = bLast > bElementLast;
            if (!bBefore && bLast == bElementLast)
                bBefore = wSender > po_Element->m_wSender;
        }
        if (bFound)
        {
            if (!bBefore)
            {
                insert(oIt, po_New);
                bDone = true;
            }
        }
        else if (bBefore)
            bFound = true;
    }
    if (!bDone)
        push_back(po_New);
    m_wNb++;
    return true;
}

/* 0x00572AA0 */
clMessage *clRcvMsgQueue::fn_poGetMessage(void)
{
    if (!empty())
    {
        clMessage *po_Message = front()->m_poMessage;

        front()->m_poMessage = NULL;
        erase(begin());
        m_wNb--;
        return po_Message;
    }
    return NULL;
}

/* 0x00572AF0 */
clSendElement::clSendElement(unsigned char ucKind, unsigned char ucPriority, short wSender, char *p_cData, int iSize)
{
    m_ucKind = ucKind;
    m_ucPriority = ucPriority;
    m_wSender = wSender;
    m_p_cData = p_cData;
    m_iSize = iSize;
}

clSendElement::~clSendElement()
{
    if (m_p_cData)
        NET_fn_vFree(m_p_cData);
}

/* 0x00572B40 */
clSendMsgQueue::clSendMsgQueue(void)
{
    m_wNb = 0;
}

/* 0x00572BB0 */
bool clSendMsgQueue::fn_bAddMessage(short wSender, clMessage *po_Message)
{
    char          *p_cData;
    int            iSize;
    clSendElement *po_New;
    clSendElement *po_Element;
    unsigned char  ucPriority;
    bool           bLast;
    bool           bDone;
    bool           bFound;
    bool           bBefore;
    bool           bSame;
    bool           bElementLast;
    unsigned char  ucElementPriority;
    iterator       oIt;

    p_cData = po_Message->fv_p_cWrite(&iSize);
    po_New = new clSendElement(po_Message->m_ucKind, po_Message->m_ucPriority, wSender, p_cData, iSize);
    ucPriority = po_Message->m_ucPriority & 0x1F;
    bLast = (po_Message->m_ucPriority & 0x20) > 0;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone;)
    {
        po_Element = *oIt;
        bSame = po_Message->m_ucKind == po_Element->m_ucKind;
        ucElementPriority = po_Element->m_ucPriority & 0x1F;
        bSame &= ucPriority == ucElementPriority;
        bSame &= wSender == po_Element->m_wSender;
        bElementLast = (po_Element->m_ucPriority & 0x20) > 0;
        if (bElementLast & bSame)
        {
            oIt = erase(oIt);
            m_wNb--;
            bDone = true;
        }
        else
            ++oIt;
    }
    bFound = false;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        po_Element = *oIt;
        ucElementPriority = po_Element->m_ucPriority & 0x1F;
        bElementLast = (po_Element->m_ucPriority & 0x20) > 0;
        bBefore = ucPriority > ucElementPriority;
        if (!bBefore && ucPriority == ucElementPriority)
        {
            bBefore = bLast > bElementLast;
            if (!bBefore && bLast == bElementLast)
                bBefore = wSender >= po_Element->m_wSender;
        }
        if (bFound && !bBefore)
        {
            insert(oIt, po_New);
            bDone = true;
        }
        else if (bBefore)
            bFound = true;
    }
    if (!bDone)
        push_back(po_New);
    m_wNb++;
    return true;
}

/* 0x00572DB0 */
char *clSendMsgQueue::fn_p_cGetData(int iMaxSize, int *p_iSize)
{
    char    *p_cData = NULL;
    int      iTotal = 0;
    short    wNb = 0;
    bool     bDone = false;
    iterator oIt;

    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        if (iTotal + (*oIt)->m_iSize >= iMaxSize)
        {
            if (iTotal == 0)
            {
                iTotal = (*oIt)->m_iSize;
                wNb++;
            }
            bDone = true;
        }
        else
        {
            iTotal += (*oIt)->m_iSize;
            wNb++;
        }
    }
    if (iTotal != 0)
    {
        p_cData = (char *)NET_fn_p_vMalloc(iTotal);
        int   iPos = 0;
        short wIndex = 0;

        for (oIt = begin(); oIt != end() && wIndex < wNb; ++oIt)
        {
            memcpy(p_cData + iPos, (*oIt)->m_p_cData, (*oIt)->m_iSize);
            iPos += (*oIt)->m_iSize;
            wIndex++;
        }
        *p_iSize = iTotal;
    }
    else
        *p_iSize = 0;
    return p_cData;
}

/* 0x00572EA0 */
bool clSendMsgQueue::fn_bRemoveData(int iSize)
{
    int      iDone = 0;
    iterator oIt = begin();

    while (oIt != end() && iDone <= iSize)
    {
        iDone += (*oIt)->m_iSize;
        if (iDone <= iSize)
        {
            oIt = erase(oIt);
            m_wNb--;
        }
    }
    return true;
}
