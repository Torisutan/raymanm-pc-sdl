/*
 * tests/netfuzz.cpp -- damaged messages for every reader of the network code: packets of a recording (tests/packets) with changed bits,
 * numbers and lengths, cut, joined or by chance. Nothing may crash, read or write outside its memory or take memory without end; the
 * build with the sanitizers (docs/TESTING.md) sees that. Everything stays on 127.0.0.1. Linked with all objects of the game;
 * tools/nettest.py --fuzz runs it. Usage: netfuzz SEED SECONDS [ONLY] < RECORDING; the same seed gives the same messages.
 */
#include <SDL3/SDL_timer.h>
#include "NET/netmatch.hpp"
#include "NET/netserverway.hpp"
#include "NET/netgamelan.hpp"
#include "NET/netgamesocket.hpp"
#include "NET/netgameplayers.hpp"
#include "NET/netgamehost.hpp"
#include <sstream>
#include <stdlib.h>
#include <type_traits>
#include <vector>

extern "C"
{
#include "HMU/HMU_Priv.h"
#include "MMG/ErrMmg.h"
#include "GAM/GameEng.h"
#include "GAM/Actions/StdGame.h"
}
#undef min
#undef max

typedef std::vector<unsigned char> tdBytes;

static std::vector<tdBytes> gs_a2_oSession[2];      /* session packets: to a client, to the server */
static std::vector<tdBytes> gs_oMessages;           /* messages of the library, with their heads */
static std::vector<tdBytes> gs_oLists;              /* messages of the list of games, without the size */

static unsigned long long gs_ullRandom;

static unsigned int fn_uiRandom(void)
{
    gs_ullRandom = gs_ullRandom * 6364136223846793005ull + 1442695040888963407ull;
    return (unsigned int)(gs_ullRandom >> 33);
}

static unsigned int fn_uiRandom(unsigned int uiEnd) { return fn_uiRandom() % uiEnd; }

static const tdBytes &fn_oPick(const std::vector<tdBytes> &r_oAll)
{
    static const tdBytes s_oNone(16);

    return r_oAll.empty() ? s_oNone : r_oAll[fn_uiRandom(r_oAll.size())];
}

/* one message in four stays as it is: the readers get into the states where the others hurt */
static tdBytes fn_oDamage(tdBytes oData, const std::vector<tdBytes> &r_oAll)
{
    static const unsigned char s_a_ucValues[] = { 0, 1, 0x7F, 0x80, 0xFE, 0xFF };

    if (fn_uiRandom(4) == 0)
        return oData;
    for (int i = 1 + fn_uiRandom(4); i > 0; i--)
    {
        size_t uiPos = oData.empty() ? 0 : fn_uiRandom(oData.size());

        switch (oData.empty() ? 5 : fn_uiRandom(8))
        {
        case 0:
        case 1:
            oData[uiPos] ^= 1 << fn_uiRandom(8);
            break;
        case 2:
            oData[uiPos] = s_a_ucValues[fn_uiRandom(sizeof(s_a_ucValues))];
            break;
        case 3:
            for (size_t uiEnd = SDL_min(uiPos + 4, oData.size()); uiPos < uiEnd; uiPos++)
                oData[uiPos] = fn_uiRandom(3) ? 0xFF : fn_uiRandom();
            break;
        case 4:
            oData.resize(uiPos);
            break;
        case 5:
            for (int iNb = fn_uiRandom(40); iNb > 0; iNb--)
                oData.insert(oData.begin() + uiPos, (unsigned char)fn_uiRandom());
            break;
        case 6:
            for (int iNb = 1 + fn_uiRandom(8); iNb > 0 && uiPos < oData.size(); iNb--)
                oData.erase(oData.begin() + uiPos);
            break;
        case 7:
            {
                const tdBytes &r_oOther = fn_oPick(r_oAll);
                size_t         uiFrom = r_oOther.empty() ? 0 : fn_uiRandom(r_oOther.size());

                oData.resize(uiPos);
                oData.insert(oData.end(), r_oOther.begin() + uiFrom, r_oOther.end());
            }
            break;
        }
    }
    return oData;
}

/* a head that the link goes on with: a new time, and the messages begin where it stands */
static void fn_vRepairHead(tdBytes &r_oData, CReliableLink *po_Link)
{
    unsigned int  a4_ul[4] = { po_Link->m_ulLastTimeReceived + 1 + fn_uiRandom(20), fn_uiRandom(), fn_uiRandom(50), po_Link->m_oNbReceived };
    int           iPos = 0;

    if (fn_uiRandom(16) == 0)
        return;
    if (r_oData.size() < 14)
        r_oData.resize(14);
    for (int i = 0; i < 4; i++)
        for (int iShift = i < 2 ? 24 : 16; iShift >= 0; iShift -= 8)
            r_oData[iPos++] = (unsigned char)(a4_ul[i] >> iShift);
}

/* a packet of messages that a race does not send: any channel and kind, numbers that may be right */
static tdBytes fn_oMakeSession(void)
{
    CBitWriter oBits(0x4000);
    int        iNb = 1 + fn_uiRandom(4);

    for (int i = 0; i < 14; i++)
        NET_fn_vWriteBits(&oBits, 0, 8);
    NET_fn_vWritePieces(&oBits, iNb, 6);
    while (iNb-- > 0)
    {
        CBitWriter    oMessage(0x800);
        unsigned int  ulChannel = fn_uiRandom(2) ? 2 : 1 + fn_uiRandom(4);

        NET_fn_vWriteBits(&oMessage, ulChannel, 4);
        NET_fn_vWriteBits(&oMessage, fn_uiRandom(8), 3);
        for (int iField = fn_uiRandom(16); iField > 0; iField--)
        {
            static const int s_a_iNbBits[] = { 1, 4, 5, 6, 8, 8, 16, 16, 16, 24 };
            int              iNbBits = s_a_iNbBits[fn_uiRandom(10)];

            NET_fn_vWriteBits(&oMessage, (fn_uiRandom(4) ? fn_uiRandom(20) : fn_uiRandom()) & ((1u << iNbBits) - 1), iNbBits);
        }

        unsigned int ulNbBits = NET_fn_uiGetNbBits(&oMessage);
        unsigned char *p_ucData = NET_fn_p_ucGetData(&oMessage);

        NET_fn_vWritePieces(&oBits, ulNbBits, 8);
        for (unsigned int ulBit = 0; ulBit < ulNbBits; ulBit++)
            NET_fn_vWriteBits(&oBits, p_ucData[ulBit >> 3] >> (7 - (ulBit & 7)) & 1, 1);
    }

    unsigned char *p_ucData = NET_fn_p_ucGetData(&oBits);

    return tdBytes(p_ucData, p_ucData + NET_fn_uiGetNbBytes(&oBits));
}

/* what comes to one side of a session */
static tdBytes fn_oNextSession(bool bToServer, CReliableLink *po_Link)
{
    tdBytes oData = fn_uiRandom(3) ? fn_oDamage(fn_oPick(gs_a2_oSession[bToServer]), gs_a2_oSession[bToServer]) : fn_oMakeSession();

    fn_vRepairHead(oData, po_Link);
    return oData;
}

class tdWay : public CWay
{
public:
    virtual void fv_vStartConnection(void) {}
    virtual bool fv_bConnect(void) { return true; }
    virtual void fv_vUpdate(void) {}
    virtual void fv_vDisconnect(void) {}
};

/* ---- the server's side of a session ---- */

static void fn_vServer(void)
{
    CServerSession  *po_Session = new CServerSession(new tdWay);
    CSlotServerPort *po_Slots = new CSlotServerPort;
    unsigned int     ulTime = 1000;

    po_Session->fn_vAddServerPort(1, new CControlServerPort);
    po_Session->fn_vAddServerPort(2, po_Slots);
    po_Session->fn_vAddServerPort(3, new CTextServerPort);
    po_Session->fn_vAddServerPort(NET_C_ulMatchPort, new CMatchServerPort(po_Slots));
    for (unsigned int ulPlayer = 1; ulPlayer <= 3; ulPlayer++)
        po_Session->fv_vAddClient(ulPlayer, "Player");
    for (int i = 0; i < 2000; i++)
    {
        unsigned int ulPlayer = 1 + fn_uiRandom(3);

        if (fn_uiRandom(200) == 0)
        {
            po_Session->fv_vRemoveClient(ulPlayer);
            po_Session->fv_vUpdate(ulTime += 200, true);
            po_Session->fv_vRemoveClient(ulPlayer);     /* one that is not there */
            po_Session->fv_vAddClient(ulPlayer, "Again");
        }

        tdBytes    oData = fn_oNextSession(true, (CServerClient *)po_Session->CSession::fv_poGetClient(ulPlayer));
        CBitReader oBits(oData.data(), oData.size());

        po_Session->m_poWay->fn_vReceive(ulPlayer, &oBits);
        if (fn_uiRandom(10) == 0)
            po_Session->fv_vUpdate(ulTime += 200, true);
    }
    delete po_Session;
}

/* ---- the client's side ---- */

class tdSlot : public CPersoSlot
{
public:
    tdSlot(unsigned int ulId) : CPersoSlot(9, ulId, NULL) {}
    virtual bool fv_bDelete(bool bByOwner) { return true; }
};

/* an object with a variable of each kind: the game's scripts would describe them */
static CPersoSlot *fn_poNewSlot(unsigned int ulId)
{
    static MTH3D_tdstVector           s_a4_stVector[4];
    static float                      s_fValue;
    static int                        s_lValue;
    static char                       s_cValue;
    static HIE_tdxHandleToSuperObject s_hPerso;
    static CSharedVarList            *s_poVars;
    CPersoSlot                       *po_Slot = new tdSlot(ulId);

    if (s_poVars == NULL)
    {
        s_poVars = new CSharedVarList(9, 0);
        s_poVars->fn_vAdd(new CBooleanVar(0, 0U, &s_cValue));
        s_poVars->fn_vAdd(new CPersoVar(1, 0U, &s_hPerso));
        s_poVars->fn_vAdd(new CDeadReckoningVar(2, &s_a4_stVector[0], &s_a4_stVector[1], &s_a4_stVector[2]));
        s_poVars->fn_vAdd(new CChangedVar(new CVectorValue(14, 6, 14, 6, 14, 6, &s_a4_stVector[3]), 3, 0U, 0, 0));
        s_poVars->fn_vAdd(new CChangedVar(new CRealValue(14, 6, &s_fValue), 4, 0U, 0, 0));
        s_poVars->fn_vAdd(new CChangedVar(new CIntegerValue(32, &s_lValue), 5, 0U, 0, 0));
    }
    po_Slot->m_poVars = s_poVars;
    return po_Slot;
}

static void fn_vClient(void)
{
    static tdstEngineObject     s_stObject;
    static tdstStandardGame_    s_stGame;
    static HIE_tdstSuperObject  s_stWorld;
    CClientSession             *po_Session = new CClientSession(new tdWay);
    CPersoPort                 *po_Persos = new CPersoPort;
    unsigned int                ulTime = 1000;

    /* the world is the only actor */
    s_stWorld.ulTypeOfLinkedObject = HIE_C_ulActor;
    s_stWorld.hLinkedObject.p_stCharacter = &s_stObject;
    s_stObject.h_StandardGame = &s_stGame;
    s_stGame.h_SuperObject = &s_stWorld;
    gp_stDynamicWorld = &s_stWorld;
    LST2_M_DynamicInitAnchor(&g_stAlways.ALW_h_LstAlwaysModel);

    po_Session->fn_vAddPort(1, new CControlPort(NULL));
    po_Session->fn_vAddPort(2, po_Persos);
    po_Session->fn_vAddPort(3, new CChatPort);
    po_Session->fn_vAddPort(NET_C_ulMatchPort, new CMatchPort);
    po_Session->m_ulClientID = 2;
    po_Session->fv_vAddClient(1, "Other");
    for (int i = 0; i < 2000; i++)
    {
        unsigned int  ulId = fn_uiRandom(20);
        tdBytes       oData = fn_oNextSession(false, po_Session);

        /* the objects of the level, and those the server has not numbered yet */
        if (po_Persos->m_oSlots.find(ulId) == po_Persos->m_oSlots.end())
            po_Persos->fn_vAddSlot(ulId, fn_poNewSlot(ulId));
        if (fn_uiRandom(4) == 0 && po_Persos->m_oWaitingSlots.size() < 20)
        {
            CPersoSlot *po_Slot = fn_poNewSlot(0);

            po_Slot->m_iState = fn_uiRandom(4) ? 0 : 4;
            po_Persos->fn_oAddWaitingSlot(po_Slot);
        }
        s_stGame.otObjectPersonalType = fn_uiRandom(4) ? (int)fn_uiRandom(64) : 0;

        CBitReader oBits(oData.data(), oData.size());

        po_Session->m_poWay->fn_vReceive(0, &oBits);
        if (fn_uiRandom(100) == 0)
            po_Persos->m_bDeaf = false;
        if (fn_uiRandom(10) == 0)
            po_Session->fv_vUpdate(ulTime += 200, true);
    }
    delete po_Session;
}

/* ---- the library's messages and the lists ---- */

static void fn_vGameFound(char *szHost, char *szSessionName, char *szGameName, char *szAddress, unsigned short uwPort, char *szParameters, int, int, int, int)
{
    CLanGame    oGame;
    tdNetString oValue;

    oGame.m_oName = szGameName;
    oGame.m_oAddress = szAddress;
    oGame.m_oHost = szHost;
    oGame.m_oParameters = szParameters;
    oGame.fn_bGetParameter("MapName", oValue);
    oGame.fn_bGetParameter("", oValue);
}

static void fn_vPrint(clMessage *po_Message)
{
    std::ostringstream oText;

    if (po_Message)
        po_Message->fv_vPrintTo(oText);
    delete po_Message;
}

static void fn_vLibrary(void)
{
    clLobbyLan oLan;

    oLan.fn_iSetGameFound(fn_vGameFound);
    oLan.m_uwOnline = 1;
    for (int i = 0; i < 2000; i++)
    {
        tdBytes oData = fn_oDamage(fn_oPick(gs_oMessages), gs_oMessages);
        tdBytes oList = fn_oDamage(fn_oPick(gs_oLists), gs_oLists);
        tdBytes oUDP = oData;
        int     iPeerTime, iOwnTime;

        /* by UDP the size may be anything; by TCP it is what was cut from the stream */
        if (oUDP.size() >= 3 && fn_uiRandom(4))
            NET_fn_vSetHeadSize((char *)oUDP.data(), oUDP.size());
        fn_vPrint(NET_fn_poReadUDPMessage((char *)oUDP.data(), oUDP.size(), &iPeerTime, &iOwnTime));
        if (oData.size() >= 6)
        {
            NET_fn_vSetHeadSize((char *)oData.data(), oData.size());
            if (NET_fn_ucGetHeadKind((char *)oData.data()) == 0)
                fn_vPrint(NET_fn_poReadGSMessage((char *)oData.data()));
            else
                fn_vPrint(NET_fn_poReadGameMessage((char *)oData.data()));
        }

        clDataList oRead, oMessage;
        char       a161_cId[161];
        size_t     uiSize = oList.size() + 3;

        oList.insert(oList.begin(), 3, 0);
        NET_fn_vSetHeadSize((char *)oList.data(), fn_uiRandom(8) ? uiSize : fn_uiRandom(2000));
        if (oLan.fn_bReadList((char *)oList.data(), oList.size(), &oRead) && oRead.fn_bGetTextCut(a161_cId, 0, 160))
        {
            oRead.fn_bGetList(&oMessage, 1);
            oLan.fn_iReadMessage(&oMessage, a161_cId, (char *)"127.0.0.1", 41000);
            oLan.m_oToSend.clear();
        }
    }

    /* lists in lists, as deep as a message can be long */
    for (int iDepth = 1; iDepth < 1000000; iDepth *= 10)
    {
        tdBytes oDeep(3 + iDepth, '[');
        clDataList oRead;

        NET_fn_vSetHeadSize((char *)oDeep.data(), oDeep.size());
        oLan.fn_bReadList((char *)oDeep.data(), oDeep.size(), &oRead);
    }
}

/* ---- the messages of the online service ---- */

/* for the login?, the message, 0 or success or failure for an answer, its fields: s text, i 4 bytes, c 1 byte, b bytes, with the size */
static const struct { bool bLogin; unsigned char ucType, ucAnswer; const char *szFields; } gs_a_stOnline[] =
{
    { true, NET_eGS_PLAYERINFO, NET_eGS_GSSUCCESS, "s11 s16 s33 s33 s65 s129 s129" },
    { true, NET_eGS_PLAYERINFO, NET_eGS_GSFAIL, "i" },
    { true, NET_eGS_JOINWAITMODULE, NET_eGS_GSSUCCESS, "s129 i" },
    { true, NET_eGS_JOINWAITMODULE, NET_eGS_GSFAIL, "i" },
    { true, NET_eGS_LOGIN, NET_eGS_GSSUCCESS, "" },
    { true, NET_eGS_LOGIN, NET_eGS_GSFAIL, "i" },
    { true, NET_eGS_LOGINWAITMODULE, NET_eGS_GSSUCCESS, "" },
    { true, NET_eGS_LOGINWAITMODULE, NET_eGS_GSFAIL, "i" },
    { true, NET_eGS_SYSTEMPAGE, 0, "i s1025" },
    { true, NET_eGS_NEWUSERREQUEST, NET_eGS_GSSUCCESS, "" },
    { true, NET_eGS_NEWUSERREQUEST, NET_eGS_GSFAIL, "i" },
    { true, NET_eGS_MODIFYUSER, NET_eGS_GSSUCCESS, "" },
    { true, NET_eGS_MODIFYUSER, NET_eGS_GSFAIL, "i" },
    { false, NET_eGS_BEGINGAME, NET_eGS_GSSUCCESS, "i" },
    { false, NET_eGS_BEGINGAME, NET_eGS_GSFAIL, "i i" },
    { false, NET_eGS_BEGINCLIENTHOSTGAME, NET_eGS_GSSUCCESS, "i s33 s33 s129 i" },
    { false, NET_eGS_BEGINCLIENTHOSTGAME, NET_eGS_GSFAIL, "i i" },
    { false, NET_eGS_CREATESESSION, NET_eGS_GSSUCCESS, "s33 i" },
    { false, NET_eGS_CREATESESSION, NET_eGS_GSFAIL, "i s33" },
    { false, NET_eGS_DELETEBASICGROUP, 0, "i" },
    { false, NET_eGS_GROUPDATA, 0, "i b" },
    { false, NET_eGS_GROUPINFO, 0, "s33 i i i i i i s16 i s1024 s33" },
    { false, NET_eGS_JOINFAILED, 0, "i i" },
    { false, NET_eGS_JOINSESSION, NET_eGS_GSSUCCESS, "i" },
    { false, NET_eGS_JOINSESSION, NET_eGS_GSFAIL, "i i" },
    { false, NET_eGS_LOGINSESSION, NET_eGS_GSSUCCESS, "" },
    { false, NET_eGS_LOGINSESSION, NET_eGS_GSFAIL, "i" },
    { false, NET_eGS_MASTERCHANGED, 0, "i s16" },
    { false, NET_eGS_PLAYERKICK, 0, "i s129 s33" },
    { false, NET_eGS_NEWBASICGROUP, 0, "s33 i i i i i i s16 i s1024 s33 s1024" },
    { false, NET_eGS_MESSAGE183, 0, "i i" },
    { false, NET_eGS_JOINNEW, 0, "s16 i c" },
    { false, NET_eGS_JOINLEAVE, 0, "s16 i" },
    { false, NET_eGS_FINDGROUP, 0, "s33 i" },
    { false, NET_eGS_SESSIONNEW, 0, "s33 i i i i i i s16 i s1024 s33" },
    { false, NET_eGS_UPDATESESSIONSTATE, 0, "i i" },
    { false, NET_eGS_SESSIONREMOVE, 0, "i" },
    { false, NET_eGS_MESSAGE147, NET_eGS_GSSUCCESS, "i" },
    { false, NET_eGS_MESSAGE147, NET_eGS_GSFAIL, "i i" },
    { false, NET_eGS_STARTGAME, 0, "i s129 i s129" },
    { false, NET_eGS_UPDATEPLAYERPING, 0, "s16 c i" },
    { false, NET_eGS_UPDATEGROUPPING, 0, "i c" },
    { false, NET_eGS_UPDATEGROUPSIZE, 0, "i i" },
    { false, NET_eGS_SETGROUPSZDATA, NET_eGS_GSSUCCESS, "i" },
    { false, NET_eGS_SETGROUPSZDATA, NET_eGS_GSFAIL, "i i" },
    { false, NET_eGS_GROUPSZDATA, 0, "i s1025" }
};

/* a text is read to its end */
template <class T> static void fn_vRead(T xArg)
{
    if constexpr (std::is_convertible<T, const char *>::value)
    {
        static volatile size_t s_uiSize;

        if (xArg)
            s_uiSize = strlen(xArg);
    }
}

template <class... T> static void fn_vCallback(T... xArgs) { (fn_vRead(xArgs), ...); }

/* the only one with bytes in place of a text */
static void fn_vGroupData(int, char *p_cData, int iSize)
{
    fn_vRead(std::string(p_cData, iSize).c_str());
}

/* the fields as they should be, but for some */
static clDataList *fn_poMakeList(const char *szFields)
{
    clDataList *po_List = new clDataList;
    char        a1200_c[1200];

    for (const char *sz = szFields; *sz; sz++)
    {
        char cKind = fn_uiRandom(12) ? *sz : "sicbl"[fn_uiRandom(5)];
        int  iSize = cKind == 'i' ? 4 : cKind == 'c' ? 1 : fn_uiRandom(4) ? fn_uiRandom(40) : fn_uiRandom(sizeof(a1200_c));

        while (sz[1] && sz[1] != 's' && sz[1] != 'i' && sz[1] != 'c' && sz[1] != 'b')
            sz++;
        for (int i = 0; i < iSize; i++)
            a1200_c[i] = (char)(cKind == 's' ? 1 + fn_uiRandom(255) : fn_uiRandom());
        if (cKind == 's')
        {
            a1200_c[SDL_min(iSize, (int)sizeof(a1200_c) - 1)] = 0;
            po_List->fn_vAddText(a1200_c);
        }
        else if (cKind == 'l')
        {
            clDataList oInner;

            oInner.fn_vAddNumber(1);
            po_List->fn_vAddList(&oInner);
        }
        else
            po_List->fn_vAddBytes(a1200_c, fn_uiRandom(30) ? iSize : iSize / 2);
        if (fn_uiRandom(40) == 0)
            break;
    }
    return po_List;
}

static void fn_vOnline(void)
{
    static CConnection s_oConnection;
    clOnlineClient    *po_Online = new clOnlineClient;
    char               a16_cName[16] = "player";

    po_Online->m_poLogin->fn_bInit(&s_oConnection, po_Online->m_poLoginQueue);
    po_Online->m_poSession->fn_bInit(&s_oConnection, &po_Online->m_oSessionQueue, a16_cName);

    clLoginCB   *po_Login = po_Online->m_poLogin->m_poCallbacks;
    clSessionCB *po_Session = po_Online->m_poSession->m_poCallbacks;

    po_Login->m_pf_vPlayerInfo = fn_vCallback;
    po_Login->m_pf_vJoinWaitModule = fn_vCallback;
    po_Login->m_pf_vLogin = fn_vCallback;
    po_Login->m_pf_vLoginWaitModule = fn_vCallback;
    po_Login->m_pf_vSystemPage = fn_vCallback;
    po_Login->m_pf_vNewUserRequest = fn_vCallback;
    po_Login->m_pf_vModifyUser = fn_vCallback;
    po_Session->m_pf_vBeginGame = fn_vCallback;
    po_Session->m_pf_vBeginClientHostGame = fn_vCallback;
    po_Session->m_pf_vCreateSession = fn_vCallback;
    po_Session->m_pf_vDeleteBasicGroup = fn_vCallback;
    po_Session->m_pf_vGroupData = fn_vGroupData;
    po_Session->m_pf_vGroupInfo = fn_vCallback;
    po_Session->m_pf_vJoinFailed = fn_vCallback;
    po_Session->m_pf_vJoinSession = fn_vCallback;
    po_Session->m_pf_vLoginSession = fn_vCallback;
    po_Session->m_pf_vMasterChanged = fn_vCallback;
    po_Session->m_pf_vPlayerKick = fn_vCallback;
    po_Session->m_pf_vNewBasicGroup = fn_vCallback;
    po_Session->m_pf_vMessage183 = fn_vCallback;
    po_Session->m_pf_vJoinNew = fn_vCallback;
    po_Session->m_pf_vJoinLeave = fn_vCallback;
    po_Session->m_pf_vFindGroup = fn_vCallback;
    po_Session->m_pf_vSessionNew = fn_vCallback;
    po_Session->m_pf_vUpdateSessionState = fn_vCallback;
    po_Session->m_pf_vSessionRemove = fn_vCallback;
    po_Session->m_pf_vMessage147 = fn_vCallback;
    po_Session->m_pf_vStartGame = fn_vCallback;
    po_Session->m_pf_vUpdatePlayerPing = fn_vCallback;
    po_Session->m_pf_vUpdateGroupPing = fn_vCallback;
    po_Session->m_pf_vUpdateGroupSize = fn_vCallback;
    po_Session->m_pf_vSetGroupSzData = fn_vCallback;
    po_Session->m_pf_vGroupSzData = fn_vCallback;
    for (int i = 0; i < 500; i++)
    {
        const auto   &r_stMessage = gs_a_stOnline[fn_uiRandom(SDL_arraysize(gs_a_stOnline))];
        unsigned char ucType = r_stMessage.ucType;
        clDataList   *po_List = fn_poMakeList(r_stMessage.szFields);
        clDataList    oAnswer;

        if (r_stMessage.ucAnswer)
        {
            if (fn_uiRandom(30))
                oAnswer.fn_vAddBytes(&ucType, 1);
            oAnswer.fn_vAddList(po_List);
            ucType = r_stMessage.ucAnswer;
        }

        CCurMessage *po_Message = new CCurMessage(ucType, r_stMessage.ucAnswer ? &oAnswer : po_List);

        delete po_List;
        if (r_stMessage.bLogin)
        {
            po_Online->m_poLoginQueue->fn_vAddMessage(po_Message);
            po_Online->fn_bUpdateLogin();
        }
        else
        {
            po_Online->m_oSessionQueue.fn_vAddMessage(po_Message);
            po_Online->fn_bUpdateSession();
        }
    }
    delete po_Online;
}

/* ---- a whole host, whom another computer sends anything by TCP and UDP ---- */

static tdBytes fn_oGameMessage(unsigned char ucType, const tdBytes &r_oData)
{
    clGameMessage oMessage(0, ucType, fn_uiRandom(2) ? 0x20 : 0, (const char *)r_oData.data(), r_oData.size());
    int           iSize;
    char         *p_cData = oMessage.fv_p_cWrite(&iSize);
    tdBytes       oNew(p_cData, p_cData + iSize);

    NET_fn_vFree(p_cData);
    return oNew;
}

static void fn_vSend(clTCPClient *po_TCP, const tdBytes &r_oData)
{
    if (!r_oData.empty())
        po_TCP->fn_bSend((const char *)r_oData.data(), r_oData.size());
}

static void fn_vHost(void)
{
    CHostSession    *po_Host = new CHostSession(new CServerWay("RaymanM", "Session", 0, "127.0.0.1", 0, "Host", false, 0));
    CSlotServerPort *po_Slots = new CSlotServerPort;
    int              iPort = ((CServerWay *)po_Host->m_poWay)->m_iPort;
    int              iNbUpdates = 0;

    po_Host->fn_vAddPorts(1, new CControlServerPort, new CControlPort(NULL));
    po_Host->fn_vAddPorts(2, po_Slots, new CPersoPort);
    po_Host->fn_vAddPorts(3, new CTextServerPort, new CChatPort);
    po_Host->fn_vAddPorts(NET_C_ulMatchPort, new CMatchServerPort(po_Slots), new CMatchPort);
    for (int i = 0; i < 10; i++)
        po_Host->fv_iConnect();
    for (int iGuest = 0; iGuest < 10; iGuest++)
    {
        clTCPClient oTCP;
        clUDPSocket oUDP;
        tdBytes     oHello = { NET_eEvent_Hello, 0 };
        tdBytes     oRegister(18);
        bool        bAdmin = fn_uiRandom(4) == 0;

        oRegister[0] = NET_eEvent_Register;
        memcpy(&oRegister[1], bAdmin ? "ADMIN" : "Guest", 5);
        if (!oTCP.fn_bConnect("127.0.0.1", iPort) || !oUDP.fn_bConnect("127.0.0.1", iPort + 1))
        {
            printf("no connection to the host\n");
            exit(1);
        }
        for (int i = fn_uiRandom(3); i >= 0; i--)       /* some register twice, some later */
        {
            fn_vSend(&oTCP, fn_oGameMessage(NET_eSendTo_Server, oHello));
            fn_vSend(&oTCP, fn_oGameMessage(NET_eSendTo_Server, oRegister));
        }
        for (int i = 0; i < 40; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                tdBytes oData;

                if (fn_uiRandom(3))
                {
                    CSession *po_Server = po_Host;

                    oData = fn_uiRandom(3) ? fn_oDamage(fn_oPick(gs_a2_oSession[1]), gs_a2_oSession[1]) : fn_oMakeSession();
                    if (!po_Server->m_oClients.empty())
                    {
                        CNetMap<unsigned int, CClient *>::iterator oIt = po_Server->m_oClients.begin();

                        if ((*oIt).first != 255)
                            fn_vRepairHead(oData, (CServerClient *)(*oIt).second);
                    }
                    oData.insert(oData.begin(), 1);
                    if (fn_uiRandom(2))
                    {
                        oData.insert(oData.begin(), 8, 0);
                        oData = fn_oGameMessage(NET_eSendTo_Server, oData);
                        oUDP.fn_bSend((char *)oData.data(), SDL_min(oData.size(), (size_t)1024), 0, 0);
                    }
                    else
                        fn_vSend(&oTCP, fn_oGameMessage(NET_eSendTo_Server, oData));
                }
                else if (fn_uiRandom(4))
                {
                    /* the module's own messages: any receiver, any event, a few bytes */
                    for (int iNb = 1 + fn_uiRandom(6); iNb > 0; iNb--)
                        oData.push_back((unsigned char)(fn_uiRandom(3) ? 230 + fn_uiRandom(26) : fn_uiRandom(4)));
                    fn_vSend(&oTCP, fn_oGameMessage(1 + fn_uiRandom(5), oData));
                }
                else
                {
                    oData = fn_oDamage(fn_oPick(gs_oMessages), gs_oMessages);
                    if (oData.size() >= 3 && fn_uiRandom(16))       /* a wrong size ends the connection */
                        NET_fn_vSetHeadSize((char *)oData.data(), oData.size());
                    if (oData.size() && fn_uiRandom(2))
                        oUDP.fn_bSend((char *)oData.data(), SDL_min(oData.size(), (size_t)1024), 0, 0);
                    else
                        fn_vSend(&oTCP, oData);
                }
            }
            po_Host->fv_vUpdate(NET_fn_ulGetTicks(), true);
            oTCP.fn_bReceive();
            oTCP.m_oReceived.fn_bEmpty();
        }
    }
    delete po_Host;
}

/* ---- a client, whom the host sends anything ---- */

static void fn_vGuest(void)
{
    clTCPServer    oServer;
    unsigned short uwPort = 42500;

    NET_fn_bLibraryInit((char *)"127.0.0.1");
    while (!oServer.fn_bListen(uwPort))
    {
        if (++uwPort == 0)
            exit(1);
    }
    for (int iTime = 0; iTime < 20; iTime++)
    {
        CGameClient  oClient;
        clTCPClient *po_Way = NULL;

        oClient.fn_iSetConnected(fn_vCallback);
        oClient.fn_iSetNewPlayer(fn_vCallback);
        oClient.fn_iSetPlayerLeft(fn_vCallback);
        strcpy(oClient.m_a17_cName, "Guest");
        oClient.fn_iConnect("127.0.0.1", uwPort);
        for (int i = 0; i < 100 && po_Way == NULL; i++)
            po_Way = oServer.fn_poAccept();
        if (po_Way == NULL)
        {
            printf("no connection to the client\n");
            exit(1);
        }
        for (int i = 0; i < 50; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                tdBytes oData;

                if (fn_uiRandom(2))
                {
                    for (int iNb = 1 + fn_uiRandom(20); iNb > 0; iNb--)
                        oData.push_back((unsigned char)(oData.empty() ? 230 + fn_uiRandom(26) : fn_uiRandom()));
                    oData = fn_oGameMessage(fn_uiRandom(6), oData);
                }
                else
                {
                    oData = fn_oDamage(fn_oPick(gs_oMessages), gs_oMessages);
                    if (oData.size() >= 3 && fn_uiRandom(100))
                        NET_fn_vSetHeadSize((char *)oData.data(), oData.size());
                }
                fn_vSend(po_Way, oData);
            }
            oClient.fn_iUpdate();
        }
        delete po_Way;
    }
    NET_fn_bLibraryClose();
}

/* ---- */

static void fn_vAddMessage(const tdBytes &r_oData, bool bUDP, bool bToServer)
{
    tdBytes        oCopy = r_oData;
    clGameMessage *po_Message;
    int            iTimes = bUDP ? 8 : 0;

    if (oCopy.size() < 6 || NET_fn_iGetHeadSize((char *)oCopy.data()) != (int)oCopy.size())
        return;
    gs_oMessages.push_back(r_oData);
    if (NET_fn_ucGetHeadKind((char *)oCopy.data()) != 1)
        return;
    po_Message = NET_fn_poReadGameMessage((char *)oCopy.data());
    if (po_Message && po_Message->m_iSize > iTimes + 1 && po_Message->m_p_ucData[iTimes] == 1)
        gs_a2_oSession[bToServer].push_back(tdBytes(po_Message->m_p_ucData + iTimes + 1, po_Message->m_p_ucData + po_Message->m_iSize));
    delete po_Message;
}

static void fn_vReadRecording(void)
{
    static char              s_szLine[0x10000];
    std::vector<std::string> oLines;
    tdBytes                  a2_oStream[2];
    bool                     bClient = false;

    while (fgets(s_szLine, sizeof(s_szLine), stdin))
        oLines.push_back(s_szLine);
    for (std::string &r_oLine : oLines)         /* only a client connects */
        bClient |= r_oLine.find(" connect ") != std::string::npos;
    for (std::string &r_oLine : oLines)
    {
        char         a16_cWhat[16], a64_cAddress[64];
        int          iHex = 0;
        unsigned int uiByte;
        tdBytes      oData;

        if (sscanf(r_oLine.c_str(), "%*u %15s %63s %n", a16_cWhat, a64_cAddress, &iHex) != 2 || !iHex || r_oLine.compare(iHex, 5, "error") == 0)
            continue;
        for (const char *sz = r_oLine.c_str() + iHex; isxdigit((unsigned char)sz[0]) && isxdigit((unsigned char)sz[1]); sz += 2)
        {
            sscanf(sz, "%2x", &uiByte);
            oData.push_back((unsigned char)uiByte);
        }

        bool bSent = a16_cWhat[0] == 's';

        if (strchr(a64_cAddress, ':') == NULL)
        {
            tdBytes &r_oStream = a2_oStream[bSent];
            size_t   uiSize;

            r_oStream.insert(r_oStream.end(), oData.begin(), oData.end());
            while (r_oStream.size() >= 6 && (uiSize = NET_fn_iGetHeadSize((char *)r_oStream.data())) >= 6 && uiSize <= r_oStream.size())
            {
                fn_vAddMessage(tdBytes(r_oStream.begin(), r_oStream.begin() + uiSize), false, bSent == bClient);
                r_oStream.erase(r_oStream.begin(), r_oStream.begin() + uiSize);
            }
        }
        else if (oData.size() > 5 && oData[3] == 's' && isdigit(oData[4]))
            gs_oLists.push_back(tdBytes(oData.begin() + 3, oData.end()));
        else
            fn_vAddMessage(oData, true, bSent == bClient);
    }
}

int main(int argc, char **argv)
{
    static const struct { const char *szName; void (*pfn)(void); } s_a_stParts[] =
    {
        { "server", fn_vServer }, { "client", fn_vClient }, { "library", fn_vLibrary }, { "online", fn_vOnline }, { "host", fn_vHost },
        { "guest", fn_vGuest }
    };
    const int     iNbParts = sizeof(s_a_stParts) / sizeof(s_a_stParts[0]);
    unsigned int  a_ulTimes[iNbParts] = { 0 };
    Uint64        ullEnd;

    if (argc < 3)
        return 1;
    gs_ullRandom = strtoul(argv[1], NULL, 10);
    g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    HMU_fn_vFirstInit();
    HMU_fn_vInitTempFixMemory(15000000);
    fn_vReadRecording();
    if (!NET_fn_bStartSockets())
        return 1;
    ullEnd = SDL_GetTicks() + strtoul(argv[2], NULL, 10) * 1000;
    do
    {
        for (int i = 0; i < iNbParts; i++)
        {
            if (argc > 3 && strcmp(argv[3], s_a_stParts[i].szName) != 0)
                continue;
            fprintf(stderr, "%s %u\n", s_a_stParts[i].szName, a_ulTimes[i]);        /* the last line names the part that crashed */
            s_a_stParts[i].pfn();
            a_ulTimes[i]++;
        }
    } while (SDL_GetTicks() < ullEnd);
    for (int i = 0; i < iNbParts; i++)
        printf("%8u rounds: %s\n", a_ulTimes[i], s_a_stParts[i].szName);
    printf("0 errors\n");
    fflush(stdout);
    /* without the destructors: the game's global objects expect a game that has run */
    _Exit(0);
}
