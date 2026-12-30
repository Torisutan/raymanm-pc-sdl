#include "NET/netgame.hpp"

/* 0x004A5BC0 */
clSessionCB::clSessionCB(void)
{
    m_pf_vBeginGame = NULL;
    m_pf_vBeginClientHostGame = NULL;
    m_pf_vCreateSession = NULL;
    m_pf_vDeleteBasicGroup = NULL;
    m_pf_vGroupData = NULL;
    m_pf_vGroupInfo = NULL;
    m_pf_vJoinFailed = NULL;
    m_pf_vJoinSession = NULL;
    m_pf_vLoginSession = NULL;
    m_pf_vMasterChanged = NULL;
    m_pf_vPlayerKick = NULL;
    m_pf_vNewBasicGroup = NULL;
    m_pf_vMessage183 = NULL;
    m_pf_vJoinNew = NULL;
    m_pf_vJoinLeave = NULL;
    m_pf_vFindGroup = NULL;
    m_pf_vSessionNew = NULL;
    m_pf_vUpdateSessionState = NULL;
    m_pf_vSessionRemove = NULL;
    m_pf_vMessage147 = NULL;
    m_pf_vStartGame = NULL;
    m_pf_vUpdatePlayerPing = NULL;
    m_pf_vUpdateGroupPing = NULL;
    m_pf_vUpdateGroupSize = NULL;
    m_pf_vDisconnected = NULL;
    m_pf_vSetGroupSzData = NULL;
    m_pf_vGroupSzData = NULL;
}

/* 0x004A5C60 */
clSessionCB::~clSessionCB()
{
}

/* 0x004A5C70 */
void clSessionCB::fv_vBeginGame(unsigned char ucResult, int iError, int iId)
{
    if (m_pf_vBeginGame)
        m_pf_vBeginGame(ucResult, iError, iId);
}

/* 0x004A5C90 */
void clSessionCB::fv_vBeginClientHostGame(unsigned char ucResult, int iError, int iId, char *szText1, char *szText2, char *szAddress, int iPort)
{
    if (m_pf_vBeginClientHostGame)
        m_pf_vBeginClientHostGame(ucResult, iError, iId, szText1, szText2, szAddress, iPort);
}

/* 0x004A5CB0 */
void clSessionCB::fv_vCreateSession(unsigned char ucResult, int iError, char *szName, int iId)
{
    if (m_pf_vCreateSession)
        m_pf_vCreateSession(ucResult, iError, szName, iId);
}

/* 0x004A5CD0 */
void clSessionCB::fv_vDeleteBasicGroup(int iId)
{
    if (m_pf_vDeleteBasicGroup)
        m_pf_vDeleteBasicGroup(iId);
}

/* 0x004A5CE0 */
void clSessionCB::fv_vGroupData(int iId, char *szData, int iSize)
{
    if (m_pf_vGroupData)
        m_pf_vGroupData(iId, szData, iSize);
}

/* 0x004A5CF0 */
void clSessionCB::fv_vGroupInfo(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame)
{
    if (m_pf_vGroupInfo)
        m_pf_vGroupInfo(szName, iId, iParentId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame);
}

/* 0x004A5D00 */
void clSessionCB::fv_vJoinSession(unsigned char ucResult, int iError, int iId)
{
    if (m_pf_vJoinSession)
        m_pf_vJoinSession(ucResult, iError, iId);
}

/* 0x004A5D20 */
void clSessionCB::fv_vLoginSession(unsigned char ucResult, int iError)
{
    if (m_pf_vLoginSession)
        m_pf_vLoginSession(ucResult, iError);
}

/* 0x004A5D40 */
void clSessionCB::fv_vMasterChanged(int iId, char *szName)
{
    if (m_pf_vMasterChanged)
        m_pf_vMasterChanged(iId, szName);
}

/* 0x004A5D50 */
void clSessionCB::fv_vNewBasicGroup(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, char *szExtraData)
{
    if (m_pf_vNewBasicGroup)
        m_pf_vNewBasicGroup(szName, iId, iParentId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame, szExtraData);
}

/* 0x004A5D60 */
void clSessionCB::fv_vMessage183(int iId, int iValue)
{
    if (m_pf_vMessage183)
        m_pf_vMessage183(iId, iValue);
}

/* 0x004A5D70 */
void clSessionCB::fv_vJoinNew(char *szName, int iId, unsigned char ucFlag)
{
    if (m_pf_vJoinNew)
        m_pf_vJoinNew(szName, iId, ucFlag);
}

/* 0x004A5D90 */
void clSessionCB::fv_vJoinLeave(char *szName, int iId)
{
    if (m_pf_vJoinLeave)
        m_pf_vJoinLeave(szName, iId);
}

/* 0x004A5DA0 */
void clSessionCB::fv_vFindGroup(int iId, char *szName)
{
    if (m_pf_vFindGroup)
        m_pf_vFindGroup(iId, szName);
}

/* 0x004A5DB0 */
void clSessionCB::fv_vSessionNew(char *szName, int iId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, int iParentId)
{
    if (m_pf_vSessionNew)
        m_pf_vSessionNew(szName, iId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame, iParentId);
}

/* 0x004A5DC0 */
void clSessionCB::fv_vUpdateSessionState(int iId, int iState)
{
    if (m_pf_vUpdateSessionState)
        m_pf_vUpdateSessionState(iId, iState);
}

/* 0x004A5DD0 */
void clSessionCB::fv_vSessionRemove(int iId)
{
    if (m_pf_vSessionRemove)
        m_pf_vSessionRemove(iId);
}

/* 0x004A5DE0 */
void clSessionCB::fv_vMessage147(unsigned char ucResult, int iError, int iId)
{
    if (m_pf_vMessage147)
        m_pf_vMessage147(ucResult, iError, iId);
}

/* 0x004A5E00 */
void clSessionCB::fv_vStartGame(int iId, char *szAddress, int iPort, char *szOtherAddress)
{
    if (m_pf_vStartGame)
        m_pf_vStartGame(iId, szAddress, iPort, szOtherAddress);
}

/* 0x004A5E10 */
void clSessionCB::fv_vUpdatePlayerPing(char *szName, int iId, unsigned char ucPing)
{
    if (m_pf_vUpdatePlayerPing)
        m_pf_vUpdatePlayerPing(szName, iId, ucPing);
}

/* 0x004A5E30 */
void clSessionCB::fv_vUpdateGroupPing(int iId, unsigned char ucPing)
{
    if (m_pf_vUpdateGroupPing)
        m_pf_vUpdateGroupPing(iId, ucPing);
}

/* 0x004A5E50 */
void clSessionCB::fv_vUpdateGroupSize(int iId, int iSize)
{
    if (m_pf_vUpdateGroupSize)
        m_pf_vUpdateGroupSize(iId, iSize);
}

/* 0x004A5E60 */
void clSessionCB::fv_vDisconnected(void)
{
    if (m_pf_vDisconnected)
        m_pf_vDisconnected();
}

/* 0x004A5E70 */
void clSessionCB::fv_vSetGroupSzData(unsigned char ucResult, int iError, int iId)
{
    if (m_pf_vSetGroupSzData)
        m_pf_vSetGroupSzData(ucResult, iError, iId);
}

/* 0x004A5E90 */
void clSessionCB::fv_vGroupSzData(int iId, char *szData)
{
    if (m_pf_vGroupSzData)
        m_pf_vGroupSzData(iId, szData);
}

/* 0x004A5EA0 */
void clSessionCB::fn_vSetLoginSession(void (*pf_vCallback)(unsigned char, int))
{
    m_pf_vLoginSession = pf_vCallback;
}

/* 0x004A5EB0 */
void clSessionCB::fn_vSetMasterChanged(void (*pf_vCallback)(int, char *))
{
    m_pf_vMasterChanged = pf_vCallback;
}

/* 0x004A5EC0 */
void clSessionCB::fn_vSetPlayerKick(void (*pf_vCallback)(int, char *, char *))
{
    m_pf_vPlayerKick = pf_vCallback;
}

/* 0x004A5ED0 */
void clSessionCB::fn_vSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    m_pf_vNewBasicGroup = pf_vCallback;
}

/* 0x004A5EE0 */
void clSessionCB::fn_vSetMessage183(void (*pf_vCallback)(int, int))
{
    m_pf_vMessage183 = pf_vCallback;
}

/* 0x004A5EF0 */
void clSessionCB::fn_vSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char))
{
    m_pf_vJoinNew = pf_vCallback;
}

/* 0x004A5F00 */
void clSessionCB::fn_vSetJoinLeave(void (*pf_vCallback)(char *, int))
{
    m_pf_vJoinLeave = pf_vCallback;
}

/* 0x004A5F10 */
void clSessionCB::fn_vSetFindGroup(void (*pf_vCallback)(int, char *))
{
    m_pf_vFindGroup = pf_vCallback;
}

/* 0x004A5F20 */
void clSessionCB::fn_vSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    m_pf_vSessionNew = pf_vCallback;
}

/* 0x004A5F30 */
void clSessionCB::fn_vSetUpdateSessionState(void (*pf_vCallback)(int, int))
{
    m_pf_vUpdateSessionState = pf_vCallback;
}

/* 0x004A5F40 */
void clSessionCB::fn_vSetSessionRemove(void (*pf_vCallback)(int))
{
    m_pf_vSessionRemove = pf_vCallback;
}

/* 0x004A5F50 */
void clSessionCB::fn_vSetMessage147(void (*pf_vCallback)(unsigned char, int, int))
{
    m_pf_vMessage147 = pf_vCallback;
}

/* 0x004A5F60 */
void clSessionCB::fn_vSetStartGame(void (*pf_vCallback)(int, char *, int, char *))
{
    m_pf_vStartGame = pf_vCallback;
}

/* 0x004A5F70 */
void clSessionCB::fn_vSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char))
{
    m_pf_vUpdatePlayerPing = pf_vCallback;
}

/* 0x004A5F80 */
void clSessionCB::fn_vSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char))
{
    m_pf_vUpdateGroupPing = pf_vCallback;
}

/* 0x004A5F90 */
void clSessionCB::fn_vSetUpdateGroupSize(void (*pf_vCallback)(int, int))
{
    m_pf_vUpdateGroupSize = pf_vCallback;
}

/* 0x004A5FA0 */
void clSessionCB::fn_vSetDisconnected(void (*pf_vCallback)(void))
{
    m_pf_vDisconnected = pf_vCallback;
}

/* 0x004A6100 */
void clSessionCB::fv_vJoinFailed(int iId, int iError)
{
    if (m_pf_vJoinFailed)
        m_pf_vJoinFailed(iId, iError);
}

/* 0x004A6150 */
void clSessionCB::fv_vPlayerKick(int iId, char *szText, char *szName)
{
    if (m_pf_vPlayerKick)
        m_pf_vPlayerKick(iId, szText, szName);
}

void clSessionCB::fn_vSetBeginGame(void (*pf_vCallback)(unsigned char, int, int))
{
    m_pf_vBeginGame = pf_vCallback;
}

void clSessionCB::fn_vSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int))
{
    m_pf_vCreateSession = pf_vCallback;
}

void clSessionCB::fn_vSetDeleteBasicGroup(void (*pf_vCallback)(int))
{
    m_pf_vDeleteBasicGroup = pf_vCallback;
}

void clSessionCB::fn_vSetGroupData(void (*pf_vCallback)(int, char *, int))
{
    m_pf_vGroupData = pf_vCallback;
}

void clSessionCB::fn_vSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    m_pf_vGroupInfo = pf_vCallback;
}

void clSessionCB::fn_vSetJoinFailed(void (*pf_vCallback)(int, int))
{
    m_pf_vJoinFailed = pf_vCallback;
}

void clSessionCB::fn_vSetJoinSession(void (*pf_vCallback)(unsigned char, int, int))
{
    m_pf_vJoinSession = pf_vCallback;
}
