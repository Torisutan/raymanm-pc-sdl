#include "NET/netbits.hpp"
#include "NET/netsession.hpp"
#include <time.h>
#include "TMR/Specif/SDL_Timer.h"

#undef min
#undef max

struct tdstDeleteBits
{
    template <class _Tp> void operator()(_Tp &r_stMessage) { delete r_stMessage.m_po_Bits; }
};

/* 0x00541C80 */
CReliableLink::CReliableLink(void)
    : m_oUnused(1)
{
    m_oNbAcknowledged = 0;
    m_oNbReceived = 0;
    m_ulLastTimeReceived = 0;
    m_ulClockOffset = 0;
    m_ulRoundTrip = 0;
    m_ulLastSend = 0;
    m_ulSendPeriod = 0;
    m_ulPingSum = 0;
    m_ulNbPings = 0;
    m_ulPingStart = 0;
    m_ulNbBitsReceived = 0;
    m_ulNbBitsRepeated = 0;
    m_ulReceiveStart = 0;
    m_ulNbBitsSent = 0;
    m_ulSendStart = 0;
    m_ulReceiveLastRead = 0;
    m_ulSendLastRead = 0;
}

/* 0x00541D40 */
CReliableLink::~CReliableLink()
{
}

/* 0x00541D90 */
unsigned long CReliableLink::fn_ulGetTime(void)
{
    return NET_fn_ulGetTicks() + m_ulClockOffset;
}

/* 0x00541DA0 */
void CReliableLink::fn_vReset(void)
{
    m_oUnused = 1;
    m_oNbAcknowledged = 0;
    m_oNbReceived = 0;
    m_ulLastTimeReceived = 0;

    CNetVector<tdstReliableMessage> &r_oReliable = m_oReliable;

    std::for_each(r_oReliable.begin(), r_oReliable.end(), tdstDeleteBits());
    std::for_each(m_oUnreliable.begin(), m_oUnreliable.end(), tdstDeleteBits());
    m_oReliable.clear();
    m_oUnreliable.clear();
    m_ulSendPeriod = 0;
    m_ulPingSum = 0;
    m_ulNbPings = 0;
    m_ulPingStart = 0;
    m_ulNbBitsReceived = 0;
    m_ulNbBitsRepeated = 0;
    m_ulReceiveStart = 0;
    m_ulNbBitsSent = 0;
    m_ulSendStart = 0;
}

struct tdstComparePriority
{
    bool operator()(const tdstUnreliableMessage &r_stFirst, const tdstUnreliableMessage &r_stSecond) { return r_stFirst.m_oPriority.m_ulNumber > r_stSecond.m_oPriority.m_ulNumber; }
};

struct tdstIsTooOld
{
    bool operator()(const tdstUnreliableMessage &r_stMessage) { return r_stMessage.m_oLife == 0; }
};

struct tdstCountDown
{
    void operator()(tdstUnreliableMessage &r_stMessage)
    {
        if (r_stMessage.m_oLife < 15)
            --r_stMessage.m_oLife;
    }
};

struct tdstDeleteUnreliableBits
{
    void operator()(tdstUnreliableMessage &r_stMessage) { r_stMessage.fn_vDeleteBits(); }
};

typedef CNetVector<tdstUnreliableMessage> tdoUnreliableMessages;

inline tdoUnreliableMessages::iterator fn_oRemoveTooOld(tdoUnreliableMessages::iterator oFirst, tdoUnreliableMessages::iterator oLast)
{
    return std::remove_if(oFirst, oLast, tdstIsTooOld());
}

inline void fn_vEraseFirst(tdoUnreliableMessages &r_oMessages, tdoUnreliableMessages::iterator oLast)
{
    r_oMessages.erase(r_oMessages.begin(), oLast);
}

inline void fn_vWriteType(CBitWriter *po_Bits, CNetNumber oType) { po_Bits->fn_vWrite(oType.m_ulNumber, 4); }

inline void fn_vAppend(CBitWriter *po_Bits, CBitWriter *po_From) { NET_fn_vAppendBits(po_Bits, po_From); }

template <unsigned int N> inline void fn_vWriteNumber(CBitWriter *po_Bits, CBitNumber<N> oValue) { po_Bits->fn_vWrite(oValue, N); }

inline void CReliableLink::fn_vCountSentBits(CBitWriter *po_Bits)
{
    if (!m_ulSendStart)
        m_ulSendStart = NET_fn_ulGetTicks();
    m_ulNbBitsSent += NET_fn_uiGetNbBits(po_Bits);
}

/* 0x00541EA0 */
void CReliableLink::fn_vSendMessages(void)
{
    unsigned long ulTime = NET_fn_ulGetTicks();

    if (ulTime == m_ulLastSend)
        return;
    if (m_ulSendPeriod && ulTime - m_ulLastSend < m_ulSendPeriod)
    {
        std::for_each(m_oUnreliable.begin(), m_oUnreliable.end(), tdstDeleteUnreliableBits());
        m_oUnreliable.clear();
        return;
    }
    m_ulLastSend = ulTime;
    {
        std::unique_ptr<CMessageBits> oBits;
        unsigned long                    ulNbMessages = 0;
        unsigned long                    ulNbBits = 0;

        if (!m_oReliable.empty())
        {
            oBits.reset(new CMessageBits(0x2000));
            for (CNetVector<tdstReliableMessage>::iterator oIt = m_oReliable.begin(); oIt != m_oReliable.end(); ++oIt)
            {
                unsigned long ulSize = NET_fn_uiGetNbBits((*oIt).m_po_Bits) + 4;
                unsigned long ulNew = ulNbBits + ulSize;

                if (ulNew > 0x2000)
                    break;
                ulNbBits = ulNew;
                NET_fn_vWriteLongPieces(oBits.get(), ulSize, 8);
                fn_vWriteType(oBits.get(), (*oIt).m_oType);
                fn_vAppend(oBits.get(), (*oIt).m_po_Bits);
                ulNbMessages++;
            }
        }
        if (!m_oUnreliable.empty())
        {
            if (!oBits.get())
                oBits.reset(new CMessageBits(0x2000));
            std::stable_sort(m_oUnreliable.begin(), m_oUnreliable.end(), tdstComparePriority());

            tdoUnreliableMessages::iterator oIt = m_oUnreliable.begin();

            for (; oIt != m_oUnreliable.end(); ++oIt)
            {
                unsigned long ulSize = NET_fn_uiGetNbBits((*oIt).m_po_Bits) + 4;
                unsigned long ulNew = ulNbBits + ulSize;

                if (ulNew > 0x2000)
                    break;
                ulNbBits = ulNew;
                fn_vWriteType(oBits.get(), (*oIt).m_oType);
                fn_vAppend(oBits.get(), (*oIt).m_po_Bits);
                (*oIt).fn_vDelete();
            }
            fn_vEraseFirst(m_oUnreliable, oIt);
            m_oUnreliable.erase(fn_oRemoveTooOld(m_oUnreliable.begin(), m_oUnreliable.end()), m_oUnreliable.end());
            std::for_each(m_oUnreliable.begin(), m_oUnreliable.end(), tdstCountDown());
        }
        if (oBits.get())
        {
            CMessageBits oMessage(NET_fn_uiGetNbBytes(oBits.get()) + 8);

            fn_vWriteNumber(&oMessage, CBitNumber<32>(NET_fn_ulGetTicks()));
            fn_vWriteNumber(&oMessage, CBitNumber<32>(m_ulLastTimeReceived));
            fn_vWriteNumber(&oMessage, m_oNbReceived);
            fn_vWriteNumber(&oMessage, m_oNbAcknowledged);
            NET_fn_vWriteLongPieces(&oMessage, ulNbMessages, 6);
            fn_vAppend(&oMessage, oBits.get());
            NET_fn_vFillLastByte(&oMessage);
            fv_vSendPacket(&oMessage);
            fn_vCountSentBits(&oMessage);
        }
    }
}

inline void fn_vDeleteMessage(tdstReliableMessage &r_stMessage) { delete r_stMessage.m_po_Bits; }

inline void CReliableLink::fn_vRemoveReceived(CMessageNumber oNumber)
{
    if (oNumber > m_oNbAcknowledged)
    {
        CNetVector<tdstReliableMessage>::iterator oEnd = m_oReliable.begin() + std::min<unsigned int>((unsigned int)(oNumber - m_oNbAcknowledged), m_oReliable.size());

        for (CNetVector<tdstReliableMessage>::iterator oIt = m_oReliable.begin(); oIt != oEnd; ++oIt)
            fn_vDeleteMessage(*oIt);
        m_oReliable.erase(m_oReliable.begin(), oEnd);
        m_oNbAcknowledged = oNumber;
    }
}

/* 0x00542320 */
void CReliableLink::fn_vReadPacket(CBitReader *po_Bits)
{
    if (!m_ulReceiveStart)
        m_ulReceiveStart = NET_fn_ulGetTicks();
    m_ulNbBitsReceived += NET_fn_iGetNbBitsLeft(po_Bits);

    unsigned long ulTime = po_Bits->fn_ulRead(32);

    if (ulTime <= m_ulLastTimeReceived)
    {
        m_ulNbBitsRepeated += po_Bits->m_iNbBits;
        po_Bits->fn_ulRead(32);
        fn_vRemoveReceived(po_Bits->fn_ulRead(24));
        return;
    }
    m_ulLastTimeReceived = ulTime;

    unsigned long ulSent = po_Bits->fn_ulRead(32);
    unsigned long ulNow = NET_fn_ulGetTicks();

    m_ulRoundTrip = ulNow - ulSent;
    m_ulClockOffset = m_ulLastTimeReceived - (ulNow + ulSent) / 2;
    if (m_ulRoundTrip < 5000)
    {
        m_ulPingSum += m_ulRoundTrip;
        m_ulNbPings++;
    }

    unsigned long ulReceived = NET_fn_ulReadBits(po_Bits, 24);

    if (ulReceived > m_oNbAcknowledged)
    {
        CNetVector<tdstReliableMessage>::iterator oEnd = m_oReliable.begin() + std::min<unsigned int>((unsigned int)(ulReceived - m_oNbAcknowledged), m_oReliable.size());

        for (CNetVector<tdstReliableMessage>::iterator oIt = m_oReliable.begin(); oIt != oEnd; ++oIt)
            fn_vDeleteMessage(*oIt);
        m_oReliable.erase(m_oReliable.begin(), oEnd);
        m_oNbAcknowledged = ulReceived;
    }

    unsigned long ulFirst = NET_fn_ulReadBits(po_Bits, 24);
    unsigned long ulNbMessages = NET_fn_ulReadPieces(po_Bits, 6);

    if (ulFirst + ulNbMessages < m_oNbReceived)
        NET_fn_vThrowError("Inconsistency in received message ID field");

    int iNbOld = std::max(0, (int)(m_oNbReceived.m_ulValue - ulFirst));

    ulNbMessages -= iNbOld;
    while (iNbOld--)
    {
        unsigned long ulNbBits = NET_fn_ulReadPieces(po_Bits, 8);

        NET_fn_vSkipBits(po_Bits, ulNbBits);
        m_ulNbBitsRepeated += ulNbBits;
    }
    if (ulNbMessages)
    {
        do
        {
            NET_fn_ulReadPieces(po_Bits, 8);

            unsigned long ulType = NET_fn_ulReadBits(po_Bits, 4);

            fv_vReceiveMessage(ulType, po_Bits);
            ++m_oNbReceived;
        } while (--ulNbMessages);
    }
    while (true)
    {
        unsigned long ulType = NET_fn_ulReadBits(po_Bits, 4);

        if (!po_Bits->m_iNbBits || !ulType)
            break;
        fv_vReceiveMessage(ulType, po_Bits);
    }
}

/* 0x00542600 */
unsigned long CBitReader::fn_ulRead(unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        return NET_fn_lReadLong(this);
    return NET_fn_ulReadBits(this, uiNbBits);
}

inline unsigned long fn_ulGetAverage(unsigned long ulSum, unsigned long ulNb)
{
    if (ulNb == 0)
        return 0;
    return ulSum / ulNb;
}

/* 0x00542630 */
unsigned long CReliableLink::fn_ulGetPing(void)
{
    if (!m_ulPingStart)
        m_ulPingStart = NET_fn_ulGetTicks();

    unsigned long ulTime = NET_fn_ulGetTicks();

    if (abs((int)(ulTime - m_ulPingStart)) > 10000)
    {
        m_ulPingStart = ulTime;
        m_ulPingSum = fn_ulGetAverage(m_ulPingSum, m_ulNbPings) * 10;
        m_ulNbPings = 10;
    }
    return fn_ulGetAverage(m_ulPingSum, m_ulNbPings);
}

/* 0x005426A0 */
unsigned long NET_fn_ulGetTicks(void)
{
    return TMR_fn_ulGetNetTicks();
}

/* 0x005426B0 */
double CReliableLink::fn_dGetReceiveRate(void)
{
    if (!m_ulReceiveLastRead)
        m_ulReceiveLastRead = NET_fn_ulGetTicks();

    unsigned long ulTime = NET_fn_ulGetTicks();

    if (ulTime != m_ulReceiveStart && ulTime - m_ulReceiveLastRead > 300)
    {
        m_ulReceiveLastRead = ulTime;
        m_dReceiveRate = m_ulNbBitsReceived * (1000.0 / 8192.0) / (ulTime - m_ulReceiveStart);
    }

    double dRate = m_dReceiveRate;

    if (ulTime - m_ulReceiveStart > 10000)
    {
        m_ulReceiveStart = 0;
        m_ulNbBitsReceived = 0;
        m_ulNbBitsRepeated = 0;
    }
    return dRate;
}

/* 0x00542730 */
double CReliableLink::fn_dGetRepeatedPercent(void)
{
    double dNb = m_ulNbBitsReceived;

    if (dNb != 0.0)
        return m_ulNbBitsRepeated / dNb * 100.0;
    return 0.0;
}

/* 0x00542780 */
double CReliableLink::fn_dGetSendRate(void)
{
    if (!m_ulSendLastRead)
        m_ulSendLastRead = NET_fn_ulGetTicks();

    unsigned long ulTime = NET_fn_ulGetTicks();

    if (ulTime != m_ulSendStart && ulTime - m_ulSendLastRead > 300)
    {
        m_ulSendLastRead = ulTime;
        m_dSendRate = m_ulNbBitsSent * (1000.0 / 8192.0) / (ulTime - m_ulSendStart);
    }

    double dRate = m_dSendRate;

    if (ulTime - m_ulSendStart > 10000)
    {
        m_ulSendStart = 0;
        m_ulNbBitsSent = 0;
    }
    return dRate;
}
