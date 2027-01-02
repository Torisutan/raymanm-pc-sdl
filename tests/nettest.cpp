/*
 * tests/nettest.cpp -- the network code's readers and writers, without a network: checks of the bit buffers, then every packet
 * of a recording (tests/packets) is taken apart and put together again and must give the same bytes. Linked with all objects
 * of the game; tools/nettest.py runs it. Usage: nettest < RECORDING; the exit code is the number of errors (at most 100).
 */
#include <SDL3/SDL_timer.h>
#include "NET/netsharedserver.hpp"
#include "NET/netshared.hpp"
#include "NET/netgamesocket.hpp"
#include "NET/netgameplayers.hpp"
#include "NET/netgamedb.hpp"
#include "NET/netgameconfig.hpp"
#include "NET/netsession.h"
#include <stdlib.h>
#include <map>
#include <string>
#include <vector>

extern "C"
{
#include "HMU/HMU_Priv.h"
#include "MMG/ErrMmg.h"
#include "FIL/Specif/PC_Path.h"
}
#undef min
#undef max

typedef std::vector<unsigned char> tdBytes;

static int                                  gs_iErrors;
static unsigned int                         gs_ulPacket;    /* line of the recording */
static std::map<std::string, unsigned int> gs_oCounts;      /* what was checked */

static void fn_vError(const char *szWhat, int l1 = 0, int l2 = 0)
{
    if (gs_iErrors++ < 20)
        printf("ERROR line %u: %s (%d, %d)\n", gs_ulPacket, szWhat, l1, l2);
}

#define M_CHECK(bCondition, l1, l2) do { if (!(bCondition)) fn_vError(#bCondition, l1, l2); } while (0)

static void fn_vCount(const char *szFormat, int i1 = 0, int i2 = 0)
{
    char a64_c[64];

    sprintf(a64_c, szFormat, i1, i2);
    gs_oCounts[a64_c]++;
}

/* ---- the bit buffers ---- */

static unsigned int gs_ulRandom = 1;

static unsigned int fn_ulRandom(void)
{
    gs_ulRandom = gs_ulRandom * 1664525 + 1013904223;
    return gs_ulRandom >> 8 ^ gs_ulRandom << 16;
}

static unsigned int fn_ulMask(unsigned int uiNbBits) { return 0xFFFFFFFF >> (32 - uiNbBits); }

static tdBytes fn_oBytes(CBitWriter *po_Bits)
{
    NET_fn_vFillLastByte(po_Bits);
    return tdBytes(po_Bits->m_oData.begin(), po_Bits->m_oData.end());
}

static void fn_vTestNumbers(void)
{
    /* each kind of number after 0 to 7 other bits, and one bit behind it that must still be right */
    for (unsigned int uiBefore = 0; uiBefore < 8; uiBefore++)
    {
        for (int i = 0; i < 2000; i++)
        {
            CBitWriter oWrite(64);
            unsigned int     ulValue = fn_ulRandom();
            unsigned int     uiNb = 1 + fn_ulRandom() % 24;
            unsigned int     ulBefore = uiBefore ? fn_ulRandom() & fn_ulMask(uiBefore) : 0;
            float            fValue = (int)(ulValue << 12) / 4096 / 64.0f;      /* 14:6 */

            if (uiBefore)
                NET_fn_vWriteBits(&oWrite, ulBefore, uiBefore);
            NET_fn_vWriteBits(&oWrite, ulValue & fn_ulMask(uiNb), uiNb);
            NET_fn_vWriteSigned(&oWrite, ulValue, uiNb);
            NET_fn_vWriteLong(&oWrite, ulValue);
            NET_fn_vWritePieces(&oWrite, ulValue, 5);
            NET_fn_vWriteLongPieces(&oWrite, ulValue, 8);
            NET_fn_vWriteReal(&oWrite, fValue, 14, 6);
            NET_fn_vWriteReal(&oWrite, fValue, 20, 12);
            NET_fn_vWriteBit(&oWrite, true);

            unsigned int     uiNbBits = NET_fn_uiGetNbBits(&oWrite);
            tdBytes          oData = fn_oBytes(&oWrite);
            CBitReader oRead(oData.data(), oData.size());

            M_CHECK(oData.size() == (uiNbBits + 7) / 8, oData.size(), uiNbBits);
            if (uiBefore)
                M_CHECK(NET_fn_ulReadBits(&oRead, uiBefore) == ulBefore, uiBefore, i);
            M_CHECK(NET_fn_ulReadBits(&oRead, uiNb) == (ulValue & fn_ulMask(uiNb)), uiNb, uiBefore);
            M_CHECK(NET_fn_lReadSigned(&oRead, uiNb) == (int)(ulValue << (32 - uiNb)) >> (32 - uiNb), uiNb, uiBefore);
            M_CHECK((unsigned int)NET_fn_lReadLong(&oRead) == ulValue, uiBefore, i);
            M_CHECK(NET_fn_ulReadPieces(&oRead, 5) == ulValue, uiBefore, i);
            M_CHECK(NET_fn_ulReadLongPieces(&oRead, 8) == ulValue, uiBefore, i);
            M_CHECK((float)NET_fn_dReadReal(&oRead, 14, 6) == fValue, uiBefore, i);
            M_CHECK((float)NET_fn_dReadReal(&oRead, 20, 12) == fValue, uiBefore, i);
            M_CHECK(NET_fn_ulReadBits(&oRead, 1) == 1, uiBefore, i);
            fn_vCount("bits: numbers");
        }
    }
}

/* bits uiFirst to uiFirst + uiNb of a buffer to a message and back; the bits behind them must not move */
/* the ping of the servers: five threads that ask this computer, one that asks an address no packet can be sent to */
static void fn_vTestPing(void)
{
    clPingServer oServer("127.0.0.1"), oNobody("240.0.0.1");
    int              iPing;
    int              iWait;

    for (iPing = 0; iPing < 5; iPing++)
        oServer.fn_vPing();
    for (iPing = 0; iPing < 5; iPing++)
    {
        for (iWait = 0; iWait < 500 && oServer.m_a_iResults[iPing] == -1; iWait++)
            SDL_Delay(10);
        M_CHECK(oServer.m_a_iResults[iPing] >= 0 && oServer.m_a_iResults[iPing] < 2000, iPing, oServer.m_a_iResults[iPing]);
    }
    oNobody.fn_vPing();
    for (iWait = 0; iWait < 500 && oNobody.m_a_iResults[0] == -1; iWait++)
        SDL_Delay(10);
    M_CHECK(oNobody.m_a_iResults[0] == -2, 0, oNobody.m_a_iResults[0]);
}

extern char *NET_g_szLocalAddress;

/* a player's number fits into 8 bits and is not the host's, however many came before; who came first keeps the own one */
static void fn_vTestConnectNumbers(void)
{
    clConnectList  oList(2, 30, 9, 4, 0);
    clTCPClient    oFirst;
    int            iPort;
    int            iFirst = 0, i, iWait, iId;

    NET_fn_bLibraryInit((char *)"127.0.0.1");
    iPort = oList.fn_iListen(47200, 1);     /* or the next one that is free */
    M_CHECK(iPort > 0, 0, iPort);
    if (iPort <= 0)
        return;
    M_CHECK(oFirst.fn_bConnect(NET_g_szLocalAddress, (unsigned short)iPort), 0, 0);
    for (iWait = 0; iWait < 500 && !iFirst; iWait++, SDL_Delay(1))
        iFirst = oList.fn_iAccept(0);
    for (i = 0; i < 300 && gs_iErrors < 20; i++)
    {
        clTCPClient oClient;

        M_CHECK(oClient.fn_bConnect(NET_g_szLocalAddress, (unsigned short)iPort), i, 0);
        for (iId = 0, iWait = 0; iWait < 500 && !(iId = oList.fn_iAccept(0)); iWait++)
            SDL_Delay(1);
        M_CHECK(iId >= 1 && iId <= NET_C_iMaxConnectId && iId != iFirst, i, iId);
        oList.erase(iId);
    }
    M_CHECK(oList.size() == 1, 0, oList.size());
}

/* two players with one address, as behind a router: who sends by UDP is known by his number, also with a new port */
static void fn_vTestSameAddress(void)
{
    clConnectList  oList(2, 30, 9, 4, 0);
    clTCPClient    a2_oClient[2];
    int            a2_iId[2] = { 0, 0 };
    int            iPort, i, iWait;
    unsigned int   ulAddress;

    iPort = oList.fn_iListen(47200, 1);
    M_CHECK(iPort > 0, 0, iPort);
    for (i = 0; i < 2; i++)
    {
        M_CHECK(a2_oClient[i].fn_bConnect(NET_g_szLocalAddress, (unsigned short)iPort), i, 0);
        for (iWait = 0; iWait < 500 && !(a2_iId[i] = oList.fn_iAccept(0)); iWait++)
            SDL_Delay(1);
        M_CHECK(a2_iId[i] != 0, i, 0);
        if (!a2_iId[i])
            return;
    }
    ulAddress = oList.find(a2_iId[0])->second->m_ulAddress;
    M_CHECK(oList.fn_poFind(ulAddress, 5002, a2_iId[1])->m_iId == a2_iId[1], 0, a2_iId[1]);     /* the second one is first */
    M_CHECK(oList.fn_poFind(ulAddress, 5001, a2_iId[0])->m_iId == a2_iId[0], 1, a2_iId[0]);
    M_CHECK(oList.fn_poFind(ulAddress, 5003, a2_iId[1])->m_iId == a2_iId[1], 2, a2_iId[1]);
    M_CHECK(oList.find(a2_iId[1])->second->m_iPort == 5003, 3, 0);
    M_CHECK(oList.fn_poFind(ulAddress, 5001, 0)->m_iId == a2_iId[0], 4, 0);                     /* without a number: by the port */
    M_CHECK(oList.fn_poFind(ulAddress + 1, 5003, a2_iId[1]) == NULL, 5, 0);                     /* another computer with his number */
    M_CHECK(oList.fn_poFind(ulAddress, 5002, 0) == NULL, 6, 0);
}

/* numbers in packets have the same bytes on every system: the lowest first in game messages, the highest first in lists */
static void fn_vTestByteOrder(void)
{
    static const unsigned char a8_ucTime[8] = { 0x78, 0x56, 0x34, 0x12, 0xE7, 3, 0, 0 };
    static const unsigned char a6_ucOwnId[6] = { 2, 1, 4, 0, 8, 0 };
    static const char          a13_cList[] = "L\xFF\xFF\xFF\xFE" "b\0\0\0\2xy";
    unsigned char              a8_uc[8];
    CGameClient                oClient;
    clDataSerialize            oSerialize;
    clDataBin                  oSource, oDest;
    clDataList                 oList;

    NET_fn_vSetInt(a8_uc, 0x12345678);
    NET_fn_vSetShort(a8_uc + 4, 999);
    NET_fn_vSetShort(a8_uc + 6, 0);
    M_CHECK(memcmp(a8_uc, a8_ucTime, 8) == 0, a8_uc[0], a8_uc[4]);
    NET_fn_vSetInt(a8_uc, -2);
    M_CHECK(a8_uc[0] == 0xFE && a8_uc[3] == 0xFF && NET_fn_iGetInt(a8_uc) == -2, a8_uc[0], NET_fn_iGetInt(a8_uc));

    oClient.fn_iOwnIdEvent(a6_ucOwnId, sizeof(a6_ucOwnId));
    M_CHECK(oClient.m_uwId == 0x102, oClient.m_uwId, 0);
    oClient.m_iTimeAsked = NET_fn_iGetClock();
    oClient.fn_iServerTimeEvent(a8_ucTime, sizeof(a8_ucTime));
    M_CHECK(oClient.m_stLastTime.m_iSeconds == 0x12345678 && oClient.m_stLastTime.m_iMilliseconds == 999, oClient.m_stLastTime.m_iSeconds, 0);

    oSource.fv_vSet(a13_cList, sizeof(a13_cList) - 1);
    M_CHECK(oSerialize.fn_bRead(&oSource, &oList) && oList.size() == 2 && ((clDataLong *)oList.fn_poGetData(0))->m_lValue == -2, oList.size(), 0);
    M_CHECK(oSerialize.fn_bWrite(&oList, &oDest) && oDest.size() == oSource.size() && memcmp(oDest.data(), a13_cList, oDest.size()) == 0, oDest.size(), 0);
}

/* a player's values in the data base of the service: from their default texts, into a query, back from an answer */
static void fn_vTestFields(void)
{
    static const struct { int iWins; float fBest; unsigned char a8_ucRest[8]; } stValues = { 42, 1.5f, { 'a', 'b', 'c', 'd', 1, 2, 255, 0 } };
    clFieldList oFields("SetInfo", "GetInfo");
    clDataList  oQuery, oValues, oRow, oShort;
    clDataBin   oText;
    clDBResult  oResult;
    int         iSize, iValue;
    char       *p_cData;

    oFields.fn_vAdd("Wins", NET_eField_Long, "42", 0);
    oFields.fn_vAdd("Best", NET_eField_Float, "1.5", 0);
    oFields.fn_vAdd("Team, with a name that is longer than its place", NET_eField_String, "abcdefgh", 4);
    oFields.fn_vAdd("Flags", NET_eField_Bin, "1-2--255", 4);
    p_cData = oFields.fn_p_cGetData(&iSize);
    M_CHECK(iSize == sizeof(stValues) && memcmp(p_cData, &stValues, sizeof(stValues)) == 0, iSize, 0);
    NET_fn_vFree(p_cData);

    clSetInfoQuery oSet("Rayman", &oFields);

    M_CHECK(!oSet.m_bAnswer && oSet.m_oText == "{call SetInfo(?, ?, ?, ?, ?)}", oSet.m_oText.size(), 0);
    oSet.fn_vGetData(&oQuery);
    M_CHECK(oQuery.fn_bGetDataBin(&oText, 2) && oQuery.fn_bGetList(&oValues, 3) && oValues.size() == 25, oValues.size(), 0);
    M_CHECK(oValues.fn_bGetInt(&iValue, 17) && iValue == 4, iValue, 0);      /* a text that fills its place */
    M_CHECK(oValues.fn_bGetDataBin(&oText, 24) && oText.size() == 4 && memcmp(oText.data(), stValues.a8_ucRest + 4, 4) == 0, oText.size(), 0);

    clFieldList    oNone("", "");
    clSetInfoQuery oNoSet("Rayman", &oNone);

    M_CHECK(!oNoSet.m_bAnswer && oNoSet.m_oText.empty(), 0, 0);

    /* an answer with too much and too little */
    oRow.fn_vAddBytes("Rayman", 6);
    oRow.fn_vAddBytes("-7", 2);
    oRow.fn_vAddBytes("0.25", 4);
    oRow.fn_vAddBytes("abcdefgh", 8);
    oRow.fn_vAddBytes("\5", 1);
    oFields.fn_vReadRow(&oRow);
    p_cData = oFields.fn_p_cGetData(&iSize);
    M_CHECK(*(int *)p_cData == -7 && *(float *)(p_cData + 4) == 0.25f, *(int *)p_cData, 0);
    M_CHECK(memcmp(p_cData + 8, "abcd\5\0\0", 8) == 0, p_cData[8], p_cData[12]);
    NET_fn_vFree(p_cData);
    oFields.fn_vReadRow(&oShort);
    oFields.fn_vSetData((const char *)&stValues, 6);
    p_cData = oFields.fn_p_cGetData(&iSize);
    M_CHECK(memcmp(p_cData, &stValues, 6) == 0 && p_cData[8] == 0 && p_cData[12] == 0, p_cData[8], p_cData[12]);
    NET_fn_vFree(p_cData);
    M_CHECK(!oResult.fn_bRead(&oRow) && oResult.fn_poGetRow(0) == NULL, 0, 0);
    fn_vCount("data base: fields");
}

/* a settings file: values that are empty, too long, or in no section */
static void fn_vTestConfig(void)
{
    std::string oLong(600, 'v');
    char        szFile[40], szText[16];
    FILE       *p_stFile;

    sprintf(szFile, "nettest%x.ini", (unsigned int)SDL_GetPerformanceCounter());
    p_stFile = fopen(szFile, "w");
    fprintf(p_stFile, "Lost=1\n[First]\nEmpty=\n=\nNumber=12 \nLong=%s\n%s=5\n[%s]\nNumber=3\n[Open\n", oLong.c_str(), oLong.c_str(), oLong.c_str());
    fclose(p_stFile);

    clConfigFile oConfig(szFile);

    remove(szFile);
    M_CHECK(oConfig.fn_iGetInt("First", "Number", 0) == 12, 0, 0);
    M_CHECK(oConfig.fn_iGetInt("First", "Empty", 8) == 8 && oConfig.fn_iGetInt("First", "Lost", 9) == 9, 0, 0);
    M_CHECK(oConfig.fn_iGetInt("First", oLong.c_str(), 0) == 5 && oConfig.fn_iGetInt(oLong.c_str(), "Number", 0) == 3, 0, 0);
    oConfig.fn_vGetText("First", "Long", "", szText, sizeof(szText));
    M_CHECK(strcmp(szText, "vvvvvvvvvvvvvvv") == 0, strlen(szText), 0);
    oConfig.fn_vGetText("None", "Long", oLong.c_str(), szText, sizeof(szText));
    M_CHECK(strcmp(szText, "vvvvvvvvvvvvvvv") == 0, strlen(szText), 0);
    oConfig.fn_vSetText("None", "Key", "new");
    oConfig.fn_vGetText("None", "Key", "", szText, sizeof(szText));
    M_CHECK(strcmp(szText, "new") == 0, 0, 0);
    fn_vCount("settings file");
}

static void fn_vTestSections(void)
{
    unsigned char a_ucSource[16];
    unsigned char a_ucDest[16];

    for (unsigned int uiFirst = 0; uiFirst < 16; uiFirst++)
    {
        for (unsigned int uiNb = 1; uiNb <= 80; uiNb++)
        {
            CBitWriter oWrite(128);

            for (int i = 0; i < 16; i++)
                a_ucSource[i] = (unsigned char)fn_ulRandom();
            memset(a_ucDest, 0, sizeof(a_ucDest));
            oWrite.fn_vWriteFrom(a_ucSource, uiFirst, uiNb);
            if (NET_fn_uiGetNbBits(&oWrite) != uiNb)
            {
                fn_vError("a section has another number of bits: first, number", uiFirst, uiNb);
                continue;
            }

            tdBytes          oData = fn_oBytes(&oWrite);
            CBitReader oRead(oData.data(), oData.size());

            oRead.fn_vReadAt(a_ucDest, uiFirst, uiNb);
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
        CBitWriter oInner(8);
        CBitWriter oWrite(8);
        unsigned char    a_ucData[32];
        unsigned char    a_ucRead[32];
        char             a256_cText[256];
        std::string      oText(uiNb, 'x');

        for (int i = 0; i < 32; i++)
            a_ucData[i] = (unsigned char)fn_ulRandom();
        NET_fn_vWriteBits(&oInner, 5, 3);
        NET_fn_vWriteData(&oInner, a_ucData, uiNb);
        NET_fn_vWriteText(&oInner, oText.c_str(), 8);
        NET_fn_vWriteBits(&oWrite, 1, 1);
        NET_fn_vAppendBits(&oWrite, &oInner);
        NET_fn_vWriteBit(&oWrite, true);

        tdBytes          oData = fn_oBytes(&oWrite);
        CBitReader oRead(oData.data(), oData.size());
        CBitReader oSkip(oData.data(), oData.size());

        M_CHECK(NET_fn_ulReadBits(&oRead, 4) == 13, uiNb, 0);
        NET_fn_vReadData(&oRead, a_ucRead, uiNb);
        M_CHECK(!memcmp(a_ucRead, a_ucData, uiNb / 8), uiNb, 0);
        if (uiNb & 7)           /* the last bits are read to the bottom of the byte and written from its top */
            M_CHECK(a_ucRead[uiNb / 8] == a_ucData[uiNb / 8] >> (8 - (uiNb & 7)), uiNb, 0);
        M_CHECK(NET_fn_uiReadText(&oRead, a256_cText, sizeof(a256_cText), 8) == uiNb && oText == a256_cText, uiNb, 0);
        M_CHECK(NET_fn_ulReadBits(&oRead, 1) == 1, uiNb, 0);
        NET_fn_vSkipBits(&oSkip, 4 + uiNb);
        M_CHECK(NET_fn_ulReadBits(&oSkip, 8) == uiNb, uiNb, 0);
        fn_vCount("bits: data and text");
    }

    /* texts longer than the buffer are cut, and what follows them is still found */
    for (unsigned int uiNb = 0; uiNb < 256; uiNb++)
    {
        CBitWriter oWrite(8);
        std::string      oText(uiNb, 'x');
        std::string      oCut(uiNb < 16 ? uiNb : 15, 'x');
        char             a17_cText[17];

        a17_cText[16] = 'e';
        NET_fn_vWriteText(&oWrite, oText.c_str(), 8);
        NET_fn_vWriteLongText(&oWrite, oText.c_str());
        NET_fn_vWriteBits(&oWrite, 5, 3);

        tdBytes          oData = fn_oBytes(&oWrite);
        CBitReader oRead(oData.data(), oData.size());

        M_CHECK(oData.size() == 1 + uiNb + 4 + uiNb * 8 + 1, uiNb, 0);
        M_CHECK(NET_fn_uiReadText(&oRead, a17_cText, 16, 8) == oCut.size() && oCut == a17_cText, uiNb, 0);
        NET_fn_vReadLongText(&oRead, a17_cText, 16);
        M_CHECK(oCut == a17_cText && a17_cText[16] == 'e', uiNb, 0);
        M_CHECK(NET_fn_ulReadBits(&oRead, 3) == 5, uiNb, 0);
        if (uiNb)               /* a message that is shorter than it says */
        {
            CBitReader oShort(oData.data(), uiNb);
            CBitReader oShortLong(oData.data() + 1 + uiNb, 4 + uiNb * 8 - 1);

            M_CHECK(NET_fn_uiReadText(&oShort, a17_cText, 16, 8) == 0 && !a17_cText[0], uiNb, 0);
            a17_cText[0] = 'x';
            NET_fn_vReadLongText(&oShortLong, a17_cText, 16);
            M_CHECK(!a17_cText[0] && oShortLong.m_iNbBits == 0, uiNb, 0);
        }
        fn_vCount("bits: texts cut to their buffer");
    }

    /* the end: nothing is read behind it */
    unsigned char    a_ucEnd[2] = { 0xFF, 0xFF };
    CBitReader oEnd(a_ucEnd, 1);

    M_CHECK(NET_fn_ulReadBits(&oEnd, 5) == 31, 0, 0);
    M_CHECK(NET_fn_ulReadBits(&oEnd, 4) == 0, 0, 0);
    M_CHECK(NET_fn_lReadLong(&oEnd) == 0, 0, 0);
}

/* ---- the variables ---- */

class tdWay : public CWay
{
public:
    virtual void fv_vStartConnection(void) {}
    virtual bool fv_bConnect(void) { return true; }
    virtual void fv_vUpdate(void) {}
    virtual void fv_vDisconnect(void) {}
};

/* the session, for its time */
class tdSession : public CClientSession
{
public:
    tdSession(void) : CClientSession(new tdWay), m_ulNow(0) {}
    virtual int fv_lGetTime(void) { return m_ulNow; }
    unsigned int m_ulNow;
};

static tdSession *gs_poSession;

/* reads a variable's bits with the class that has this size and writes them again; a type's description says only the size */
static void fn_vVariable(CBitReader *po_Bits, unsigned int ulNbBits, CBitWriter *po_New)
{
    MTH3D_tdstVector  stVector = { 0, 0, 0 };
    MTH3D_tdstVector  stSpeed = { 0, 0, 0 };
    MTH3D_tdstVector  stThird = { 0, 0, 0 };
    CVarValue *po_Value = NULL;
    float             fValue = 0;
    int               lValue = 0;
    char              cValue = 0;

    fn_vCount("variable of %d bits", ulNbBits);
    switch (ulNbBits)
    {
    case 200:
        {
            CDeadReckoningVar oReckon(0, &stVector, &stSpeed, &stThird);
            unsigned int     ulTime;

            {
                CBitReader oTime = *po_Bits;

                NET_fn_vSkipBits(&oTime, 168);
                ulTime = NET_fn_lReadLong(&oTime);
            }
            gs_poSession->m_ulNow = 0;              /* as if no time had passed: the point does not move on */
            oReckon.fv_vRead(po_Bits);
            oReckon.fv_vUpdate();
            gs_poSession->m_ulNow = ulTime;
            oReckon.fv_vWrite(po_New);
            return;
        }
    case 1:
        {
            CBooleanVar oFlag(0, 0U, &cValue);

            oFlag.fv_vRead(po_Bits);
            oFlag.fv_vWrite(po_New);
            return;
        }
    case 60:
        po_Value = new CVectorValue(14, 6, 14, 6, 14, 6, &stVector);
        break;
    case 48:
        po_Value = new CVectorValue(8, 8, 8, 8, 8, 8, &stVector);
        break;
    case 42:
        po_Value = new CVectorValue(4, 10, 4, 10, 4, 10, &stVector);
        break;
    case 20:
        po_Value = new CRealValue(14, 6, &fValue);
        break;
    case 14:
        po_Value = new CRealValue(4, 10, &fValue);
        break;
    default:
        if (ulNbBits <= 32)
            po_Value = new CIntegerValue(ulNbBits, &lValue);
        else
        {
            while (ulNbBits--)
                NET_fn_vWriteBits(po_New, NET_fn_ulReadBits(po_Bits, 1), 1);
            fn_vCount("variable copied, not decoded");
            return;
        }
        break;
    }
    M_CHECK(po_Value->fv_iGetNbBits() == (int)ulNbBits, ulNbBits, 0);
    po_Value->fv_vRead(po_Bits);
    po_Value->fv_vWrite(po_New);
    delete po_Value;
}

/* ---- the messages of a session ---- */

/* what both sides know: it comes from the recording itself */
struct tdstKnown
{
    std::map<unsigned int, tdstServerSlotDescription *> m_oTypes;
    std::map<unsigned int, tdstServerSlotDescription *> m_oLocals;        /* by the client's number */
    std::map<unsigned int, tdstServerSlotDescription *> m_oSlots;         /* by the host's number */
};

static tdstServerSlotDescription *fn_p_stFind(std::map<unsigned int, tdstServerSlotDescription *> &r_oMap, unsigned int ulNumber, const char *szWhat)
{
    if (!r_oMap.count(ulNumber))
    {
        fn_vError(szWhat, ulNumber);
        throw 0;
    }
    return r_oMap[ulNumber];
}

/* one direction of a connection: reads a packet with the game's code and collects the messages, written anew */
class tdConnection : public CReliableLink
{
public:
    tdConnection(tdstKnown *p_stKnown, bool bToServer) : m_p_stKnown(p_stKnown), m_bToServer(bToServer), m_ulNbReliable(0) {}
    virtual void fv_vSendPacket(CBitWriter *po_Bits) { m_oWritten.assign(po_Bits->m_oData.begin(), po_Bits->m_oData.end()); }
    virtual void fv_vSendGuaranteedPacket(CBitWriter *po_Bits) {}
    virtual void fv_vReceiveMessage(unsigned int ulType, CBitReader *po_Bits);
    CBitWriter *fn_po_ToServer(CBitReader *po_Bits, unsigned int ulKind);
    CBitWriter *fn_po_ToClient(CBitReader *po_Bits, unsigned int ulKind);
    CBitWriter *fn_po_Players(CBitReader *po_Bits, unsigned int ulKind);
    void fn_vPerso(CBitReader *po_Bits, tdstServerSlotDescription *p_stType, CBitWriter *po_New);
    void fn_vVariables(CBitReader *po_Bits, tdstServerSlotDescription *p_stType, CBitWriter *po_New);
    tdstKnown    *m_p_stKnown;
    bool          m_bToServer;
    unsigned int  m_ulNbReliable;       /* that still come */
    tdBytes       m_oWritten;
};

/* all variables of an object */
void tdConnection::fn_vVariables(CBitReader *po_Bits, tdstServerSlotDescription *p_stType, CBitWriter *po_New)
{
    for (unsigned int ui = 0; ui + 1 < p_stType->m_oSections.size(); ui++)
        fn_vVariable(po_Bits, p_stType->m_oSections[ui + 1].m_ulFirstBit - p_stType->m_oSections[ui].m_ulFirstBit, po_New);
}

/* what makes an always object: place, generator, variables (CAlwaysSlot) */
void tdConnection::fn_vPerso(CBitReader *po_Bits, tdstServerSlotDescription *p_stType, CBitWriter *po_New)
{
    MAT_tdstTransformation stMatrix;
    unsigned int           ulNbBits;

    NET_fn_poWriteMatrix(po_New, *(NET_fn_poReadMatrix(po_Bits, stMatrix), &stMatrix));
    NET_fn_vWriteBits(po_New, NET_fn_ulReadBits(po_Bits, 1), 1);
    NET_fn_vWriteBits(po_New, NET_fn_ulReadBits(po_Bits, 16), 16);
    ulNbBits = NET_fn_ulReadPieces(po_Bits, 6);
    M_CHECK(ulNbBits == p_stType->m_ulNbBits, ulNbBits, p_stType->m_ulNbBits);
    NET_fn_vWritePieces(po_New, ulNbBits, 6);
    fn_vVariables(po_Bits, p_stType, po_New);
}

static void fn_vCopy(CBitReader *po_Bits, CBitWriter *po_New, unsigned int uiNbBits)
{
    po_New->fn_vWrite(po_Bits->fn_ulRead(uiNbBits), uiNbBits);
}

CBitWriter *tdConnection::fn_po_Players(CBitReader *po_Bits, unsigned int ulKind)
{
    CBitWriter *po_New = new CBitWriter(64);
    unsigned int      ulLength;

    po_New->fn_vWrite(ulKind, 3);
    switch (ulKind)
    {
    case 0:
        break;
    case 2:
        M_CHECK(!m_bToServer, ulKind, 0);
        break;
    case 1:
        {
            CNetGroups oFlags;

            M_CHECK(m_bToServer, ulKind, 0);
            NET_fn_poReadGroups(po_Bits, oFlags);
            NET_fn_poWriteGroups(po_New, oFlags);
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
        ulLength = NET_fn_lReadLong(po_Bits);
        NET_fn_vWriteLong(po_New, ulLength);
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

CBitWriter *tdConnection::fn_po_ToServer(CBitReader *po_Bits, unsigned int ulKind)
{
    CBitWriter    *po_New = new CBitWriter(64);
    tdstServerSlotDescription *p_stType;
    unsigned int         ulNumber, ulLocal, ulNb, ulBit;
    char                 a256_cName[256];

    po_New->fn_vWrite(ulKind, 3);
    switch (ulKind)
    {
    case 0:
        ulNumber = NET_fn_ulReadBits(po_Bits, 8);
        ulNb = NET_fn_ulReadLongPieces(po_Bits, 5);
        p_stType = new tdstServerSlotDescription(ulNumber);
        p_stType->m_ulKind = NET_fn_ulReadBits(po_Bits, 8);
        NET_fn_vWriteBits(po_New, ulNumber, 8);
        NET_fn_vWritePieces(po_New, ulNb, 5);
        NET_fn_vWriteBits(po_New, p_stType->m_ulKind, 8);
        for (ulBit = 0; ulNb--;)
        {
            unsigned int ulNbBits = NET_fn_ulReadLongPieces(po_Bits, 6);
            unsigned int ulFlags = NET_fn_ulReadBits(po_Bits, 8);
            unsigned int ulPriority = NET_fn_ulReadBits(po_Bits, 2);

            p_stType->fn_vAddSection(ulBit, ulFlags, ulPriority);
            ulBit += ulNbBits;
            NET_fn_vWritePieces(po_New, ulNbBits, 6);
            NET_fn_vWriteBits(po_New, ulFlags, 8);
            NET_fn_vWriteBits(po_New, ulPriority, 2);
        }
        p_stType->m_ulNbBits = ulBit;
        p_stType->fn_vAddSection(ulBit, 0, 0);
        m_p_stKnown->m_oTypes[ulNumber] = p_stType;
        break;
    case 1:
    case 2:
        fn_vCopy(po_Bits, po_New, 32);
        ulLocal = NET_fn_ulReadBits(po_Bits, 8);
        ulNumber = NET_fn_ulReadBits(po_Bits, 8);
        NET_fn_vWriteBits(po_New, ulLocal, 8);
        NET_fn_vWriteBits(po_New, ulNumber, 8);
        fn_vCopy(po_Bits, po_New, 8);
        fn_vCopy(po_Bits, po_New, 32);
        p_stType = m_p_stKnown->m_oLocals[ulLocal] = fn_p_stFind(m_p_stKnown->m_oTypes, ulNumber, "object of an unknown type");
        if (ulKind == 1)
        {
            CBitWriter oPerso(512);

            ulNb = NET_fn_ulReadLongPieces(po_Bits, 6);
            fn_vPerso(po_Bits, p_stType, &oPerso);
            M_CHECK(NET_fn_uiGetNbBits(&oPerso) == ulNb, NET_fn_uiGetNbBits(&oPerso), ulNb);
            NET_fn_vWritePieces(po_New, ulNb, 6);
            NET_fn_vAppendBits(po_New, &oPerso);
        }
        else
        {
            NET_fn_uiReadText(po_Bits, a256_cName, sizeof(a256_cName), 8);
            NET_fn_vWriteText(po_New, a256_cName, 8);
        }
        fn_vVariables(po_Bits, p_stType, po_New);
        break;
    case 3:
        ulNumber = NET_fn_ulReadBits(po_Bits, 16);
        ulNb = NET_fn_ulReadBits(po_Bits, 5);
        NET_fn_vWriteBits(po_New, ulNumber, 16);
        NET_fn_vWriteBits(po_New, ulNb, 5);
        p_stType = fn_p_stFind(m_p_stKnown->m_oSlots, ulNumber, "variable of an unknown object");
        M_CHECK(ulNb + 1 < p_stType->m_oSections.size(), ulNb, p_stType->m_oSections.size());
        fn_vVariable(po_Bits, p_stType->m_oSections[ulNb + 1].m_ulFirstBit - p_stType->m_oSections[ulNb].m_ulFirstBit, po_New);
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
CBitWriter *tdConnection::fn_po_ToClient(CBitReader *po_Bits, unsigned int ulKind)
{
    tdstServerSlot oObject;
    unsigned int        ulNumber, ulLocal, ulSection;
    CBitWriter    oBits(512);
    tdBytes             oData;
    CBitWriter   *po_New;

    if (ulKind == 1 || ulKind == 2)
        oObject.m_oTime.m_ulNumber = po_Bits->fn_ulRead(32);
    ulNumber = NET_fn_ulReadBits(po_Bits, 16);
    switch (ulKind)
    {
    case 1:
        {
            unsigned int ulKindOfType = NET_fn_ulReadBits(po_Bits, 8);
            unsigned int ulFactory = NET_fn_ulReadBits(po_Bits, 8);

            oObject.m_p_stDescription = m_p_stKnown->m_oSlots[ulNumber] = fn_p_stFind(m_p_stKnown->m_oTypes, ulKindOfType, "object of an unknown type");
            M_CHECK(ulFactory == oObject.m_p_stDescription->m_ulKind, ulFactory, oObject.m_p_stDescription->m_ulKind);
            oObject.m_ulOwner = NET_fn_ulReadBits(po_Bits, 8);
            fn_vPerso(po_Bits, oObject.m_p_stDescription, &oBits);
            oObject.m_ulNbBits = NET_fn_uiGetNbBits(&oBits);
            oData = fn_oBytes(&oBits);
            oObject.m_p_ucData = oData.data();
            po_New = tdstNewSlotMessage(ulNumber, &oObject).fn_po_Bits();
            break;
        }
    case 2:
        ulLocal = NET_fn_ulReadBits(po_Bits, 8);
        oObject.m_ulOwner = NET_fn_ulReadBits(po_Bits, 8);
        m_p_stKnown->m_oSlots[ulNumber] = fn_p_stFind(m_p_stKnown->m_oLocals, ulLocal, "answer for an unknown object");
        po_New = tdstSlotAcceptedMessage(ulNumber, ulLocal, &oObject).fn_po_Bits();
        break;
    case 3:
    case 4:
        oObject.m_p_stDescription = fn_p_stFind(m_p_stKnown->m_oSlots, ulNumber, "variable of an unknown object");
        ulSection = NET_fn_ulReadBits(po_Bits, 5);
        if (ulKind == 3)
        {
            M_CHECK(ulSection == oObject.m_p_stDescription->m_oSections.size() - 1, ulSection, oObject.m_p_stDescription->m_oSections.size());
            fn_vVariables(po_Bits, oObject.m_p_stDescription, &oBits);
            oData = fn_oBytes(&oBits);
            oObject.m_p_ucVars = oData.data();
            po_New = tdstAllSectionsMessage(ulNumber, &oObject).fn_po_Bits();
            break;
        }
        M_CHECK(ulSection + 1 < oObject.m_p_stDescription->m_oSections.size(), ulSection, oObject.m_p_stDescription->m_oSections.size());
        {
            unsigned int ulFirst = oObject.m_p_stDescription->m_oSections[ulSection].m_ulFirstBit;
            unsigned int ulNbBits = oObject.m_p_stDescription->m_oSections[ulSection + 1].m_ulFirstBit - ulFirst;

            fn_vVariable(po_Bits, ulNbBits, &oBits);
            oData = fn_oBytes(&oBits);

            tdBytes          oVars((oObject.m_p_stDescription->m_ulNbBits + 7) / 8 + 1);
            CBitReader oValue(oData.data(), oData.size());

            oValue.fn_vReadAt(oVars.data(), ulFirst, ulNbBits);
            oObject.m_p_ucVars = oVars.data();
            po_New = tdstSectionMessage(ulNumber, &oObject, ulSection).fn_po_Bits();
            oObject.m_p_ucVars = NULL;
        }
        break;
    case 5:
        po_New = tdstDeleteSlotMessage(ulNumber).fn_po_Bits();
        break;
    case 6:
        po_New = tdstOwnerMessage(ulNumber, NET_fn_ulReadBits(po_Bits, 8)).fn_po_Bits();
        break;
    default:
        fn_vError("unknown message to a client", ulKind);
        throw 0;
    }
    oObject.m_p_ucData = oObject.m_p_ucVars = NULL;     /* not its own */
    return po_New;
}

void tdConnection::fv_vReceiveMessage(unsigned int ulType, CBitReader *po_Bits)
{
    CBitWriter *po_New;
    bool              bReliable = m_ulNbReliable != 0;
    unsigned int      ulKind = 0;

    if (ulType == 1 || ulType == 2)
        ulKind = NET_fn_ulReadBits(po_Bits, 3);
    if (ulType == 1)
        po_New = fn_po_Players(po_Bits, ulKind);
    else if (ulType == 2)
        po_New = m_bToServer ? fn_po_ToServer(po_Bits, ulKind) : fn_po_ToClient(po_Bits, ulKind);
    else if (ulType == 3)
    {
        char a256_cText[256];

        po_New = new CBitWriter(64);
        for (int i = m_bToServer; i < 2; i++)
        {
            NET_fn_uiReadText(po_Bits, a256_cText, sizeof(a256_cText), 8);
            NET_fn_vWriteText(po_New, a256_cText, 8);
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
        fn_vAddMessage(tdstReliableMessage(ulType, po_New));
    }
    else
        fn_vAddMessage(tdstUnreliableMessage(ulType, po_New, 0U, 0));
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
    CBitReader oHead(oData.data(), oData.size());
    CBitReader oBits(oData.data(), oData.size());

    NET_fn_vSkipBits(&oHead, 32);
    oConnection.m_ulLastSend = 0xFFFFFFFF;         /* no packet was sent at this time yet */

    unsigned int ulLastTime = NET_fn_lReadLong(&oHead);
    unsigned int ulReceived = NET_fn_ulReadBits(&oHead, 24);
    unsigned int ulFirst = NET_fn_ulReadBits(&oHead, 24);

    oConnection.m_ulNbReliable = NET_fn_ulReadPieces(&oHead, 6);
    oConnection.m_oNbReceived = ulFirst;             /* all messages before this packet's are there: it reads each one */
    try
    {
        oConnection.fn_vReadPacket(&oBits);
    }
    catch (int)
    {
        return;
    }
    M_CHECK(oConnection.m_ulNbReliable == 0, oConnection.m_ulNbReliable, 0);
    M_CHECK(oConnection.m_oReliable.size() + ulFirst == oConnection.m_oNbReceived, ulFirst, 0);
    if (oConnection.m_oReliable.empty() && oConnection.m_oUnreliable.empty())
    {
        fn_vError("a packet without messages");
        return;
    }
    /* the answer's heads: what it has received, its own first message */
    oConnection.m_ulLastTimeReceived = ulLastTime;
    oConnection.m_oNbReceived = ulReceived;
    oConnection.m_oNbAcknowledged = ulFirst;
    oConnection.fn_vSendMessages();
    fn_vCompare(oData, oConnection.m_oWritten, 4, "another session packet: first byte, size");     /* its time is the clock's */
    fn_vCount(bToServer ? "session packet to server" : "session packet to client");
}

/* what no recording has: packets written here bit by bit, after docs/NETWORK.md, with values by chance */
static void fn_vRandom(CBitWriter *po_Bits, unsigned int ulNbBits)
{
    while (ulNbBits--)
        NET_fn_vWriteBits(po_Bits, fn_ulRandom() & 1, 1);
}

static void fn_vHead(CBitWriter *po_Bits, unsigned int ulNbReliable)
{
    fn_vRandom(po_Bits, 31);                /* times: not 0, which would not be read */
    NET_fn_vWriteBits(po_Bits, 1, 1);
    fn_vRandom(po_Bits, 32 + 24);
    NET_fn_vWriteBits(po_Bits, 7, 24);
    NET_fn_vWritePieces(po_Bits, ulNbReliable, 6);
}

static void fn_vReliable(CBitWriter *po_Bits, unsigned int ulType, CBitWriter *po_Message)
{
    NET_fn_vWritePieces(po_Bits, NET_fn_uiGetNbBits(po_Message) + 4, 8);
    NET_fn_vWriteBits(po_Bits, ulType, 4);
    NET_fn_vAppendBits(po_Bits, po_Message);
}

/* place and generator of an always object */
static void fn_vRandomPerso(CBitWriter *po_Bits, unsigned int ulMatrix, unsigned int ulNbBits)
{
    unsigned int ulPlace = 320;

    if (ulMatrix == MAT_eTransform_Uninitialized || ulMatrix == MAT_eTransform_Identity)
        ulPlace = 0;
    else if (ulMatrix == MAT_eTransform_Translation)
        ulPlace = 48;
    else if (ulMatrix == MAT_eTransform_Rotation)
        ulPlace = 104;
    NET_fn_vWriteBits(po_Bits, ulMatrix, 4);
    fn_vRandom(po_Bits, ulPlace);
    fn_vRandom(po_Bits, 17);
    NET_fn_vWritePieces(po_Bits, ulNbBits, 6);
    fn_vRandom(po_Bits, ulNbBits);
}

static void fn_vTestMessages(void)
{
    static const unsigned char s_a_ucNbBits[] = { 1, 1, 16, 1, 5, 48, 200, 1, 60, 42, 20, 14, 8, 32, 1, 3 };
    const unsigned int         ulNb = sizeof(s_a_ucNbBits);
    unsigned int               ulTotal = 0, ulMatrix, i;
    tdstKnown                  stKnown;

    for (i = 0; i < ulNb; i++)
        ulTotal += s_a_ucNbBits[i];
    for (ulMatrix = 0; ulMatrix < 10; ulMatrix++)
    {
        CBitWriter oServer(2048), oClient(2048), oType(64), oNew(64), oDelete(64), oTake(64), oChat(64), oCreate(64), oAll(64), oGone(64),
            oOwner(64), oChatAll(64), oPerso(512);

        /* to the server: type 9, object with the number 33, delete, take, chat, and a keep-alive that is not reliable */
        NET_fn_vWriteBits(&oType, 0, 3);
        NET_fn_vWriteBits(&oType, 9, 8);
        NET_fn_vWritePieces(&oType, ulNb, 5);
        NET_fn_vWriteBits(&oType, 2, 8);
        for (i = 0; i < ulNb; i++)
        {
            NET_fn_vWritePieces(&oType, s_a_ucNbBits[i], 6);
            fn_vRandom(&oType, 10);
        }
        fn_vRandomPerso(&oPerso, ulMatrix, ulTotal);
        NET_fn_vWriteBits(&oNew, 1, 3);
        fn_vRandom(&oNew, 32);
        NET_fn_vWriteBits(&oNew, 33, 8);
        NET_fn_vWriteBits(&oNew, 9, 8);
        fn_vRandom(&oNew, 8 + 32);
        NET_fn_vWritePieces(&oNew, NET_fn_uiGetNbBits(&oPerso), 6);
        NET_fn_vAppendBits(&oNew, &oPerso);
        fn_vRandom(&oNew, ulTotal);
        NET_fn_vWriteBits(&oDelete, 4, 3);
        fn_vRandom(&oDelete, 16);
        NET_fn_vWriteBits(&oTake, 5, 3);
        fn_vRandom(&oTake, 17);
        NET_fn_vWriteText(&oChat, "Hello", 8);
        fn_vHead(&oServer, 5);
        fn_vReliable(&oServer, 2, &oType);
        fn_vReliable(&oServer, 2, &oNew);
        fn_vReliable(&oServer, 2, &oDelete);
        fn_vReliable(&oServer, 2, &oTake);
        fn_vReliable(&oServer, 3, &oChat);
        NET_fn_vWriteBits(&oServer, 1, 4);
        NET_fn_vWriteBits(&oServer, 0, 3);
        fn_vSessionPacket(fn_oBytes(&oServer), true, &stKnown);

        /* to a client: object 300, all its variables, each alone, delete, owner, chat */
        NET_fn_vWriteBits(&oCreate, 1, 3);
        fn_vRandom(&oCreate, 32);
        NET_fn_vWriteBits(&oCreate, 300, 16);
        NET_fn_vWriteBits(&oCreate, 9, 8);
        NET_fn_vWriteBits(&oCreate, 2, 8);
        fn_vRandom(&oCreate, 8);
        fn_vRandomPerso(&oCreate, ulMatrix, ulTotal);
        NET_fn_vWriteBits(&oAll, 3, 3);
        NET_fn_vWriteBits(&oAll, 300, 16);
        NET_fn_vWriteBits(&oAll, ulNb, 5);
        fn_vRandom(&oAll, ulTotal);
        NET_fn_vWriteBits(&oGone, 5, 3);
        fn_vRandom(&oGone, 16);
        NET_fn_vWriteBits(&oOwner, 6, 3);
        fn_vRandom(&oOwner, 24);
        NET_fn_vWriteText(&oChatAll, "Rayman", 8);
        NET_fn_vWriteText(&oChatAll, "Hello", 8);
        fn_vHead(&oClient, 5);
        fn_vReliable(&oClient, 2, &oCreate);
        fn_vReliable(&oClient, 2, &oAll);
        fn_vReliable(&oClient, 2, &oGone);
        fn_vReliable(&oClient, 2, &oOwner);
        fn_vReliable(&oClient, 3, &oChatAll);
        for (i = 0; i < ulNb; i++)
        {
            NET_fn_vWriteBits(&oClient, 2, 4);
            NET_fn_vWriteBits(&oClient, 4, 3);
            NET_fn_vWriteBits(&oClient, 300, 16);
            NET_fn_vWriteBits(&oClient, i, 5);
            fn_vRandom(&oClient, s_a_ucNbBits[i]);
        }
        fn_vSessionPacket(fn_oBytes(&oClient), false, &stKnown);
    }
}

/* ---- the messages of the library ---- */

static void fn_vMessage(tdBytes oData, bool bUDP, bool bToServer, tdstKnown *p_stKnown)
{
    unsigned int uiSize = NET_fn_iGetHeadSize((char *)oData.data());
    tdBytes      oCopy = oData;
    char        *p_cNew;
    int          iSize;

    if (uiSize != oData.size())
    {
        fn_vError("another size in the head", uiSize, oData.size());
        return;
    }
    if (NET_fn_ucGetHeadKind((char *)oData.data()) == 0)
    {
        clGSMessage *po_Message = NET_fn_poReadGSMessage((char *)oCopy.data());

        if (po_Message == NULL)
        {
            fn_vError("library message not read");
            return;
        }
        fn_vCount("library message %d", po_Message->m_ucType);
        p_cNew = po_Message->fv_p_cWrite(&iSize);
        delete po_Message;
    }
    else
    {
        clGameMessage *po_Message = NET_fn_poReadGameMessage((char *)oCopy.data());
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
        p_cNew = po_Message->fv_p_cWrite(&iSize);
        delete po_Message;
    }
    fn_vCompare(oData, tdBytes(p_cNew, p_cNew + iSize), 0, "another message: first byte, size");
    NET_fn_vFree(p_cNew);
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

    M_CHECK(NET_fn_iGetHeadSize((const char *)r_oData.data()) == (int)r_oData.size(), r_oData.size(), 0);
    oOld.fv_vSet((const char *)r_oData.data() + 3, r_oData.size() - 3);
    if (!oSerialize.fn_bRead(&oOld, &oList) || !oList.fn_bGetList(&oInner, 1) || !oInner.fn_bGetTextCut(a16_cType, 0, sizeof(a16_cType)))
    {
        fn_vError("list message not read");
        return;
    }
    oSerialize.fn_bWrite(&oList, &oNew);
    fn_vCount("list message %d", atoi(a16_cType));
    fn_vCompare(tdBytes(r_oData.begin() + 3, r_oData.end()), tdBytes(oNew.begin(), oNew.end()), 0, "another list message: first byte, size");
}

/* ---- the messages of the online service: into the queue, and what the callback gets ---- */

static int         gs_iCallback;                /* message whose callback was called */
static std::string gs_oArgs;                    /* its arguments, "|" behind each */

static void fn_vArg(unsigned char uc) { gs_oArgs += std::to_string(uc) + "|"; }
static void fn_vArg(unsigned short uw) { gs_oArgs += std::to_string(uw) + "|"; }
static void fn_vArg(int i) { gs_oArgs += std::to_string(i) + "|"; }
static void fn_vArg(char *sz) { gs_oArgs += std::string(sz) + "|"; }

template <int iMessage, class... tdArgs> static void fn_vCallback(tdArgs... Args)
{
    int a_i[] = { 0, (fn_vArg(Args), 0)... };

    (void)a_i;
    gs_iCallback = iMessage;
}

/* value of a field: "i" number, "c" byte, "b" bytes, "sN" text for a place of N letters. As text; into the list if there is one */
static std::string fn_oField(const std::string &r_oKind, int iField, clDataList *po_List)
{
    int  iValue = 1000 + iField;
    char cValue = 1;

    if (r_oKind[0] == 'i')
    {
        if (po_List)
            po_List->fn_vAddBytes(&iValue, sizeof(iValue));
        return std::to_string(iValue);
    }
    if (r_oKind[0] == 'c')
    {
        if (po_List)
            po_List->fn_vAddBytes(&cValue, sizeof(cValue));
        return "1";
    }

    std::string oText(r_oKind[0] == 'b' ? 40 : atoi(r_oKind.c_str() + 1) - 1, (char)('a' + iField));

    if (po_List && r_oKind[0] == 'b')
        po_List->fn_vAddBytes(oText.c_str(), (int)oText.size() + 1);
    else if (po_List)
        po_List->fn_vAddText(oText.c_str());
    return oText;
}

static std::vector<std::string> fn_oWords(const char *sz)
{
    std::vector<std::string> oWords;

    while (*sz)
    {
        size_t uiNb = strcspn(sz, " ");

        oWords.push_back(std::string(sz, uiNb));
        sz += uiNb;
        sz += strspn(sz, " ");
    }
    return oWords;
}

static clOnlineClient *gs_poOnline;

/*
 * ucAnswer: 0, or NET_eGS_GSSUCCESS or NET_eGS_GSFAIL for the answer to iMessage. szFields: what the message holds. szArgs: what the
 * callback gets: a field by its number, "R" the answer, "S" the size of the bytes, "-" not given. Fields from iOptional on may be missing.
 */
static void fn_vOnlineMessage(bool bLogin, int iMessage, unsigned char ucAnswer, const char *szFields, const char *szArgs, int iOptional = 99)
{
    std::vector<std::string> oFields = fn_oWords(szFields);
    std::vector<std::string> oArgs = fn_oWords(szArgs);
    int                      iNb = (int)oFields.size();
    unsigned char            ucMessage = (unsigned char)iMessage;

    /* case 0: whole; then with the end missing from each field on; then with each field of a wrong kind; then with each text too long */
    for (int iCase = 0; iCase <= 3 * iNb; iCase++)
    {
        int         iMissing = iCase > 0 && iCase <= iNb ? iCase - 1 : 99;
        int         iWrong = iCase > iNb ? (iCase - 1) % iNb : 99;
        bool        bGood = iMissing >= iOptional && iWrong >= iOptional;
        clDataList  oData, oAnswer;
        std::string oExpected;

        if (iCase > 2 * iNb && oFields[iWrong][0] != 's')
            continue;

        for (int i = 0; i < iNb && i < iMissing; i++)
        {
            if (iCase > 2 * iNb && i == iWrong)
                oData.fn_vAddText(std::string(atoi(oFields[i].c_str() + 1), 'x').c_str());
            else if (i == iWrong && oFields[i][0] == 's')
                oData.fn_vAddBytes("wrong", 5);
            else if (i == iWrong)
                oData.fn_vAddText("wrong");
            else
                fn_oField(oFields[i], i, &oData);
        }
        for (std::string &r_oArg : oArgs)
        {
            int i = atoi(r_oArg.c_str());

            if (r_oArg == "R")
                oExpected += std::to_string(ucAnswer) + "|";
            else if (r_oArg == "S")
                oExpected += "41|";
            else if (r_oArg == "-")
                oExpected += "-|";
            else if (i == iMissing || i == iWrong)
                oExpected += "|";
            else
                oExpected += fn_oField(oFields[i], i, NULL) + "|";
        }
        oAnswer.fn_vAddBytes(&ucMessage, 1);
        oAnswer.fn_vAddList(&oData);

        CCurMessage *po_Message = ucAnswer ? new CCurMessage(ucAnswer, &oAnswer) : new CCurMessage(ucMessage, &oData);
        CMsgQueue   *po_Queue = bLogin ? gs_poOnline->m_poLoginQueue : &gs_poOnline->m_oSessionQueue;

        gs_iCallback = 0;
        gs_oArgs.clear();
        po_Queue->fn_vAddMessage(po_Message);
        if (bLogin)
            gs_poOnline->fn_bUpdateLogin();
        else
            gs_poOnline->fn_bUpdateSession();
        M_CHECK(po_Queue->m_oMessages.empty(), iMessage, iCase);
        M_CHECK((gs_iCallback == iMessage) == bGood, iMessage, iCase);
        if (bGood)
        {
            /* what is not given is empty or 0 */
            std::string oGot;
            size_t      uiPos = 0;

            for (std::string &r_oArg : oArgs)
            {
                size_t uiEnd = gs_oArgs.find('|', uiPos);

                std::string oArg = gs_oArgs.substr(uiPos, uiEnd - uiPos);

                oGot += (r_oArg == "-" && (oArg == "" || oArg == "0") ? "-" : oArg) + "|";
                uiPos = uiEnd + 1;
            }
            if (oGot != oExpected)
            {
                fn_vError("another callback of an online message", iMessage, iCase);
                printf("  %s\n  %s\n", oGot.c_str(), oExpected.c_str());
            }
        }
        fn_vCount(bGood ? "online message" : "online message refused");
    }
}

static void fn_vAddNumbers(CMsgQueue *po_Queue, unsigned char ucType, int i1, int i2)
{
    clDataList oData;

    oData.fn_vAddBytes(&i1, sizeof(i1));
    if (i2)
        oData.fn_vAddBytes(&i2, sizeof(i2));
    po_Queue->fn_vAddMessage(new CCurMessage(ucType, &oData));
}

/* an arena with a group in it that was joined and one that was only seen: when it goes, both are reported */
static void fn_vTestArena(void)
{
    clOnlineSession *po_Session = gs_poOnline->m_poSession;
    clDataList       oArena, oGroup, oAnswer;
    int              iArena = 5000, iNbIds = 10, iGroup = 5001, iJoined = 5002;
    unsigned char    ucJoin = NET_eGS_JOINSESSION;
    CCurMessage     *po_Message;

    oArena.fn_vAddBytes(&iArena, sizeof(iArena));
    oArena.fn_vAddBytes(&iNbIds, sizeof(iNbIds));
    oArena.fn_vAddText("arena");
    oArena.fn_vAddText("no address");
    gs_poOnline->m_oSessionQueue.fn_vAddMessage(new CCurMessage(NET_eGS_ARENANEW, &oArena));
    M_CHECK(po_Session->fn_bArenaNewEvent(), 0, 0);
    gs_poOnline->m_oSessionQueue.fn_vAddMessage(new CCurMessage(NET_eGS_ARENANEW, &oArena));
    M_CHECK(!po_Session->fn_bArenaNewEvent(), 0, 0);        /* it is known */
    M_CHECK(po_Session->m_poArena->fn_iGetArenaOf(5009) == iArena && po_Session->m_poArena->fn_iGetArenaOf(5010) == 0, 0, 0);
    M_CHECK(po_Session->m_poArena->fn_bAddGroup(iGroup), 0, 0);
    oGroup.fn_vAddBytes(&iJoined, sizeof(iJoined));
    oAnswer.fn_vAddBytes(&ucJoin, 1);
    oAnswer.fn_vAddList(&oGroup);
    gs_poOnline->m_oSessionQueue.fn_vAddMessage(new CCurMessage(NET_eGS_GSSUCCESS, &oAnswer));
    gs_poOnline->fn_bUpdateSession();
    fn_vAddNumbers(&gs_poOnline->m_oSessionQueue, NET_eGS_ARENAREMOVED, iArena, 0);
    M_CHECK(po_Session->fn_bArenaRemovedEvent(), 0, 0);

    /* 44: the arena is gone */
    po_Message = po_Session->fn_poReceive();
    M_CHECK(po_Message && po_Message->m_ucType == NET_eGS_JOINFAILED, po_Message ? po_Message->m_ucType : 0, 0);
    if (po_Message)
    {
        int iId = 0, iError = 0;

        M_CHECK(po_Message->m_poData->fn_bGetBytes(&iId, 4, 0) && po_Message->m_poData->fn_bGetBytes(&iError, 4, 1), 0, 0);
        M_CHECK(iId == iJoined && iError == 44, iId, iError);
    }
    delete po_Message;
    po_Message = po_Session->fn_poReceive();
    M_CHECK(po_Message && po_Message->m_ucType == NET_eGS_DELETEBASICGROUP, po_Message ? po_Message->m_ucType : 0, 0);
    delete po_Message;
    M_CHECK(po_Session->fn_poReceive() == NULL, 0, 0);
    fn_vCount("arena");
}

static void fn_vTestOnline(void)
{
    static CConnection s_oConnection;
    char               a16_cName[16] = "player";

    gs_poOnline = new clOnlineClient;
    gs_poOnline->m_poLogin->fn_bInit(&s_oConnection, gs_poOnline->m_poLoginQueue);
    gs_poOnline->m_poSession->fn_bInit(&s_oConnection, &gs_poOnline->m_oSessionQueue, a16_cName);

    clLoginCB   *po_Login = gs_poOnline->m_poLogin->m_poCallbacks;
    clSessionCB *po_Session = gs_poOnline->m_poSession->m_poCallbacks;

#define M_LOGIN(Name, NAME, ucAnswer, ...) po_Login->m_pf_v##Name = fn_vCallback<NET_eGS_##NAME>; fn_vOnlineMessage(true, NET_eGS_##NAME, ucAnswer, __VA_ARGS__)
#define M_SESSION(Name, NAME, ucAnswer, ...) po_Session->m_pf_v##Name = fn_vCallback<NET_eGS_##NAME>; fn_vOnlineMessage(false, NET_eGS_##NAME, ucAnswer, __VA_ARGS__)
    const unsigned char ucOk = NET_eGS_GSSUCCESS, ucFail = NET_eGS_GSFAIL;

    M_LOGIN(PlayerInfo, PLAYERINFO, ucOk, "s11 s16 s33 s33 s65 s129 s129", "R 1 2 3 4 5 0 6 -");
    M_LOGIN(PlayerInfo, PLAYERINFO, ucFail, "i", "R - - - - - - - 0");
    M_LOGIN(JoinWaitModule, JOINWAITMODULE, ucOk, "s129 i", "R 0 1 -");
    M_LOGIN(JoinWaitModule, JOINWAITMODULE, ucFail, "i", "R - - 0");
    M_LOGIN(Login, LOGIN, ucOk, "", "R -");
    M_LOGIN(Login, LOGIN, ucFail, "i", "R 0");
    M_LOGIN(LoginWaitModule, LOGINWAITMODULE, ucOk, "", "R -");
    M_LOGIN(LoginWaitModule, LOGINWAITMODULE, ucFail, "i", "R 0");
    M_LOGIN(SystemPage, SYSTEMPAGE, 0, "i s1025", "0 1");
    M_LOGIN(NewUserRequest, NEWUSERREQUEST, ucOk, "", "R -");
    M_LOGIN(NewUserRequest, NEWUSERREQUEST, ucFail, "i", "R 0");
    M_LOGIN(ModifyUser, MODIFYUSER, ucOk, "", "R -");
    M_LOGIN(ModifyUser, MODIFYUSER, ucFail, "i", "R 0");

    M_SESSION(BeginGame, BEGINGAME, ucOk, "i", "R - 0");
    M_SESSION(BeginGame, BEGINGAME, ucFail, "i i", "R 0 1");
    M_SESSION(BeginClientHostGame, BEGINCLIENTHOSTGAME, ucOk, "i s33 s33 s129 i", "R - 0 1 2 3 4");
    M_SESSION(BeginClientHostGame, BEGINCLIENTHOSTGAME, ucFail, "i i", "R 0 1 - - - -");
    M_SESSION(CreateSession, CREATESESSION, ucOk, "s33 i", "R - 0 1");
    M_SESSION(CreateSession, CREATESESSION, ucFail, "i s33", "R 0 1 -");
    M_SESSION(DeleteBasicGroup, DELETEBASICGROUP, 0, "i", "0");
    M_SESSION(GroupData, GROUPDATA, 0, "i b", "0 1 S");
    M_SESSION(GroupInfo, GROUPINFO, 0, "s33 i i i i i i s16 i s1024 s33", "0 1 2 3 4 5 6 7 8 9 10");
    M_SESSION(JoinFailed, JOINFAILED, 0, "i i", "0 1");
    M_SESSION(JoinSession, JOINSESSION, ucOk, "i", "R - 0");
    M_SESSION(JoinSession, JOINSESSION, ucFail, "i i", "R 0 1");
    M_SESSION(LoginSession, LOGINSESSION, ucOk, "", "R -");
    M_SESSION(LoginSession, LOGINSESSION, ucFail, "i", "R 0");
    M_SESSION(MasterChanged, MASTERCHANGED, 0, "i s16", "0 1");
    M_SESSION(PlayerKick, PLAYERKICK, 0, "i s129 s33", "0 1 2");
    M_SESSION(NewBasicGroup, NEWBASICGROUP, 0, "s33 i i i i i i s16 i s1024 s33 s1024", "0 1 2 3 4 5 6 7 8 9 10 11");
    M_SESSION(Message183, MESSAGE183, 0, "i i", "0 1");
    M_SESSION(JoinNew, JOINNEW, 0, "s16 i c", "0 1 2");
    M_SESSION(JoinLeave, JOINLEAVE, 0, "s16 i", "0 1");
    M_SESSION(FindGroup, FINDGROUP, 0, "s33 i", "1 0");
    M_SESSION(SessionNew, SESSIONNEW, 0, "s33 i i i i i i s16 i s1024 s33", "0 1 3 4 5 6 7 8 9 10 2");
    M_SESSION(UpdateSessionState, UPDATESESSIONSTATE, 0, "i i", "0 1");
    M_SESSION(SessionRemove, SESSIONREMOVE, 0, "i", "0");
    M_SESSION(Message147, MESSAGE147, ucOk, "i", "R - 0");
    M_SESSION(Message147, MESSAGE147, ucFail, "i i", "R 0 1");
    M_SESSION(StartGame, STARTGAME, 0, "i s129 i s129", "0 1 2 3", 3);
    M_SESSION(UpdatePlayerPing, UPDATEPLAYERPING, 0, "s16 c i", "0 2 1");
    M_SESSION(UpdateGroupPing, UPDATEGROUPPING, 0, "i c", "0 1");
    M_SESSION(UpdateGroupSize, UPDATEGROUPSIZE, 0, "i i", "0 1");
    M_SESSION(SetGroupSzData, SETGROUPSZDATA, ucOk, "i", "R - 0");
    M_SESSION(SetGroupSzData, SETGROUPSZDATA, ucFail, "i i", "R 0 1");
    M_SESSION(GroupSzData, GROUPSZDATA, 0, "i s1025", "0 1");
#undef M_LOGIN
#undef M_SESSION
    /* a group that was not found, with an empty list of arenas to ask */
    clDataList oFind, oNone;
    int        iNone = 0;

    oFind.fn_vAddText("group");
    oFind.fn_vAddBytes(&iNone, sizeof(iNone));
    oFind.fn_vAddList(&oNone);
    gs_oArgs.clear();
    gs_poOnline->m_oSessionQueue.fn_vAddMessage(new CCurMessage(NET_eGS_FINDGROUP, &oFind));
    gs_poOnline->fn_bUpdateSession();
    M_CHECK(gs_oArgs == "0|group|", 0, 0);

    fn_vTestArena();
    delete gs_poOnline;
}

/* "lan host" opens a game for ten seconds, "lan join" finds it, joins it and wants to see all players there (2 unless given):
   tools/lantest.sh */
static int fn_iLan(bool bHost, int lNbPlayers)
{
    char          a256_c[256];
    unsigned int  ulEnd = NET_fn_ulGetTicks() + (bHost ? 10000 : 5000);
    int           lNbGames, lGame, lJoined = 0, lOnline = 0;

    FIL_fn_vInitUserFolder("RaymanM");
    NET_fn_vSetMode(3);
    NET_fn_vSetPlayerName((char *)(bHost ? "Host" : "Client"));
    if (bHost)
    {
        if (!NET_fn_lCreateGame((char *)"Test", (char *)"RaymanM", 4))
            return 1;
    }
    else
        NET_fn_vSearchGames((char *)"RaymanM");
    while (NET_fn_ulGetTicks() < ulEnd)
    {
        NET_fn_vUpdate();
        SDL_Delay(5);
        if (!bHost && !lJoined && NET_fn_ulGetTicks() + 2000 > ulEnd)
        {
            lNbGames = NET_fn_lGetNumberOfGames();
            printf("%d games:", lNbGames);
            for (lGame = 0; lGame < lNbGames; lGame++)
            {
                printf(" %s", NET_fn_lGetGameParameter(lGame, (char *)"IP", a256_c) ? a256_c : "?");
                if (strchr(a256_c, '.') == NULL)        /* that of a server has a code instead of an address */
                    lOnline = lGame;
            }
            lJoined = NET_fn_lJoinGame(lOnline);
            printf(", joined: %d", lJoined);
            if (!lJoined)
                break;
        }
    }
    printf("%s%d players\n", bHost ? "host: " : ", ", NET_fn_lGetNumberOfPlayers());
    fflush(stdout);
    return NET_fn_lGetNumberOfPlayers() == lNbPlayers ? 0 : 1;
}

int main(int argc, char **argv)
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
    if (argc >= 3 && strcmp(argv[1], "lan") == 0)
        _Exit(fn_iLan(strcmp(argv[2], "host") == 0, argc > 3 ? atoi(argv[3]) : 2));
    gs_poSession = new tdSession;

    fn_vTestNumbers();
    fn_vTestSections();
    fn_vTestPing();
    fn_vTestConnectNumbers();
    fn_vTestSameAddress();
    fn_vTestByteOrder();
    fn_vTestFields();
    fn_vTestConfig();
    fn_vTestData();
    fn_vTestMessages();
    fn_vTestOnline();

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
                unsigned int uiSize = NET_fn_iGetHeadSize((char *)r_oStream.data());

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
        printf("%8u %s\n", r_oCount.second, r_oCount.first.c_str());
    printf("%d errors\n", gs_iErrors);
    fflush(stdout);
    /* without the destructors: the game's global objects expect a game that has run */
    _Exit(gs_iErrors > 100 ? 100 : gs_iErrors);
    return 0;
}
