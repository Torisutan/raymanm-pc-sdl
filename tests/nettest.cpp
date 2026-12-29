/*
 * tests/nettest.cpp -- the network code's readers and writers, without a network: checks of the bit buffers, then every packet
 * of a recording (tests/packets) is taken apart and put together again and must give the same bytes. Linked with all objects
 * of the game; tools/nettest.py runs it. Usage: nettest < RECORDING; the exit code is the number of errors (at most 100).
 */
#include <SDL3/SDL_timer.h>
#include "NET/netsharedserver.hpp"
#include "NET/netshared.hpp"
#include "NET/netgamesocket.hpp"
#include "NET/netsession.h"
#include <stdlib.h>
#include <map>
#include <string>
#include <vector>

extern "C"
{
#include "HMU/HMU_Priv.h"
#include "MMG/ErrMmg.h"
}
#undef min
#undef max

typedef std::vector<unsigned char> tdBytes;

static int                                  gs_iErrors;
static unsigned long                        gs_ulPacket;    /* line of the recording */
static std::map<std::string, unsigned long> gs_oCounts;     /* what was checked */

static void fn_vError(const char *szWhat, long l1 = 0, long l2 = 0)
{
    if (gs_iErrors++ < 20)
        printf("ERROR line %lu: %s (%ld, %ld)\n", gs_ulPacket, szWhat, l1, l2);
}

#define M_CHECK(bCondition, l1, l2) do { if (!(bCondition)) fn_vError(#bCondition, l1, l2); } while (0)

static void fn_vCount(const char *szFormat, int i1 = 0, int i2 = 0)
{
    char a64_c[64];

    sprintf(a64_c, szFormat, i1, i2);
    gs_oCounts[a64_c]++;
}

/* ---- the bit buffers ---- */

static unsigned long gs_ulRandom = 1;

static unsigned long fn_ulRandom(void)
{
    gs_ulRandom = gs_ulRandom * 1664525 + 1013904223;
    return gs_ulRandom >> 8 ^ gs_ulRandom << 16;
}

static unsigned long fn_ulMask(unsigned int uiNbBits) { return 0xFFFFFFFF >> (32 - uiNbBits); }

static tdBytes fn_oBytes(CUnknown00544A40 *po_Bits)
{
    FUN_00544DF0(po_Bits);
    return tdBytes(po_Bits->m_oData.begin(), po_Bits->m_oData.end());
}

static void fn_vTestNumbers(void)
{
    /* each kind of number after 0 to 7 other bits, and one bit behind it that must still be right */
    for (unsigned int uiBefore = 0; uiBefore < 8; uiBefore++)
    {
        for (int i = 0; i < 2000; i++)
        {
            CUnknown005451A0 oWrite(64);
            unsigned long    ulValue = fn_ulRandom();
            unsigned int     uiNb = 1 + fn_ulRandom() % 24;
            unsigned long    ulBefore = uiBefore ? fn_ulRandom() & fn_ulMask(uiBefore) : 0;
            float            fValue = (long)(ulValue << 12) / 4096 / 64.0f;     /* 14:6 */

            if (uiBefore)
                FUN_00544B60(&oWrite, ulBefore, uiBefore);
            FUN_00544B60(&oWrite, ulValue & fn_ulMask(uiNb), uiNb);
            FUN_00544B30(&oWrite, ulValue, uiNb);
            FUN_00544B00(&oWrite, ulValue);
            fn_vUnknownInlinedPieces(&oWrite, ulValue, 5);
            fn_vUnknownInlinedPiecesOf(&oWrite, ulValue, 8);
            FUN_00544F10(&oWrite, fValue, 14, 6);
            FUN_00544F10(&oWrite, fValue, 20, 12);
            fn_vUnknownInlinedBit(&oWrite, true);

            unsigned int     uiNbBits = FUN_00544DA0(&oWrite);
            tdBytes          oData = fn_oBytes(&oWrite);
            CUnknown00544800 oRead(oData.data(), oData.size());

            M_CHECK(oData.size() == (uiNbBits + 7) / 8, oData.size(), uiNbBits);
            if (uiBefore)
                M_CHECK(FUN_005448A0(&oRead, uiBefore) == ulBefore, uiBefore, i);
            M_CHECK(FUN_005448A0(&oRead, uiNb) == (ulValue & fn_ulMask(uiNb)), uiNb, uiBefore);
            M_CHECK(FUN_00544870(&oRead, uiNb) == (long)(ulValue << (32 - uiNb)) >> (32 - uiNb), uiNb, uiBefore);
            M_CHECK((unsigned long)FUN_00544830(&oRead) == ulValue, uiBefore, i);
            M_CHECK(fn_ulUnknownInlinedPiecesOf(&oRead, 5) == ulValue, uiBefore, i);
            M_CHECK(fn_ulUnknownInlinedPieces(&oRead, 8) == ulValue, uiBefore, i);
            M_CHECK((float)FUN_00544EC0(&oRead, 14, 6) == fValue, uiBefore, i);
            M_CHECK((float)FUN_00544EC0(&oRead, 20, 12) == fValue, uiBefore, i);
            M_CHECK(FUN_005448A0(&oRead, 1) == 1, uiBefore, i);
            fn_vCount("bits: numbers");
        }
    }
}

/* bits uiFirst to uiFirst + uiNb of a buffer to a message and back; the bits behind them must not move */
/* the ping of the servers: five threads that ask this computer */
static void fn_vTestPing(void)
{
    CUnknown005663E0 oServer(5, "127.0.0.1", "local", 1);
    int              iPing;
    int              iWait;

    for (iPing = 0; iPing < 5; iPing++)
        oServer.FUN_005663E0();
    for (iPing = 0; iPing < 5; iPing++)
    {
        for (iWait = 0; iWait < 500 && oServer.m_p_iResults[iPing] == -1; iWait++)
            SDL_Delay(10);
        M_CHECK(oServer.m_p_iResults[iPing] >= 0 && oServer.m_p_iResults[iPing] < 2000, iPing, oServer.m_p_iResults[iPing]);
    }
}

static void fn_vTestSections(void)
{
    unsigned char a_ucSource[16];
    unsigned char a_ucDest[16];

    for (unsigned int uiFirst = 0; uiFirst < 16; uiFirst++)
    {
        for (unsigned int uiNb = 1; uiNb <= 80; uiNb++)
        {
            CUnknown005451A0 oWrite(128);

            for (int i = 0; i < 16; i++)
                a_ucSource[i] = (unsigned char)fn_ulRandom();
            memset(a_ucDest, 0, sizeof(a_ucDest));
            oWrite.FUN_00545010(a_ucSource, uiFirst, uiNb);
            if (FUN_00544DA0(&oWrite) != uiNb)
            {
                fn_vError("a section has another number of bits: first, number", uiFirst, uiNb);
                continue;
            }

            tdBytes          oData = fn_oBytes(&oWrite);
            CUnknown00544800 oRead(oData.data(), oData.size());

            oRead.FUN_00544F60(a_ucDest, uiFirst, uiNb);
            for (unsigned int ui = uiFirst; ui < uiFirst + uiNb; ui++)
                M_CHECK(!((a_ucSource[ui >> 3] ^ a_ucDest[ui >> 3]) & (0x80 >> (ui & 7))), uiFirst, uiNb);
            fn_vCount("bits: sections");
        }
    }
}

static void fn_vTestData(void)
{
    for (unsigned int uiNb = 0; uiNb < 200; uiNb++)
    {
        CUnknown005451A0 oInner(8);
        CUnknown005451A0 oWrite(8);
        unsigned char    a_ucData[32];
        unsigned char    a_ucRead[32];
        char             a256_cText[256];
        std::string      oText(uiNb, 'x');

        for (int i = 0; i < 32; i++)
            a_ucData[i] = (unsigned char)fn_ulRandom();
        FUN_00544B60(&oInner, 5, 3);
        FUN_00544CC0(&oInner, a_ucData, uiNb);
        FUN_00544D20(&oInner, oText.c_str(), 8);
        FUN_00544B60(&oWrite, 1, 1);
        FUN_00544D60(&oWrite, &oInner);
        fn_vUnknownInlinedBit(&oWrite, true);

        tdBytes          oData = fn_oBytes(&oWrite);
        CUnknown00544800 oRead(oData.data(), oData.size());
        CUnknown00544800 oSkip(oData.data(), oData.size());

        M_CHECK(FUN_005448A0(&oRead, 4) == 13, uiNb, 0);
        FUN_00544970(&oRead, a_ucRead, uiNb);
        M_CHECK(!memcmp(a_ucRead, a_ucData, uiNb / 8), uiNb, 0);
        if (uiNb & 7)           /* the last bits are read to the bottom of the byte and written from its top */
            M_CHECK(a_ucRead[uiNb / 8] == a_ucData[uiNb / 8] >> (8 - (uiNb & 7)), uiNb, 0);
        M_CHECK(FUN_005449C0(&oRead, a256_cText, sizeof(a256_cText), 8) == uiNb && oText == a256_cText, uiNb, 0);
        M_CHECK(FUN_005448A0(&oRead, 1) == 1, uiNb, 0);
        FUN_005449F0(&oSkip, 4 + uiNb);
        M_CHECK(FUN_005448A0(&oSkip, 8) == uiNb, uiNb, 0);
        fn_vCount("bits: data and text");
    }

    /* texts longer than the buffer are cut, and what follows them is still found */
    for (unsigned int uiNb = 0; uiNb < 256; uiNb++)
    {
        CUnknown005451A0 oWrite(8);
        std::string      oText(uiNb, 'x');
        std::string      oCut(uiNb < 16 ? uiNb : 15, 'x');
        char             a17_cText[17];

        a17_cText[16] = 'e';
        FUN_00544D20(&oWrite, oText.c_str(), 8);
        fn_vWriteLongText(&oWrite, oText.c_str());
        FUN_00544B60(&oWrite, 5, 3);

        tdBytes          oData = fn_oBytes(&oWrite);
        CUnknown00544800 oRead(oData.data(), oData.size());

        M_CHECK(oData.size() == 1 + uiNb + 4 + uiNb * 8 + 1, uiNb, 0);
        M_CHECK(FUN_005449C0(&oRead, a17_cText, 16, 8) == oCut.size() && oCut == a17_cText, uiNb, 0);
        fn_vReadLongText(&oRead, a17_cText, 16);
        M_CHECK(oCut == a17_cText && a17_cText[16] == 'e', uiNb, 0);
        M_CHECK(FUN_005448A0(&oRead, 3) == 5, uiNb, 0);
        if (uiNb)               /* a message that is shorter than it says */
        {
            CUnknown00544800 oShort(oData.data(), uiNb);
            CUnknown00544800 oShortLong(oData.data() + 1 + uiNb, 4 + uiNb * 8 - 1);

            M_CHECK(FUN_005449C0(&oShort, a17_cText, 16, 8) == 0 && !a17_cText[0], uiNb, 0);
            a17_cText[0] = 'x';
            fn_vReadLongText(&oShortLong, a17_cText, 16);
            M_CHECK(!a17_cText[0] && oShortLong.m_iNbBits == 0, uiNb, 0);
        }
        fn_vCount("bits: texts cut to their buffer");
    }

    /* the end: nothing is read behind it */
    unsigned char    a_ucEnd[2] = { 0xFF, 0xFF };
    CUnknown00544800 oEnd(a_ucEnd, 1);

    M_CHECK(FUN_005448A0(&oEnd, 5) == 31, 0, 0);
    M_CHECK(FUN_005448A0(&oEnd, 4) == 0, 0, 0);
    M_CHECK(FUN_00544830(&oEnd) == 0, 0, 0);
}

/* ---- the variables ---- */

class tdWay : public CUnknown0059852C
{
public:
    virtual void fv_vUnknownC(void) {}
    virtual bool fv_bUnknown10(void) { return true; }
    virtual void fv_vUnknown14(void) {}
    virtual void fv_vUnknown18(void) {}
};

/* the session, for its time */
class tdSession : public CUnknown00598480
{
public:
    tdSession(void) : CUnknown00598480(new tdWay), m_ulNow(0) {}
    virtual long fv_lUnknown38(void) { return m_ulNow; }
    unsigned long m_ulNow;
};

static tdSession *gs_poSession;

/* reads a variable's bits with the class that has this size and writes them again; a type's description says only the size */
static void fn_vVariable(CUnknown00544800 *po_Bits, unsigned long ulNbBits, CUnknown00544A40 *po_New)
{
    MTH3D_tdstVector  stVector = { 0, 0, 0 };
    MTH3D_tdstVector  stSpeed = { 0, 0, 0 };
    MTH3D_tdstVector  stThird = { 0, 0, 0 };
    CUnknown00595640 *po_Value = NULL;
    float             fValue = 0;
    long              lValue = 0;
    char              cValue = 0;

    fn_vCount("variable of %d bits", ulNbBits);
    switch (ulNbBits)
    {
    case 200:
        {
            CUnknown004A24D0 oReckon(0, &stVector, &stSpeed, &stThird);
            unsigned long    ulTime;

            {
                CUnknown00544800 oTime = *po_Bits;

                FUN_005449F0(&oTime, 168);
                ulTime = FUN_00544830(&oTime);
            }
            gs_poSession->m_ulNow = 0;              /* as if no time had passed: the point does not move on */
            oReckon.fv_vUnknown8(po_Bits);
            oReckon.fv_vUnknown14();
            gs_poSession->m_ulNow = ulTime;
            oReckon.fv_vUnknown4(po_New);
            return;
        }
    case 1:
        {
            CUnknown004A21C0 oFlag(0, 0ul, &cValue);

            oFlag.fv_vUnknown8(po_Bits);
            oFlag.fv_vUnknown4(po_New);
            return;
        }
    case 60:
        po_Value = new CUnknown00595630(14, 6, 14, 6, 14, 6, &stVector);
        break;
    case 48:
        po_Value = new CUnknown00595630(8, 8, 8, 8, 8, 8, &stVector);
        break;
    case 42:
        po_Value = new CUnknown00595630(4, 10, 4, 10, 4, 10, &stVector);
        break;
    case 20:
        po_Value = new CUnknown00595680(14, 6, &fValue);
        break;
    case 14:
        po_Value = new CUnknown00595680(4, 10, &fValue);
        break;
    default:
        if (ulNbBits <= 32)
            po_Value = new CUnknown00595690(ulNbBits, &lValue);
        else
        {
            while (ulNbBits--)
                FUN_00544B60(po_New, FUN_005448A0(po_Bits, 1), 1);
            fn_vCount("variable copied, not decoded");
            return;
        }
        break;
    }
    M_CHECK(po_Value->fv_iUnknown0() == (int)ulNbBits, ulNbBits, 0);
    po_Value->fv_vUnknownC(po_Bits);
    po_Value->fv_vUnknown8(po_New);
    delete po_Value;
}

/* ---- the messages of a session ---- */

/* what both sides know: it comes from the recording itself */
struct tdstKnown
{
    std::map<unsigned long, tdstUnknown00548C80 *> m_oTypes;
    std::map<unsigned long, tdstUnknown00548C80 *> m_oLocals;       /* by the client's number */
    std::map<unsigned long, tdstUnknown00548C80 *> m_oSlots;        /* by the host's number */
};

static tdstUnknown00548C80 *fn_p_stFind(std::map<unsigned long, tdstUnknown00548C80 *> &r_oMap, unsigned long ulNumber, const char *szWhat)
{
    if (!r_oMap.count(ulNumber))
    {
        fn_vError(szWhat, ulNumber);
        throw 0;
    }
    return r_oMap[ulNumber];
}

/* one direction of a connection: reads a packet with the game's code and collects the messages, written anew */
class tdConnection : public CUnknown005426B0
{
public:
    tdConnection(tdstKnown *p_stKnown, bool bToServer) : m_p_stKnown(p_stKnown), m_bToServer(bToServer), m_ulNbReliable(0) {}
    virtual void fv_vUnknown4(CUnknown00544A40 *po_Bits) { m_oWritten.assign(po_Bits->m_oData.begin(), po_Bits->m_oData.end()); }
    virtual void fv_vUnknown8(CUnknown00544A40 *po_Bits) {}
    virtual void fv_vUnknownC(unsigned long ulType, CUnknown00544800 *po_Bits);
    CUnknown005451A0 *fn_po_ToServer(CUnknown00544800 *po_Bits, unsigned long ulKind);
    CUnknown005451A0 *fn_po_ToClient(CUnknown00544800 *po_Bits, unsigned long ulKind);
    CUnknown005451A0 *fn_po_Players(CUnknown00544800 *po_Bits, unsigned long ulKind);
    void fn_vPerso(CUnknown00544800 *po_Bits, tdstUnknown00548C80 *p_stType, CUnknown00544A40 *po_New);
    void fn_vVariables(CUnknown00544800 *po_Bits, tdstUnknown00548C80 *p_stType, CUnknown00544A40 *po_New);
    tdstKnown    *m_p_stKnown;
    bool          m_bToServer;
    unsigned long m_ulNbReliable;       /* that still come */
    tdBytes       m_oWritten;
};

/* all variables of an object */
void tdConnection::fn_vVariables(CUnknown00544800 *po_Bits, tdstUnknown00548C80 *p_stType, CUnknown00544A40 *po_New)
{
    for (unsigned int ui = 0; ui + 1 < p_stType->m_oElements.size(); ui++)
        fn_vVariable(po_Bits, p_stType->m_oElements[ui + 1].m_ulUnknown0 - p_stType->m_oElements[ui].m_ulUnknown0, po_New);
}

/* what makes an always object: place, generator, variables (CUnknown004A2F40) */
void tdConnection::fn_vPerso(CUnknown00544800 *po_Bits, tdstUnknown00548C80 *p_stType, CUnknown00544A40 *po_New)
{
    MAT_tdstTransformation stMatrix;
    unsigned long          ulNbBits;

    FUN_004A2890(po_New, *(FUN_004A2990(po_Bits, stMatrix), &stMatrix));
    FUN_00544B60(po_New, FUN_005448A0(po_Bits, 1), 1);
    FUN_00544B60(po_New, FUN_005448A0(po_Bits, 16), 16);
    ulNbBits = fn_ulUnknownInlinedPiecesOf(po_Bits, 6);
    M_CHECK(ulNbBits == p_stType->m_ulNbBits, ulNbBits, p_stType->m_ulNbBits);
    fn_vUnknownInlinedPieces(po_New, ulNbBits, 6);
    fn_vVariables(po_Bits, p_stType, po_New);
}

static void fn_vCopy(CUnknown00544800 *po_Bits, CUnknown00544A40 *po_New, unsigned int uiNbBits)
{
    po_New->FUN_00542290(po_Bits->FUN_00542600(uiNbBits), uiNbBits);
}

CUnknown005451A0 *tdConnection::fn_po_Players(CUnknown00544800 *po_Bits, unsigned long ulKind)
{
    CUnknown005451A0 *po_New = new CUnknown005451A0(64);
    unsigned long     ulLength;

    po_New->FUN_00542290(ulKind, 3);
    switch (ulKind)
    {
    case 0:
        break;
    case 2:
        M_CHECK(!m_bToServer, ulKind, 0);
        break;
    case 1:
        {
            CUnknown0054CEA0 oFlags;

            M_CHECK(m_bToServer, ulKind, 0);
            FUN_0054CEB0(po_Bits, oFlags);
            FUN_0054CED0(po_New, oFlags);
        }
        break;
    case 3:
        M_CHECK(!m_bToServer, ulKind, 0);
        fn_vCopy(po_Bits, po_New, 32);
        fn_vCopy(po_Bits, po_New, 32);
        break;
    case 4:
        if (m_bToServer)
            fn_vCopy(po_Bits, po_New, 32);
        fn_vCopy(po_Bits, po_New, 32);
        fn_vCopy(po_Bits, po_New, 32);
        ulLength = FUN_00544830(po_Bits);
        FUN_00544B00(po_New, ulLength);
        M_CHECK(ulLength < 32, ulLength, 0);
        while (ulLength-- && ulLength < 32)         /* 8 times too many bytes: docs/BUGS.md */
        {
            fn_vCopy(po_Bits, po_New, 32);
            fn_vCopy(po_Bits, po_New, 32);
        }
        break;
    default:
        fn_vError("unknown message about players", ulKind);
        throw 0;
    }
    return po_New;
}

CUnknown005451A0 *tdConnection::fn_po_ToServer(CUnknown00544800 *po_Bits, unsigned long ulKind)
{
    CUnknown005451A0    *po_New = new CUnknown005451A0(64);
    tdstUnknown00548C80 *p_stType;
    unsigned long        ulNumber, ulLocal, ulNb, ulBit;
    char                 a256_cName[256];

    po_New->FUN_00542290(ulKind, 3);
    switch (ulKind)
    {
    case 0:
        ulNumber = FUN_005448A0(po_Bits, 8);
        ulNb = fn_ulUnknownInlinedPieces(po_Bits, 5);
        p_stType = new tdstUnknown00548C80(ulNumber);
        p_stType->m_ulUnknown4 = FUN_005448A0(po_Bits, 8);
        FUN_00544B60(po_New, ulNumber, 8);
        fn_vUnknownInlinedPieces(po_New, ulNb, 5);
        FUN_00544B60(po_New, p_stType->m_ulUnknown4, 8);
        for (ulBit = 0; ulNb--;)
        {
            unsigned long ulNbBits = fn_ulUnknownInlinedPieces(po_Bits, 6);
            unsigned long ulFlags = FUN_005448A0(po_Bits, 8);
            unsigned long ulUnknown8 = FUN_005448A0(po_Bits, 2);

            p_stType->fn_vUnknownInlinedAdd(ulBit, ulFlags, ulUnknown8);
            ulBit += ulNbBits;
            fn_vUnknownInlinedPieces(po_New, ulNbBits, 6);
            FUN_00544B60(po_New, ulFlags, 8);
            FUN_00544B60(po_New, ulUnknown8, 2);
        }
        p_stType->m_ulNbBits = ulBit;
        p_stType->fn_vUnknownInlinedAdd(ulBit, 0, 0);
        m_p_stKnown->m_oTypes[ulNumber] = p_stType;
        break;
    case 1:
    case 2:
        fn_vCopy(po_Bits, po_New, 32);
        ulLocal = FUN_005448A0(po_Bits, 8);
        ulNumber = FUN_005448A0(po_Bits, 8);
        FUN_00544B60(po_New, ulLocal, 8);
        FUN_00544B60(po_New, ulNumber, 8);
        fn_vCopy(po_Bits, po_New, 8);
        fn_vCopy(po_Bits, po_New, 32);
        p_stType = m_p_stKnown->m_oLocals[ulLocal] = fn_p_stFind(m_p_stKnown->m_oTypes, ulNumber, "object of an unknown type");
        if (ulKind == 1)
        {
            CUnknown005451A0 oPerso(512);

            ulNb = fn_ulUnknownInlinedPieces(po_Bits, 6);
            fn_vPerso(po_Bits, p_stType, &oPerso);
            M_CHECK(FUN_00544DA0(&oPerso) == ulNb, FUN_00544DA0(&oPerso), ulNb);
            fn_vUnknownInlinedPieces(po_New, ulNb, 6);
            FUN_00544D60(po_New, &oPerso);
        }
        else
        {
            FUN_005449C0(po_Bits, a256_cName, sizeof(a256_cName), 8);
            FUN_00544D20(po_New, a256_cName, 8);
        }
        fn_vVariables(po_Bits, p_stType, po_New);
        break;
    case 3:
        ulNumber = FUN_005448A0(po_Bits, 16);
        ulNb = FUN_005448A0(po_Bits, 5);
        FUN_00544B60(po_New, ulNumber, 16);
        FUN_00544B60(po_New, ulNb, 5);
        p_stType = fn_p_stFind(m_p_stKnown->m_oSlots, ulNumber, "variable of an unknown object");
        M_CHECK(ulNb + 1 < p_stType->m_oElements.size(), ulNb, p_stType->m_oElements.size());
        fn_vVariable(po_Bits, p_stType->m_oElements[ulNb + 1].m_ulUnknown0 - p_stType->m_oElements[ulNb].m_ulUnknown0, po_New);
        break;
    case 4:
        fn_vCopy(po_Bits, po_New, 16);
        break;
    case 5:
        fn_vCopy(po_Bits, po_New, 16);
        fn_vCopy(po_Bits, po_New, 1);
        break;
    default:
        fn_vError("unknown message to the server", ulKind);
        throw 0;
    }
    return po_New;
}

/* these are written by the game's own functions */
CUnknown005451A0 *tdConnection::fn_po_ToClient(CUnknown00544800 *po_Bits, unsigned long ulKind)
{
    tdstUnknown00548CA0 oObject;
    unsigned long       ulNumber, ulLocal, ulSection;
    CUnknown005451A0    oBits(512);
    tdBytes             oData;
    CUnknown005451A0   *po_New;

    if (ulKind == 1 || ulKind == 2)
        oObject.m_oId.m_ulFlag = po_Bits->FUN_00542600(32);
    ulNumber = FUN_005448A0(po_Bits, 16);
    switch (ulKind)
    {
    case 1:
        {
            unsigned long ulKindOfType = FUN_005448A0(po_Bits, 8);
            unsigned long ulFactory = FUN_005448A0(po_Bits, 8);

            oObject.m_p_stType = m_p_stKnown->m_oSlots[ulNumber] = fn_p_stFind(m_p_stKnown->m_oTypes, ulKindOfType, "object of an unknown type");
            M_CHECK(ulFactory == oObject.m_p_stType->m_ulUnknown4, ulFactory, oObject.m_p_stType->m_ulUnknown4);
            oObject.m_ulOwner = FUN_005448A0(po_Bits, 8);
            fn_vPerso(po_Bits, oObject.m_p_stType, &oBits);
            oObject.m_ulNbBits = FUN_00544DA0(&oBits);
            oData = fn_oBytes(&oBits);
            oObject.m_p_ucData = oData.data();
            po_New = tdstUnknown005498C0(ulNumber, &oObject).fn_po_Bits();
            break;
        }
    case 2:
        ulLocal = FUN_005448A0(po_Bits, 8);
        oObject.m_ulOwner = FUN_005448A0(po_Bits, 8);
        m_p_stKnown->m_oSlots[ulNumber] = fn_p_stFind(m_p_stKnown->m_oLocals, ulLocal, "answer for an unknown object");
        po_New = tdstUnknown0054A180(ulNumber, ulLocal, &oObject).fn_po_Bits();
        break;
    case 3:
    case 4:
        oObject.m_p_stType = fn_p_stFind(m_p_stKnown->m_oSlots, ulNumber, "variable of an unknown object");
        ulSection = FUN_005448A0(po_Bits, 5);
        if (ulKind == 3)
        {
            M_CHECK(ulSection == oObject.m_p_stType->m_oElements.size() - 1, ulSection, oObject.m_p_stType->m_oElements.size());
            fn_vVariables(po_Bits, oObject.m_p_stType, &oBits);
            oData = fn_oBytes(&oBits);
            oObject.m_p_ucVars = oData.data();
            po_New = tdstUnknown0054A220(ulNumber, &oObject).fn_po_Bits();
            break;
        }
        M_CHECK(ulSection + 1 < oObject.m_p_stType->m_oElements.size(), ulSection, oObject.m_p_stType->m_oElements.size());
        {
            unsigned long ulFirst = oObject.m_p_stType->m_oElements[ulSection].m_ulUnknown0;
            unsigned long ulNbBits = oObject.m_p_stType->m_oElements[ulSection + 1].m_ulUnknown0 - ulFirst;

            fn_vVariable(po_Bits, ulNbBits, &oBits);
            oData = fn_oBytes(&oBits);

            tdBytes          oVars((oObject.m_p_stType->m_ulNbBits + 7) / 8 + 1);
            CUnknown00544800 oValue(oData.data(), oData.size());

            oValue.FUN_00544F60(oVars.data(), ulFirst, ulNbBits);
            oObject.m_p_ucVars = oVars.data();
            po_New = tdstUnknown0054B640(ulNumber, &oObject, ulSection).fn_po_Bits();
            oObject.m_p_ucVars = NULL;
        }
        break;
    case 5:
        po_New = tdstUnknown0054A670(ulNumber).fn_po_Bits();
        break;
    case 6:
        po_New = tdstUnknown0054B040(ulNumber, FUN_005448A0(po_Bits, 8)).fn_po_Bits();
        break;
    default:
        fn_vError("unknown message to a client", ulKind);
        throw 0;
    }
    oObject.m_p_ucData = oObject.m_p_ucVars = NULL;     /* not its own */
    return po_New;
}

void tdConnection::fv_vUnknownC(unsigned long ulType, CUnknown00544800 *po_Bits)
{
    CUnknown005451A0 *po_New;
    bool              bReliable = m_ulNbReliable != 0;
    unsigned long     ulKind = 0;

    if (ulType == 1 || ulType == 2)
        ulKind = FUN_005448A0(po_Bits, 3);
    if (ulType == 1)
        po_New = fn_po_Players(po_Bits, ulKind);
    else if (ulType == 2)
        po_New = m_bToServer ? fn_po_ToServer(po_Bits, ulKind) : fn_po_ToClient(po_Bits, ulKind);
    else if (ulType == 3)
    {
        char a256_cText[256];

        po_New = new CUnknown005451A0(64);
        for (int i = m_bToServer; i < 2; i++)
        {
            FUN_005449C0(po_Bits, a256_cText, sizeof(a256_cText), 8);
            FUN_00544D20(po_New, a256_cText, 8);
        }
    }
    else
    {
        fn_vError("unknown type of message", ulType);
        throw 0;
    }
    fn_vCount(m_bToServer ? "message to server %d.%d" : "message to client %d.%d", ulType, ulKind);
    if (bReliable)
    {
        m_ulNbReliable--;
        fn_vUnknownInlinedAdd(tdstUnknown00548100(ulType, po_New));
    }
    else
        fn_vUnknownInlinedAdd(tdstUnknown00548240(ulType, po_New, 0ul, 0));
}

static void fn_vCompare(const tdBytes &r_oOld, const tdBytes &r_oNew, unsigned int uiFirst, const char *szWhat)
{
    unsigned int ui = uiFirst;

    while (ui < r_oOld.size() && ui < r_oNew.size() && r_oOld[ui] == r_oNew[ui])
        ui++;
    if (r_oOld.size() != r_oNew.size() || ui != r_oOld.size())
    {
        fn_vError(szWhat, ui, r_oOld.size());
        if (gs_iErrors < 5)
            for (int i = 0; i < 2; i++)
            {
                const tdBytes &r_oData = i ? r_oNew : r_oOld;

                printf(i ? "  new " : "  old ");
                for (ui = 0; ui < r_oData.size(); ui++)
                    printf("%02x", r_oData[ui]);
                printf("\n");
            }
    }
}

static void fn_vSessionPacket(tdBytes oData, bool bToServer, tdstKnown *p_stKnown)
{
    tdConnection     oConnection(p_stKnown, bToServer);
    CUnknown00544800 oHead(oData.data(), oData.size());
    CUnknown00544800 oBits(oData.data(), oData.size());

    FUN_005449F0(&oHead, 32);
    oConnection.m_ulUnknown40 = 0xFFFFFFFF;         /* no packet was sent at this time yet */

    unsigned long ulLastTime = FUN_00544830(&oHead);
    unsigned long ulReceived = FUN_005448A0(&oHead, 24);
    unsigned long ulFirst = FUN_005448A0(&oHead, 24);

    oConnection.m_ulNbReliable = fn_ulUnknownInlinedPiecesOf(&oHead, 6);
    oConnection.m_oUnknown28 = ulFirst;             /* all messages before this packet's are there: it reads each one */
    try
    {
        oConnection.FUN_00542320(&oBits);
    }
    catch (int)
    {
        return;
    }
    M_CHECK(oConnection.m_ulNbReliable == 0, oConnection.m_ulNbReliable, 0);
    M_CHECK(oConnection.m_oUnknown8.size() + ulFirst == oConnection.m_oUnknown28, ulFirst, 0);
    if (oConnection.m_oUnknown8.empty() && oConnection.m_oUnknown14.empty())
    {
        fn_vError("a packet without messages");
        return;
    }
    /* the answer's heads: what it has received, its own first message */
    oConnection.m_ulUnknown2C = ulLastTime;
    oConnection.m_oUnknown28 = ulReceived;
    oConnection.m_oUnknown24 = ulFirst;
    oConnection.FUN_00541EA0();
    fn_vCompare(oData, oConnection.m_oWritten, 4, "another session packet: first byte, size");     /* its time is the clock's */
    fn_vCount(bToServer ? "session packet to server" : "session packet to client");
}

/* what no recording has: packets written here bit by bit, after docs/NETWORK.md, with values by chance */
static void fn_vRandom(CUnknown00544A40 *po_Bits, unsigned long ulNbBits)
{
    while (ulNbBits--)
        FUN_00544B60(po_Bits, fn_ulRandom() & 1, 1);
}

static void fn_vHead(CUnknown00544A40 *po_Bits, unsigned long ulNbReliable)
{
    fn_vRandom(po_Bits, 31);                /* times: not 0, which would not be read */
    FUN_00544B60(po_Bits, 1, 1);
    fn_vRandom(po_Bits, 32 + 24);
    FUN_00544B60(po_Bits, 7, 24);
    fn_vUnknownInlinedPieces(po_Bits, ulNbReliable, 6);
}

static void fn_vReliable(CUnknown00544A40 *po_Bits, unsigned long ulType, CUnknown00544A40 *po_Message)
{
    fn_vUnknownInlinedPieces(po_Bits, FUN_00544DA0(po_Message) + 4, 8);
    FUN_00544B60(po_Bits, ulType, 4);
    FUN_00544D60(po_Bits, po_Message);
}

/* place and generator of an always object */
static void fn_vRandomPerso(CUnknown00544A40 *po_Bits, unsigned long ulMatrix, unsigned long ulNbBits)
{
    unsigned long ulPlace = 320;

    if (ulMatrix == MAT_eTransform_Uninitialized || ulMatrix == MAT_eTransform_Identity)
        ulPlace = 0;
    else if (ulMatrix == MAT_eTransform_Translation)
        ulPlace = 48;
    else if (ulMatrix == MAT_eTransform_Rotation)
        ulPlace = 104;
    FUN_00544B60(po_Bits, ulMatrix, 4);
    fn_vRandom(po_Bits, ulPlace);
    fn_vRandom(po_Bits, 17);
    fn_vUnknownInlinedPieces(po_Bits, ulNbBits, 6);
    fn_vRandom(po_Bits, ulNbBits);
}

static void fn_vTestMessages(void)
{
    static const unsigned char s_a_ucNbBits[] = { 1, 1, 16, 1, 5, 48, 200, 1, 60, 42, 20, 14, 8, 32, 1, 3 };
    const unsigned long        ulNb = sizeof(s_a_ucNbBits);
    unsigned long              ulTotal = 0, ulMatrix, i;
    tdstKnown                  stKnown;

    for (i = 0; i < ulNb; i++)
        ulTotal += s_a_ucNbBits[i];
    for (ulMatrix = 0; ulMatrix < 10; ulMatrix++)
    {
        CUnknown005451A0 oServer(2048), oClient(2048), oType(64), oNew(64), oDelete(64), oTake(64), oChat(64), oCreate(64), oAll(64), oGone(64),
            oOwner(64), oChatAll(64), oPerso(512);

        /* to the server: type 9, object with the number 33, delete, take, chat, and a keep-alive that is not reliable */
        FUN_00544B60(&oType, 0, 3);
        FUN_00544B60(&oType, 9, 8);
        fn_vUnknownInlinedPieces(&oType, ulNb, 5);
        FUN_00544B60(&oType, 2, 8);
        for (i = 0; i < ulNb; i++)
        {
            fn_vUnknownInlinedPieces(&oType, s_a_ucNbBits[i], 6);
            fn_vRandom(&oType, 10);
        }
        fn_vRandomPerso(&oPerso, ulMatrix, ulTotal);
        FUN_00544B60(&oNew, 1, 3);
        fn_vRandom(&oNew, 32);
        FUN_00544B60(&oNew, 33, 8);
        FUN_00544B60(&oNew, 9, 8);
        fn_vRandom(&oNew, 8 + 32);
        fn_vUnknownInlinedPieces(&oNew, FUN_00544DA0(&oPerso), 6);
        FUN_00544D60(&oNew, &oPerso);
        fn_vRandom(&oNew, ulTotal);
        FUN_00544B60(&oDelete, 4, 3);
        fn_vRandom(&oDelete, 16);
        FUN_00544B60(&oTake, 5, 3);
        fn_vRandom(&oTake, 17);
        FUN_00544D20(&oChat, "Hello", 8);
        fn_vHead(&oServer, 5);
        fn_vReliable(&oServer, 2, &oType);
        fn_vReliable(&oServer, 2, &oNew);
        fn_vReliable(&oServer, 2, &oDelete);
        fn_vReliable(&oServer, 2, &oTake);
        fn_vReliable(&oServer, 3, &oChat);
        FUN_00544B60(&oServer, 1, 4);
        FUN_00544B60(&oServer, 0, 3);
        fn_vSessionPacket(fn_oBytes(&oServer), true, &stKnown);

        /* to a client: object 300, all its variables, each alone, delete, owner, chat */
        FUN_00544B60(&oCreate, 1, 3);
        fn_vRandom(&oCreate, 32);
        FUN_00544B60(&oCreate, 300, 16);
        FUN_00544B60(&oCreate, 9, 8);
        FUN_00544B60(&oCreate, 2, 8);
        fn_vRandom(&oCreate, 8);
        fn_vRandomPerso(&oCreate, ulMatrix, ulTotal);
        FUN_00544B60(&oAll, 3, 3);
        FUN_00544B60(&oAll, 300, 16);
        FUN_00544B60(&oAll, ulNb, 5);
        fn_vRandom(&oAll, ulTotal);
        FUN_00544B60(&oGone, 5, 3);
        fn_vRandom(&oGone, 16);
        FUN_00544B60(&oOwner, 6, 3);
        fn_vRandom(&oOwner, 24);
        FUN_00544D20(&oChatAll, "Rayman", 8);
        FUN_00544D20(&oChatAll, "Hello", 8);
        fn_vHead(&oClient, 5);
        fn_vReliable(&oClient, 2, &oCreate);
        fn_vReliable(&oClient, 2, &oAll);
        fn_vReliable(&oClient, 2, &oGone);
        fn_vReliable(&oClient, 2, &oOwner);
        fn_vReliable(&oClient, 3, &oChatAll);
        for (i = 0; i < ulNb; i++)
        {
            FUN_00544B60(&oClient, 2, 4);
            FUN_00544B60(&oClient, 4, 3);
            FUN_00544B60(&oClient, 300, 16);
            FUN_00544B60(&oClient, i, 5);
            fn_vRandom(&oClient, s_a_ucNbBits[i]);
        }
        fn_vSessionPacket(fn_oBytes(&oClient), false, &stKnown);
    }
}

/* ---- the messages of the library ---- */

static void fn_vMessage(tdBytes oData, bool bUDP, bool bToServer, tdstKnown *p_stKnown)
{
    unsigned int uiSize = FUN_004B0A70((char *)oData.data());
    tdBytes      oCopy = oData;
    char        *p_cNew;
    int          iSize;

    if (uiSize != oData.size())
    {
        fn_vError("another size in the head", uiSize, oData.size());
        return;
    }
    if (FUN_0056FDB0((char *)oData.data()) == 0)
    {
        clGSMessage *po_Message = FUN_00570440((char *)oCopy.data());

        if (po_Message == NULL)
        {
            fn_vError("library message not read");
            return;
        }
        fn_vCount("library message %d", po_Message->m_ucType);
        p_cNew = po_Message->fv_p_cUnknown1(&iSize);
        delete po_Message;
    }
    else
    {
        clGameMessage *po_Message = FUN_00572360((char *)oCopy.data());
        unsigned int   uiTimes = bUDP ? 8 : 0;
        unsigned char  ucChannel = 0;

        fn_vCount(bUDP ? "game message %d by UDP" : "game message %d by TCP", po_Message->m_ucType);
        if (po_Message->m_iSize <= (int)uiTimes)
            fn_vError("short game message", po_Message->m_iSize);
        else
        {
            ucChannel = po_Message->m_p_ucData[uiTimes];
            fn_vCount("channel 0x%02X", ucChannel);
        }
        if (ucChannel == 1)
            fn_vSessionPacket(tdBytes(po_Message->m_p_ucData + uiTimes + 1, po_Message->m_p_ucData + po_Message->m_iSize), bToServer, p_stKnown);
        p_cNew = po_Message->fv_p_cUnknown1(&iSize);
        delete po_Message;
    }
    fn_vCompare(oData, tdBytes(p_cNew, p_cNew + iSize), 0, "another message: first byte, size");
    FUN_0049CB70(p_cNew);
}

/* the list of games: a size, then a list */
static void fn_vLan(const tdBytes &r_oData)
{
    clDataBin       oOld;
    clDataBin       oNew;
    clDataList      oList;
    clDataList      oInner;
    clDataSerialize oSerialize;
    char            a16_cType[16];

    M_CHECK(FUN_004B0A70((const char *)r_oData.data()) == (int)r_oData.size(), r_oData.size(), 0);
    oOld.fv_vSet((const char *)r_oData.data() + 3, r_oData.size() - 3);
    if (!oSerialize.FUN_00558A10(&oOld, &oList) || !oList.FUN_00558140(&oInner, 1) || !oInner.FUN_005582D0(a16_cType, 0, sizeof(a16_cType)))
    {
        fn_vError("list message not read");
        return;
    }
    oSerialize.FUN_00559020(&oList, &oNew);
    fn_vCount("list message %d", atoi(a16_cType));
    fn_vCompare(tdBytes(r_oData.begin() + 3, r_oData.end()), tdBytes(oNew.begin(), oNew.end()), 0, "another list message: first byte, size");
}

int main(void)
{
    static char s_szLine[0x10000];
    tdBytes     a2_oStream[2];              /* TCP: sent, received */
    tdstKnown   stKnown;
    int         iClient = -1;               /* 1: the recording is of a client */

    g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    HMU_fn_vFirstInit();
    HMU_fn_vInitTempFixMemory(15000000);
    gs_poSession = new tdSession;

    fn_vTestNumbers();
    fn_vTestSections();
    fn_vTestPing();
    fn_vTestData();
    fn_vTestMessages();

    std::vector<std::string> oLines;

    while (fgets(s_szLine, sizeof(s_szLine), stdin))
        oLines.push_back(s_szLine);
    for (std::string &r_oLine : oLines)     /* only a client connects */
        iClient = iClient == 1 || r_oLine.find(" connect ") != std::string::npos;
    for (std::string &r_oLine : oLines)
    {
        char    a16_cWhat[16], a64_cAddress[64];
        int     iHex = 0;
        tdBytes oData;

        gs_ulPacket++;
        if (sscanf(r_oLine.c_str(), "%*u %15s %63s %n", a16_cWhat, a64_cAddress, &iHex) != 2 || !iHex || !isxdigit(r_oLine[iHex]) ||
            r_oLine.compare(iHex, 5, "error") == 0)
        {
            fn_vCount("lines without data");
            continue;
        }
        for (const char *sz = r_oLine.c_str() + iHex; isxdigit(sz[0]) && isxdigit(sz[1]); sz += 2)
        {
            unsigned int uiByte;

            sscanf(sz, "%2x", &uiByte);
            oData.push_back((unsigned char)uiByte);
        }

        bool bSent = a16_cWhat[0] == 's';
        bool bUDP = strchr(a64_cAddress, ':') != NULL;

        if (!bUDP)
        {
            tdBytes &r_oStream = a2_oStream[!bSent];

            r_oStream.insert(r_oStream.end(), oData.begin(), oData.end());
            while (r_oStream.size() >= 3)
            {
                unsigned int uiSize = FUN_004B0A70((char *)r_oStream.data());

                if (uiSize < 6)
                {
                    fn_vError("size in the TCP stream", uiSize);
                    break;
                }
                if (r_oStream.size() < uiSize)
                    break;
                fn_vMessage(tdBytes(r_oStream.begin(), r_oStream.begin() + uiSize), false, bSent == (iClient == 1), &stKnown);
                r_oStream.erase(r_oStream.begin(), r_oStream.begin() + uiSize);
            }
        }
        else if (oData.size() > 5 && oData[3] == 's' && isdigit(oData[4]))       /* a list begins with a text, "ADDRESS-NUMBER" */
            fn_vLan(oData);
        else
            fn_vMessage(oData, true, bSent == (iClient == 1), &stKnown);
    }
    M_CHECK(a2_oStream[0].empty() && a2_oStream[1].empty(), a2_oStream[0].size(), a2_oStream[1].size());
    for (auto &r_oCount : gs_oCounts)
        printf("%8lu %s\n", r_oCount.second, r_oCount.first.c_str());
    printf("%d errors\n", gs_iErrors);
    fflush(stdout);
    /* without the destructors: the game's global objects expect a game that has run */
    _Exit(gs_iErrors > 100 ? 100 : gs_iErrors);
    return 0;
}
