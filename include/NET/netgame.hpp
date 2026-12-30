#ifndef NET_NETGAME_HPP
#define NET_NETGAME_HPP

#include "NET/netgamestl.hpp"
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_thread.h>
#include "NET/Specif/Socket.h"
#include <stdio.h>
#include "NET/netgameapi.hpp"

class clSessionCallbacks
{
public:
    virtual void fv_vBeginGame(unsigned char ucResult, int iError, int iId) = 0;
    virtual void fv_vBeginClientHostGame(unsigned char ucResult, int iError, int iId, char *szText1, char *szText2, char *szAddress, int iPort) = 0;
    virtual void fv_vCreateSession(unsigned char ucResult, int iError, char *szName, int iId) = 0;
    virtual void fv_vDeleteBasicGroup(int iId) = 0;
    virtual void fv_vGroupData(int iId, char *szData, int iSize) = 0;
    virtual void fv_vGroupInfo(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame) = 0;
    virtual void fv_vJoinFailed(int iId, int iError) = 0;
    virtual void fv_vJoinSession(unsigned char ucResult, int iError, int iId) = 0;
    virtual void fv_vLoginSession(unsigned char ucResult, int iError) = 0;
    virtual void fv_vMasterChanged(int iId, char *szName) = 0;
    virtual void fv_vPlayerKick(int iId, char *szText, char *szName) = 0;
    virtual void fv_vNewBasicGroup(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, char *szExtraData) = 0;
    virtual void fv_vMessage183(int iId, int iValue) = 0;
    virtual void fv_vJoinNew(char *szName, int iId, unsigned char ucFlag) = 0;
    virtual void fv_vJoinLeave(char *szName, int iId) = 0;
    virtual void fv_vFindGroup(int iId, char *szName) = 0;
    virtual void fv_vSessionNew(char *szName, int iId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, int iParentId) = 0;
    virtual void fv_vUpdateSessionState(int iId, int iState) = 0;
    virtual void fv_vSessionRemove(int iId) = 0;
    virtual void fv_vMessage147(unsigned char ucResult, int iError, int iId) = 0;
    virtual void fv_vStartGame(int iId, char *szAddress, int iPort, char *szOtherAddress) = 0;
    virtual void fv_vUpdatePlayerPing(char *szName, int iId, unsigned char ucPing) = 0;
    virtual void fv_vUpdateGroupPing(int iId, unsigned char ucPing) = 0;
    virtual void fv_vUpdateGroupSize(int iId, int iSize) = 0;
    virtual void fv_vDisconnected(void) = 0;
    virtual void fv_vSetGroupSzData(unsigned char ucResult, int iError, int iId) = 0;
    virtual void fv_vGroupSzData(int iId, char *szData) = 0;
};

class clSessionCB : public virtual ExtAlloc::OverrideAllocOperators, public clSessionCallbacks
{
public:
    clSessionCB(void);
    virtual void fv_vBeginGame(unsigned char ucResult, int iError, int iId);
    virtual void fv_vBeginClientHostGame(unsigned char ucResult, int iError, int iId, char *szText1, char *szText2, char *szAddress, int iPort);
    virtual void fv_vCreateSession(unsigned char ucResult, int iError, char *szName, int iId);
    virtual void fv_vDeleteBasicGroup(int iId);
    virtual void fv_vGroupData(int iId, char *szData, int iSize);
    virtual void fv_vGroupInfo(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame);
    virtual void fv_vJoinFailed(int iId, int iError);
    virtual void fv_vJoinSession(unsigned char ucResult, int iError, int iId);
    virtual void fv_vLoginSession(unsigned char ucResult, int iError);
    virtual void fv_vMasterChanged(int iId, char *szName);
    virtual void fv_vPlayerKick(int iId, char *szText, char *szName);
    virtual void fv_vNewBasicGroup(char *szName, int iId, int iParentId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, char *szExtraData);
    virtual void fv_vMessage183(int iId, int iValue);
    virtual void fv_vJoinNew(char *szName, int iId, unsigned char ucFlag);
    virtual void fv_vJoinLeave(char *szName, int iId);
    virtual void fv_vFindGroup(int iId, char *szName);
    virtual void fv_vSessionNew(char *szName, int iId, int iValue3, int iValue4, int iValue5, int iValue6, char *szMaster, int iValue8, char *szData, char *szGame, int iParentId);
    virtual void fv_vUpdateSessionState(int iId, int iState);
    virtual void fv_vSessionRemove(int iId);
    virtual void fv_vMessage147(unsigned char ucResult, int iError, int iId);
    virtual void fv_vStartGame(int iId, char *szAddress, int iPort, char *szOtherAddress);
    virtual void fv_vUpdatePlayerPing(char *szName, int iId, unsigned char ucPing);
    virtual void fv_vUpdateGroupPing(int iId, unsigned char ucPing);
    virtual void fv_vUpdateGroupSize(int iId, int iSize);
    virtual void fv_vDisconnected(void);
    virtual void fv_vSetGroupSzData(unsigned char ucResult, int iError, int iId);
    virtual void fv_vGroupSzData(int iId, char *szData);
    virtual ~clSessionCB();
    void fn_vSetBeginGame(void (*pf_vCallback)(unsigned char, int, int));
    void FUN_004A6370(void (*pf_vCallback)(unsigned char, int, int, char *, char *, char *, int));
    void fn_vSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int));
    void fn_vSetDeleteBasicGroup(void (*pf_vCallback)(int));
    void fn_vSetGroupData(void (*pf_vCallback)(int, char *, int));
    void fn_vSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    void fn_vSetJoinFailed(void (*pf_vCallback)(int, int));
    void fn_vSetJoinSession(void (*pf_vCallback)(unsigned char, int, int));
    void fn_vSetLoginSession(void (*pf_vCallback)(unsigned char, int));
    void fn_vSetMasterChanged(void (*pf_vCallback)(int, char *));
    void fn_vSetPlayerKick(void (*pf_vCallback)(int, char *, char *));
    void fn_vSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    void fn_vSetMessage183(void (*pf_vCallback)(int, int));
    void fn_vSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char));
    void fn_vSetJoinLeave(void (*pf_vCallback)(char *, int));
    void fn_vSetFindGroup(void (*pf_vCallback)(int, char *));
    void fn_vSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    void fn_vSetUpdateSessionState(void (*pf_vCallback)(int, int));
    void fn_vSetSessionRemove(void (*pf_vCallback)(int));
    void fn_vSetMessage147(void (*pf_vCallback)(unsigned char, int, int));
    void fn_vSetStartGame(void (*pf_vCallback)(int, char *, int, char *));
    void fn_vSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char));
    void fn_vSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char));
    void fn_vSetUpdateGroupSize(void (*pf_vCallback)(int, int));
    void fn_vSetDisconnected(void (*pf_vCallback)(void));

    void (*m_pf_vBeginGame)(unsigned char, int, int);
    void (*m_pf_vBeginClientHostGame)(unsigned char, int, int, char *, char *, char *, int);
    void (*m_pf_vCreateSession)(unsigned char, int, char *, int);
    void (*m_pf_vDeleteBasicGroup)(int);
    void (*m_pf_vGroupData)(int, char *, int);
    void (*m_pf_vGroupInfo)(char *, int, int, int, int, int, int, char *, int, char *, char *);
    void (*m_pf_vJoinFailed)(int, int);
    void (*m_pf_vJoinSession)(unsigned char, int, int);
    void (*m_pf_vLoginSession)(unsigned char, int);
    void (*m_pf_vMasterChanged)(int, char *);
    void (*m_pf_vPlayerKick)(int, char *, char *);
    void (*m_pf_vNewBasicGroup)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *);
    void (*m_pf_vMessage183)(int, int);
    void (*m_pf_vJoinNew)(char *, int, unsigned char);
    void (*m_pf_vJoinLeave)(char *, int);
    void (*m_pf_vFindGroup)(int, char *);
    void (*m_pf_vSessionNew)(char *, int, int, int, int, int, char *, int, char *, char *, int);
    void (*m_pf_vUpdateSessionState)(int, int);
    void (*m_pf_vSessionRemove)(int);
    void (*m_pf_vMessage147)(unsigned char, int, int);
    void (*m_pf_vStartGame)(int, char *, int, char *);
    void (*m_pf_vUpdatePlayerPing)(char *, int, unsigned char);
    void (*m_pf_vUpdateGroupPing)(int, unsigned char);
    void (*m_pf_vUpdateGroupSize)(int, int);
    void (*m_pf_vDisconnected)(void);
    void (*m_pf_vSetGroupSzData)(unsigned char, int, int);
    void (*m_pf_vGroupSzData)(int, char *);
};

class clFriendsCallbacks
{
public:
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown4(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown5(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8, int iUnknown9, int iUnknown10, int iUnknown11, int iUnknown12, int iUnknown13) = 0;
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown7(int iUnknown0) = 0;
    virtual void fv_vUnknown8(int iUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown9(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown10(int iUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown11(unsigned char ucUnknown0, int iUnknown1, int iUnknown2) = 0;
    virtual void fv_vUnknown12(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown13(unsigned char ucUnknown0, int iUnknown1) = 0;
    virtual void fv_vUnknown14(int iUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4) = 0;
    virtual void fv_vUnknown15(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3) = 0;
    virtual void fv_vUnknown16(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4) = 0;
};

class clFriendsCB : public virtual ExtAlloc::OverrideAllocOperators, public clFriendsCallbacks
{
public:
    clFriendsCB(void);
    virtual void fv_vUnknown0(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown1(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown2(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown3(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown4(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown5(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5, int iUnknown6, int iUnknown7, int iUnknown8, int iUnknown9, int iUnknown10, int iUnknown11, int iUnknown12, int iUnknown13);
    virtual void fv_vUnknown6(int iUnknown0, int iUnknown1);
    virtual void fv_vUnknown7(int iUnknown0);
    virtual void fv_vUnknown8(int iUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown9(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown10(int iUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown11(unsigned char ucUnknown0, int iUnknown1, int iUnknown2);
    virtual void fv_vUnknown12(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown13(unsigned char ucUnknown0, int iUnknown1);
    virtual void fv_vUnknown14(int iUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4);
    virtual void fv_vUnknown15(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3);
    virtual void fv_vUnknown16(unsigned char ucUnknown0, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4);
    virtual ~clFriendsCB();

    void (*m_pf_vUnknown0)(unsigned char, int);
    void (*m_pf_vUnknown1)(unsigned char, int, int);
    void (*m_pf_vUnknown2)(unsigned char, int, int);
    void (*m_pf_vUnknown3)(unsigned char, int, int);
    void (*m_pf_vUnknown4)(unsigned char, int, int);
    void (*m_pf_vUnknown5)(unsigned char, int, int, int, int, int, int, int, int, int, int, int, int, int);
    void (*m_pf_vUnknown6)(int, int);
    void (*m_pf_vUnknown7)(int);
    void (*m_pf_vUnknown8)(int, int, int);
    void (*m_pf_vUnknown9)(unsigned char, int, int);
    void (*m_pf_vUnknown10)(int, int, int);
    void (*m_pf_vUnknown11)(unsigned char, int, int);
    void (*m_pf_vUnknown12)(unsigned char, int);
    void (*m_pf_vUnknown13)(unsigned char, int);
    void (*m_pf_vUnknown14)(int, int, int, int, int);
    void (*m_pf_vUnknown15)(unsigned char, int, int, int);
    void (*m_pf_vUnknown16)(unsigned char, int, int, int, int);
};

class clLoginCallbacks
{
public:
    virtual void fv_vPlayerInfo(unsigned char ucResult, char *szName, char *szText2, char *szText3, char *szText4, char *szText5, char *szText6, char *szText7, int iError) = 0;
    virtual void fv_vJoinWaitModule(unsigned char ucResult, char *szAddress, unsigned short ucPort, int iError) = 0;
    virtual void fv_vLogin(unsigned char ucResult, int iError) = 0;
    virtual void fv_vLoginWaitModule(unsigned char ucResult, int iError) = 0;
    virtual void fv_vSystemPage(int iId, char *szText) = 0;
    virtual void fv_vDisconnected(void) = 0;
    virtual void fv_vNewUserRequest(unsigned char ucResult, int iError) = 0;
    virtual void fv_vModifyUser(unsigned char ucResult, int iError) = 0;
};

class clLoginCB : public virtual ExtAlloc::OverrideAllocOperators, public clLoginCallbacks
{
public:
    clLoginCB(void);
    virtual void fv_vPlayerInfo(unsigned char ucResult, char *szName, char *szText2, char *szText3, char *szText4, char *szText5, char *szText6, char *szText7, int iError);
    virtual void fv_vJoinWaitModule(unsigned char ucResult, char *szAddress, unsigned short ucPort, int iError);
    virtual void fv_vLogin(unsigned char ucResult, int iError);
    virtual void fv_vLoginWaitModule(unsigned char ucResult, int iError);
    virtual void fv_vSystemPage(int iId, char *szText);
    virtual void fv_vDisconnected(void);
    virtual void fv_vNewUserRequest(unsigned char ucResult, int iError);
    virtual void fv_vModifyUser(unsigned char ucResult, int iError);
    virtual ~clLoginCB();
    void fn_vSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    void fn_vSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int));
    void fn_vSetLogin(void (*pf_vCallback)(unsigned char, int));
    void fn_vSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int));
    void fn_vSetSystemPage(void (*pf_vCallback)(int, char *));
    void fn_vSetDisconnected(void (*pf_vCallback)(void));
    void fn_vSetNewUserRequest(void (*pf_vCallback)(unsigned char, int));
    void fn_vSetModifyUser(void (*pf_vCallback)(unsigned char, int));

    void (*m_pf_vPlayerInfo)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int);
    void (*m_pf_vJoinWaitModule)(unsigned char, char *, unsigned short, int);
    void (*m_pf_vLogin)(unsigned char, int);
    void (*m_pf_vLoginWaitModule)(unsigned char, int);
    void (*m_pf_vSystemPage)(int, char *);
    void (*m_pf_vDisconnected)(void);
    void (*m_pf_vNewUserRequest)(unsigned char, int);
    void (*m_pf_vModifyUser)(unsigned char, int);
};

typedef std::basic_string<char, std::char_traits<char>, ExtAlloc::Allocator<char> > tString;
typedef std::vector<char, ExtAlloc::Allocator<char> > tBytes;

class clData : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum
    {
        C_iText = 1,
        C_iBytes,
        C_iList,
        C_iLong
    };
    clData(int iType) : m_iType(iType) {}
    virtual ~clData() {}
    virtual void fv_vPrintLong(std::ostream &r_oStream, int iIndent) const = 0;
    virtual void fv_vPrintAll(std::ostream &r_oStream, int iIndent) const = 0;
    virtual void fv_vPrintShort(std::ostream &r_oStream) const = 0;
    virtual void fv_vPrint(void) = 0;
    virtual int  fv_iGetSize(void) = 0;
    int m_iType;
};

class clDataStr;
std::ostream &operator<<(std::ostream &r_oStream, const clDataStr &r_oText);

class clDataStr : public clData, public tString
{
public:
    clDataStr(const char *szText = "") : clData(C_iText), tString(szText) {}
    clDataStr(const clDataStr *po_Text) : clData(C_iText) { append(*(const tString *)po_Text); }
    virtual ~clDataStr();
    clDataStr &operator=(const char *szText)
    {
        *(tString *)this = szText;
        return *this;
    }
    void fn_vSet(const tString &r_oText)
    {
        if (&r_oText != this)
            *(tString *)this = r_oText;
    }
    void fn_vSet(const clDataStr *po_Text)
    {
        if (po_Text != this)
            fn_vSet(*(const tString *)po_Text);
    }
    virtual void fv_vPrintLong(std::ostream &r_oStream, int iIndent) const;
    virtual void fv_vPrintAll(std::ostream &r_oStream, int iIndent) const { fv_vPrintLong(r_oStream, iIndent); }
    virtual void fv_vPrintShort(std::ostream &r_oStream) const;
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void);
};

class clDataBin : public clData, public ExtAlloc::vector<char>
{
public:
    clDataBin(void) : clData(C_iBytes) {}
    clDataBin(const clDataBin *po_Data) : clData(C_iBytes) { insert(begin(), po_Data->begin(), po_Data->end()); }
    virtual ~clDataBin();
    virtual void fv_vPrintLong(std::ostream &r_oStream, int iIndent) const;
    virtual void fv_vPrintAll(std::ostream &r_oStream, int iIndent) const { fv_vPrintLong(r_oStream, iIndent); }
    virtual void fv_vPrintShort(std::ostream &r_oStream) const;
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void);
    virtual void fv_vSet(const char *p_cData, int iSize);
    virtual void clear(void);
    void fn_vCopy(const tBytes &r_oData);
    void fn_vSet(const clDataBin *po_Data)
    {
        if (po_Data != this)
            fn_vCopy(*(const tBytes *)po_Data);
    }
};

class clDataLong : public clData
{
public:
    clDataLong(void) : clData(C_iLong) {}
    clDataLong(const clDataLong *po_Long) : clData(C_iLong)
    {
        m_lValue = po_Long->m_lValue;
        m_ulNetValue = po_Long->m_ulNetValue;
    }
    virtual ~clDataLong();
    void fn_vSetNet(unsigned long ulNetValue)
    {
        m_lValue = ntohl(ulNetValue);
        m_ulNetValue = ulNetValue;
    }
    virtual void fv_vPrintLong(std::ostream &r_oStream, int iIndent) const;
    virtual void fv_vPrintAll(std::ostream &r_oStream, int iIndent) const { fv_vPrintLong(r_oStream, iIndent); }
    virtual void fv_vPrintShort(std::ostream &r_oStream) const;
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void);
    char fn_cGetNetByte(unsigned int uiByte) const { return ((const char *)&m_ulNetValue)[uiByte]; }
    unsigned long m_ulNetValue;
    long          m_lValue;
};

class clDataList : public clData, public clPointerList<clData *>
{
public:
    clDataList(void) : clData(C_iList) {}
    clDataList(const clDataList *po_List);
    virtual ~clDataList() {}
    virtual void fv_vPrintLong(std::ostream &r_oStream, int iIndent) const;
    virtual void fv_vPrintAll(std::ostream &r_oStream, int iIndent) const;
    virtual void fv_vPrintShort(std::ostream &r_oStream) const;
    virtual void fv_vPrint(void);
    virtual int  fv_iGetSize(void);
    virtual int  fv_iGetNbElements(void);
    void fn_vCopy(const clDataList *po_List);
    void fn_vAddText(const char *szText);
    void fn_vAddBytes(const void *p_vData, int iSize);
    void fn_vAddList(clDataList *po_List);
    void fn_vAddNumber(const int &r_iValue);
    bool fn_bGetDataStr(clDataStr *po_Text, unsigned int uiIndex);
    bool fn_bGetDataBin(clDataBin *po_Data, unsigned int uiIndex);
    bool fn_bGetList(clDataList *po_List, unsigned int uiIndex);
    bool fn_bGetText(char *szText, int iIndex);
    bool fn_bGetTextCut(char *szText, int iIndex, int iSize);
    bool fn_bGetInt(int *p_iValue, int iIndex);
    bool fn_bGetShort(short *p_wValue, int iIndex);
    bool fn_bGetChar(char *p_cValue, int iIndex);
    bool fn_bGetBytes(void *p_vValue, int iSize, int iIndex);
    bool fn_bGetBytesCut(void *p_vValue, int iIndex, unsigned int uiSize);
    clData *fn_poGetData(unsigned int uiIndex);
    bool fn_bFindDataStr(clDataStr **p_po_Text, int iIndex);
    bool fn_bFindDataBin(clDataBin **p_po_Data, int iIndex);
};

class clDataSerialize : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDataSerialize(void) : m_cOpen('['), m_cClose(']'), m_cText('s'), m_cLong('L'), m_cBytes('b') {}
    virtual ~clDataSerialize() {}
    bool fn_bRead(const clDataBin *po_Source, clDataList *po_List);
    bool fn_bReadList(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool fn_bReadText(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool fn_bReadLong(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool fn_bReadBytes(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List);
    bool fn_bWrite(const clDataList *po_List, clDataBin *po_Dest);
    bool fn_bWriteList(const clDataList *po_List, clDataBin *po_Dest);
    bool fn_bWriteText(const clDataStr *po_Text, clDataBin *po_Dest);
    bool fn_bWriteLong(const clDataLong *po_Long, clDataBin *po_Dest);
    bool fn_bWriteBytes(const clDataBin *po_Data, clDataBin *po_Dest);
    char m_cOpen;
    char m_cClose;
    char m_cText;
    char m_cLong;
    char m_cBytes;
};

class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CCurMessage(unsigned char ucType, const clDataList *po_Data);
    CCurMessage(const CCurMessage &r_oMessage);
    ~CCurMessage();
    unsigned char m_ucType;
    clDataList   *m_poData;
};

class CMsgQueue : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CMsgQueue(void);
    virtual ~CMsgQueue();
    void fn_vAddMessage(CCurMessage *po_Message);
    CCurMessage *fn_poGetMessage(unsigned char ucType);
    unsigned char fn_ucGetFirstType(void);
    ExtAlloc::list<CCurMessage *> m_oMessages;
    SDL_Mutex                    *m_hMutex;
};

class clMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~clMessage() {}
    virtual char *fv_p_cWrite(int *p_iSize) { return NULL; }
    virtual void  fv_vPrintTo(std::ostream &r_oStream) {}
    virtual void  fv_vPrint(void) {}
    unsigned char m_ucKind;
    unsigned char m_ucType;
    unsigned char m_ucPriority;
};

/* messages of the online service, named as the program names them; "inferred": without a name there */
enum
{
    NET_eGS_NEWUSERREQUEST = 1,
    NET_eGS_CONNECTIONREQUEST = 2,
    NET_eGS_PLAYERNEW = 3,
    NET_eGS_DISCONNECTION = 4,
    NET_eGS_PLAYERREMOVED = 5,
    NET_eGS_NEWS = 7,
    NET_eGS_SEARCHPLAYER = 8,
    NET_eGS_REMOVEACCOUNT = 9,
    NET_eGS_SERVERSLIST = 11,
    NET_eGS_SESSIONLIST = 13,
    NET_eGS_PLAYERLIST = 15,
    NET_eGS_GETGROUPINFO = 16,
    NET_eGS_GROUPINFO = 17,
    NET_eGS_GETPLAYERINFO = 18,
    NET_eGS_PLAYERINFO = 19,
    NET_eGS_CHATALL = 20,
    NET_eGS_CHATLIST = 21,
    NET_eGS_CHATSESSION = 22,
    NET_eGS_CHAT = 24,
    NET_eGS_CREATESESSION = 26,
    NET_eGS_SESSIONNEW = 27,
    NET_eGS_JOINSESSION = 28,
    NET_eGS_JOINNEW = 31,
    NET_eGS_LEAVESESSION = 32,
    NET_eGS_JOINLEAVE = 33,
    NET_eGS_SESSIONREMOVE = 34,
    NET_eGS_GSSUCCESS = 38,
    NET_eGS_GSFAIL = 39,
    NET_eGS_BEGINGAME = 40,
    NET_eGS_UPDATEPLAYERINFO = 45,
    NET_eGS_MASTERCHANGED = 48,
    NET_eGS_UPDATESESSIONSTATE = 51,
    NET_eGS_URGENTMESSAGE = 52,
    NET_eGS_NEWWAITMODULE = 54,
    NET_eGS_KILLMODULE = 55,
    NET_eGS_STILLALIVE = 58,
    NET_eGS_PING = 59,
    NET_eGS_PLAYERKICK = 60,
    NET_eGS_PLAYERMUTE = 61,
    NET_eGS_ALLOWGAME = 62,
    NET_eGS_FORBIDGAME = 63,
    NET_eGS_GAMELIST = 64,
    NET_eGS_UPDATEADVERTISMEMENTS = 65,
    NET_eGS_UPDATENEWS = 66,
    NET_eGS_VERSIONLIST = 67,
    NET_eGS_UPDATEVERSIONS = 68,
    NET_eGS_UPDATEDISTANTROUTERS = 70,
    NET_eGS_ADMINLOGIN = 71,
    NET_eGS_STAT_PLAYER = 72,
    NET_eGS_STAT_GAME = 73,
    NET_eGS_UPDATEFRIEND = 74,
    NET_eGS_ADDFRIEND = 75,
    NET_eGS_DELFRIEND = 76,
    NET_eGS_LOGINWAITMODULE = 77,
    NET_eGS_LOGINFRIENDS = 78,
    NET_eGS_ADDIGNOREFRIEND = 79,
    NET_eGS_DELIGNOREFRIEND = 80,
    NET_eGS_STATUSCHANGE = 81,
    NET_eGS_JOINARENA = 82,
    NET_eGS_LEAVEARENA = 83,
    NET_eGS_IGNORELIST = 84,
    NET_eGS_IGNOREFRIEND = 85,
    NET_eGS_GETARENA = 86,
    NET_eGS_GETSESSION = 87,
    NET_eGS_PAGEPLAYER = 88,
    NET_eGS_FRIENDLIST = 89,
    NET_eGS_PEERMSG = 90,
    NET_eGS_PEERPLAYER = 91,
    NET_eGS_DISCONNECTFRIENDS = 92,
    NET_eGS_JOINWAITMODULE = 93,
    NET_eGS_LOGINSESSION = 94,
    NET_eGS_DISCONNECTSESSION = 95,
    NET_eGS_PLAYERDISCONNECT = 96,
    NET_eGS_ADVERTISEMENT = 97,
    NET_eGS_MODIFYUSER = 98,
    NET_eGS_STARTGAME = 99,
    NET_eGS_CHANGEVERSION = 100,
    NET_eGS_PAGER = 101,
    NET_eGS_LOGIN = 102,
    NET_eGS_PHOTO = 103,
    NET_eGS_LOGINARENA = 104,
    NET_eGS_SQLCREATE = 106,
    NET_eGS_SQLSELECT = 107,
    NET_eGS_SQLDELETE = 108,
    NET_eGS_SQLSET = 109,
    NET_eGS_SQLSTAT = 110,
    NET_eGS_SQLQUERY = 111,
    NET_eGS_ROUTEURLIST = 127,
    NET_eGS_DISTANCEVECTOR = 131,
    NET_eGS_WRAPPEDMESSAGE = 132,
    NET_eGS_CHANGEFRIEND = 133,
    NET_eGS_NEWRELFRIEND = 134,
    NET_eGS_DELRELFRIEND = 135,
    NET_eGS_NEWIGNOREFRIEND = 136,
    NET_eGS_DELETEIGNOREFRIEND = 137,
    NET_eGS_ARENACONNECTION = 138,
    NET_eGS_ARENADISCONNECTION = 139,
    NET_eGS_ARENAWAITMODULE = 140,
    NET_eGS_ARENANEW = 141,
    NET_eGS_JOINFAILED = 142,     /* inferred */
    NET_eGS_NEWBASICGROUP = 143,
    NET_eGS_ARENAREMOVED = 144,
    NET_eGS_DELETEBASICGROUP = 145,
    NET_eGS_SESSIONSBEGIN = 146,
    NET_eGS_MESSAGE147 = 147,     /* inferred */
    NET_eGS_GROUPDATA = 148,
    NET_eGS_ARENA_MESSAGE = 151,
    NET_eGS_ARENALISTREQUEST = 157,
    NET_eGS_ROUTERPLAYERNEW = 158,
    NET_eGS_BASEGROUPREQUEST = 159,
    NET_eGS_UPDATEPLAYERPING = 166,
    NET_eGS_UPDATEGROUPSIZE = 169,
    NET_eGS_SLEEP = 179,
    NET_eGS_WAKEUP = 180,
    NET_eGS_SYSTEMPAGE = 181,
    NET_eGS_FINDGROUP = 182,     /* inferred */
    NET_eGS_MESSAGE183 = 183,     /* inferred */
    NET_eGS_SESSIONOPEN = 189,
    NET_eGS_SESSIONCLOSE = 190,
    NET_eGS_LOGINCLANMANAGER = 192,
    NET_eGS_DISCONNECTCLANMANAGER = 193,
    NET_eGS_CLANMANAGERPAGE = 194,
    NET_eGS_UPDATECLANPLAYER = 195,
    NET_eGS_PLAYERCLANS = 196,
    NET_eGS_GETPERSISTANTGROUPINFO = 199,
    NET_eGS_UPDATEGROUPPING = 202,
    NET_eGS_DEFERREDGAMESTARTED = 203,
    NET_eGS_BEGINCLIENTHOSTGAME = 205,
    NET_eGS_NETWORK = 206,     /* inferred */
    NET_eGS_LOBBY_MSG = 209,
    NET_eGS_LOBBYSERVERLOGIN = 210,
    NET_eGS_SETGROUPSZDATA = 211,
    NET_eGS_GROUPSZDATA = 212
};

class clGSMessage : public clMessage
{
public:
    clGSMessage(unsigned char ucType, unsigned char ucPriority, unsigned char ucSender, unsigned char ucReceiver, const clDataList *po_Data);
    virtual ~clGSMessage();
    virtual char *fv_p_cWrite(int *p_iSize);
    virtual void  fv_vPrintTo(std::ostream &r_oStream);
    virtual void  fv_vPrint(void);
    void fn_vGetLobbyTypeName(unsigned short uwType, char *szName);
    void fn_vGetTypeName(unsigned char ucType, char *szName);
    unsigned char m_ucSender;
    unsigned char m_ucReceiver;
    clDataList   *m_poData;
};

/* game messages: whom they are for */
enum
{
    NET_eSendTo_OtherPlayers = 1,
    NET_eSendTo_PlayerGroup = 2,
    NET_eSendTo_Player = 3,
    NET_eSendTo_Server = 4,
    NET_eSendTo_AllPlayers = 5
};

/* first byte of a game message of the library itself; those of the game go up to 200 */
enum
{
    NET_eEvent_Hello = 237,
    NET_eEvent_EmptyInfos = 238,
    NET_eEvent_PlayerInfos = 239,
    NET_eEvent_ServerTime = 240,
    NET_eEvent_NewMaster = 241,
    NET_eEvent_PlayerLeft = 242,
    NET_eEvent_NewPlayer = 243,
    NET_eEvent_RemoveFromGroup = 244,
    NET_eEvent_AddToGroup = 245,
    NET_eEvent_EmptyGroup = 246,
    NET_eEvent_CreateGroup2 = 247,      /* as CreateGroup */
    NET_eEvent_CreateGroup = 248,
    NET_eEvent_OwnId = 249,
    NET_eEvent_Register = 250
};

class clGameMessage : public clMessage
{
public:
    clGameMessage(short wSender, unsigned char ucType, unsigned char ucPriority, const char *p_cData, int iSize);
    clGameMessage(const clGameMessage &r_oMessage);
    virtual ~clGameMessage();
    virtual char *fv_p_cWrite(int *p_iSize);
    virtual void  fv_vPrintTo(std::ostream &r_oStream);
    virtual void  fv_vPrint(void);
    void fn_vGetTypeName(unsigned char ucType, char *szName);
    void fn_vGetEventName(char *szName);
    unsigned char *m_p_ucData;
    int            m_iSize;
    short          m_wSender;
};

class clConnectSocket;
class clTCPClient;

class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clConnectElem(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout);
    clConnectElem(int iFlags, clTCPClient *po_Client, clConnectSocket *po_Parent, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout, int iIdOffset);
    ~clConnectElem();
    bool fn_bConnect(const char *szAddress, unsigned short uwPort);
    bool fn_bClose(void);
    bool fn_bUpdate(void);
    bool fn_bEmptyQueues(void);
    bool fn_bSendGSMessage(unsigned char ucType, unsigned char ucSender, unsigned char ucReceiver, const clDataList *po_Data);
    bool fn_bSendMessage(clMessage *po_Message);
    bool fn_bSendGameData(unsigned char ucType, short wSender, unsigned char ucPriority, const char *p_cData, int iSize);
    bool fn_bSendGameMessage(clGameMessage *po_Message);
    clMessage *fn_poReceiveByTCP(void);
    clMessage *fn_poReceiveByUDP(void);
    clMessage *fn_poReceive(unsigned char *p_ucWay);
    void fn_vSetPeerTime(int iOwnTime, int iPeerTime);
    int                            m_iKeepAliveTime;
    unsigned char                  m_ucSender;
    unsigned char                  m_ucReceiver;
    int                            m_iTimeout;
    clConnectSocket               *m_poSocket;
    clConnectSocket               *m_poParent;
    int                            m_iFlags;
    clPointerList<clGameMessage *> m_oMessages;
    int                            m_iPeerTime;
    int                            m_iPeerTimeReceived;
    char                           m_a132_cAddress[132];
    unsigned long                  m_ulAddress;
    int                            m_iPort;
    int                            m_iId;
};

class CConnection : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CConnection(void);
    ~CConnection();
    bool fn_bConnect(const char *szAddress, unsigned short uwPort, int iReceiver, int iKeepAliveTime, int iId);
    bool fn_bClose(void);
    bool fn_bUpdate(void);
    bool fn_bSend(unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data);
    CCurMessage *fn_poReceive(void);
    clConnectElem    *m_poElem;
    int               m_iId;
    char              m_a132_cAddress[132];
    int               m_iPort;
};

class clResult
{
public:
    virtual ~clResult() {}
};

class clPlayerResult : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    ~clPlayerResult();
    int                               m_iUnknown4;
    clPointerMap<tString, clResult *> m_oResults;
    clData                           *m_poUnknown1C;
};

class clGameResult : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    ~clGameResult() { delete m_poUnknown1C; }
    int                                     m_iUnknown4;
    clPointerMap<tString, clPlayerResult *> m_oPlayers;
    clData                                 *m_poUnknown1C;
};

class clOnlineLogin : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clOnlineLogin(void) : m_poMessage(NULL), m_poConnection(NULL), m_poQueue(NULL)
    {
        m_poCallbacks = new clLoginCB;
        m_bOwnCallbacks = false;
    }
    ~clOnlineLogin()
    {
        if (m_poMessage)
            delete m_poMessage;
        if (!m_bOwnCallbacks)
            delete m_poCallbacks;
    }
    void fn_vTakeMessage(unsigned char ucType);
    void fn_vCopyText(char *szDest, const char *szSource);
    bool fn_bInit(CConnection *po_Connection, CMsgQueue *po_Queue);
    bool fn_bConnect(const char *szAddress, int iPort);
    bool fn_bDisconnect(void);
    bool fn_bLogin(char *szName, char *szPassword, char *szVersion);
    bool fn_bLoginWaitModule(char *szName);
    bool fn_bJoinWaitModule(void);
    bool fn_bReadAnswer(unsigned char ucType, unsigned char *p_ucResult, int *p_iError);
    bool fn_bPlayerInfoEvent(void);
    bool fn_bJoinWaitModuleEvent(void);
    bool fn_bLoginEvent(void);
    bool fn_bLoginWaitModuleEvent(void);
    bool fn_bSystemPageEvent(void);
    bool fn_bNewUserRequestEvent(void);
    bool fn_bModifyUserEvent(void);
    bool fn_bDisconnectedEvent(void);
    bool fn_bReadPlayerInfo(unsigned char *p_ucResult, char *szName, char *szText2, char *szText3, char *szText4, char *szText5, char *szText6, char *szText7, int *p_iError);
    bool fn_bReadJoinWaitModule(unsigned char *p_ucResult, char *szAddress, int *p_iPort, int *p_iError);
    bool fn_bReadLogin(unsigned char *p_ucResult, int *p_iError);
    bool fn_bReadLoginWaitModule(unsigned char *p_ucResult, int *p_iError);
    bool fn_bReadSystemPage(int *p_iId, char *szText);
    bool fn_bReadNewUserRequest(unsigned char *p_ucResult, int *p_iError);
    bool fn_bReadModifyUser(unsigned char *p_ucResult, int *p_iError);
    bool fn_bSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    bool fn_bSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int));
    bool fn_bSetLogin(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetSystemPage(void (*pf_vCallback)(int, char *));
    bool fn_bSetDisconnected(void (*pf_vCallback)(void));
    bool fn_bSetNewUserRequest(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetModifyUser(void (*pf_vCallback)(unsigned char, int));
    CCurMessage *m_poMessage;
    CConnection *m_poConnection;
    CMsgQueue        *m_poQueue;
    clLoginCB        *m_poCallbacks;
    bool              m_bOwnCallbacks;
};

class clOnlineFriends : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clOnlineFriends(void) : m_poMessage(NULL), m_poConnection(NULL)
    {
        m_poCallbacks = new clFriendsCB;
        m_bOwnCallbacks = false;
    }
    ~clOnlineFriends()
    {
        if (m_poMessage)
            delete m_poMessage;
        if (!m_bOwnCallbacks)
            delete m_poCallbacks;
    }
    CCurMessage *m_poMessage;
    CConnection *m_poConnection;
    CMsgQueue        *m_poQueue;
    clFriendsCB      *m_poCallbacks;
    bool              m_bOwnCallbacks;
};

class CConnectionList : public clPointerList<CConnection *>
{
public:
    CConnectionList(void);
    virtual ~CConnectionList();
    bool fn_bAdd(char *szAddress, unsigned short uwPort, int iReceiver, int iKeepAliveTime, int iId);
    bool fn_bRemove(int iId);
    int  fn_iUpdate(void);
    bool fn_bSend(int iId, unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data);
    CCurMessage *fn_poReceive(void);
    CConnection *fn_poFind(int iId);
    clPointerList<CCurMessage *> m_oMessages;
    char                         m_a132_cName[132];
};

struct clArenaMessage
{
    int           m_iId;
    unsigned char m_ucType;
    unsigned char m_ucReceiver;
    clDataList   *m_poData;
    bool          m_bArenaId;
    int fn_iGetIdInlined(void) { return m_iId; }
};

class clGroupEnd : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clGroupEnd(int iError, bool bDeleted) : m_iError(iError), m_bDeleted(bDeleted) {}
    int  m_iError;
    bool m_bDeleted;
};

struct clArena
{
    char                     m_a33_cName[33];
    char                     m_a129_cAddress[129];
    short                    m_wPort;
    int                      m_iNbIds;
    unsigned char            m_ucState;
    ExtAlloc::list<int>      m_oJoined;
    ExtAlloc::set<int>       m_oGroups;
    long                     m_lEmptyTime;
    void fn_vSetStateInlined(unsigned char ucState)
    {
        m_ucState = ucState;
    }
};

class CServerPingEx : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CServerPingEx(void);
    virtual ~CServerPingEx();
    int FUN_00565D80(unsigned long ulAddress, unsigned long ulTimeout, SDL_Semaphore *hStop);
};

class CUnknown00565ED0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown00565ED0(void);
    ~CUnknown00565ED0();
    bool FUN_00565F50(void);
    bool FUN_00565FB0(void);
    bool FUN_00565FF0(const char *szAddress, int *p_iResult);
    bool FUN_00566050(const char *szAddress);
    bool FUN_00566090(int iResult);
    bool FUN_005660D0(void);
    bool           m_bStarted;
    SDL_Semaphore *m_hMutex;    /* of 1: a mutex that can be waited for with a time limit */
    SDL_Semaphore *m_hStop;
    SDL_Semaphore *m_hStopped;
    int           *m_p_iResult;
    unsigned long  m_ulAddress;
    SDL_Thread    *m_hThread;
};

class CUnknown005663E0 : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CUnknown005663E0(int iNb, const char *szAddress, const char *szName, int iId);
    ~CUnknown005663E0();
    bool FUN_005663E0(void);
    tString           m_oName;
    int               m_iId;
    tString           m_oAddress;
    int               m_iUnknown20;
    int               m_iCurrent;
    int               m_iNb;
    int              *m_p_iResults;
    CUnknown00565ED0 *m_p_oThreads;
};

class CUnknown00566430 : public ExtAlloc::map<tString, CUnknown005663E0 *>
{
public:
    CUnknown00566430(void);
    ~CUnknown00566430();
    bool FUN_00566720(char *szUnknown0, char *szUnknown1, int iId);
    void FUN_00566950(void);
    void FUN_00566A30(void);
    void FUN_00566A70(void);
    void FUN_00566A80(int iId);
    void FUN_00566AE0(const char *szName);
    bool FUN_00566BF0(int iId, int iUnknown1);
    bool FUN_00566C30(const char *szName, int iNb);
    ExtAlloc::map<int, tString> m_oUnknown10;
};

class CUnknown004A9D40 : public CUnknown00566430
{
public:
    CUnknown004A9D40(void) {}
};

class CArenaConnectionList : public CConnectionList
{
public:
    CArenaConnectionList(CConnection *po_Connection) { m_poConnection = po_Connection; }
    virtual ~CArenaConnectionList();
    void fn_vSetNameInlined(const char *szName) { strcpy(m_a36_cName, szName); }
    bool fn_bAddArena(int iId, int iNbIds, char *szName, char *szAddress);
    bool fn_bAddGroup(int iGroup);
    bool fn_bUpdateArenas(void);
    CCurMessage *fn_poReceiveMessage(void);
    bool fn_bRemoveArena(int iId);
    bool fn_bRemoveGroup(int iGroup);
    void fn_vArenaFailed(int iId, int iError);
    bool fn_bArenaReady(int iId);
    bool fn_bConnectArena(int iId, int iPort);
    bool fn_bJoinArena(int iId);
    bool fn_bCloseArena(int iId);
    void fn_vCloseArenas(void);
    void fn_vDeleteMessages(void);
    int  fn_iGetArenaOf(int iGroup);
    void fn_vGroupJoined(int iGroup);
    void fn_vRemoveEnd(int iGroup);
    void fn_vClearArenas(void);
    bool fn_bSendToArena(int iId, unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data);
    ExtAlloc::list<clArenaMessage *>      m_oWaiting;
    ExtAlloc::map<int, clGroupEnd *>  m_oEnds;
    ExtAlloc::list<int>                     m_oEnded;
    CUnknown004A9D40                        m_oPings;
    ExtAlloc::map<int, clArena>    m_oArenas;
    char                                    m_a36_cName[36];
    CConnection                       *m_poConnection;
};

class clOnlineSession : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clOnlineSession(void) : m_oResults(std::less<int>())
    {
        m_poMessage = NULL;
        m_poConnection = NULL;
        m_poArena = NULL;
        m_poCallbacks = new clSessionCB;
        m_bOwnCallbacks = false;
    }
    ~clOnlineSession()
    {
        delete m_poMessage;
        delete m_poArena;
        if (!m_bOwnCallbacks)
            delete m_poCallbacks;
    }
    void fn_vTakeMessage(unsigned char ucType);
    bool fn_bReadAnswer(unsigned char ucType, unsigned char *p_ucResult, int *p_iError);
    bool fn_bReadGroup(clDataList *po_Data, char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame);
    void fn_vCopyText(char *szDest, const char *szSource);
    bool fn_bInit(CConnection *po_Connection, CMsgQueue *po_Queue, char *szName);
    bool fn_bArenaNewEvent(void);
    bool fn_bUpdate(void);
    CCurMessage *fn_poReceive(void);
    bool fn_bArenaRemovedEvent(void);
    bool fn_bSendNetwork(int iId);
    bool fn_bStart(void);
    bool fn_bStop(void);
    bool fn_bLogin(char *szGame);
    bool fn_bReadGroupData(int *p_iId, char *szData, int *p_iSize);
    bool fn_bSetBeginGame(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int));
    bool fn_bSetDeleteBasicGroup(void (*pf_vCallback)(int));
    bool fn_bSetLoginSession(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetMasterChanged(void (*pf_vCallback)(int, char *));
    bool fn_bSetPlayerKick(void (*pf_vCallback)(int, char *, char *));
    bool fn_bSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    bool fn_bSetMessage183(void (*pf_vCallback)(int, int));
    bool fn_bSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char));
    bool fn_bSetJoinLeave(void (*pf_vCallback)(char *, int));
    bool fn_bSetFindGroup(void (*pf_vCallback)(int, char *));
    bool fn_bSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    bool fn_bSetUpdateSessionState(void (*pf_vCallback)(int, int));
    bool fn_bSetSessionRemove(void (*pf_vCallback)(int));
    bool fn_bSetMessage147(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bSetStartGame(void (*pf_vCallback)(int, char *, int, char *));
    bool fn_bSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char));
    bool fn_bSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char));
    bool fn_bSetUpdateGroupSize(void (*pf_vCallback)(int, int));
    bool fn_bSetDisconnected(void (*pf_vCallback)(void));
    bool fn_bSetGroupData(void (*pf_vCallback)(int, char *, int));
    bool fn_bSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    bool fn_bSetJoinFailed(void (*pf_vCallback)(int, int));
    bool fn_bSetJoinSession(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bReadBeginGame(unsigned char *p_ucResult, int *p_iError, int *p_iId);
    bool fn_bReadBeginClientHostGame(unsigned char *p_ucResult, int *p_iError, int *p_iId, char *szText1, char *szText2, char *szAddress, int *p_iPort);
    bool fn_bReadCreateSession(unsigned char *p_ucResult, int *p_iError, char *szName, int *p_iId);
    bool fn_bReadDeleteBasicGroup(int *p_iId);
    bool fn_bReadGroupInfo(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame);
    bool fn_bJoinArenaEvent(unsigned char *p_ucId, int *p_iPort);
    bool fn_bReadJoinFailed(int *p_iId, int *p_iError);
    bool fn_bReadJoinSession(unsigned char *p_ucResult, int *p_iError, int *p_iId);
    bool fn_bLoginArenaEvent(void);
    bool fn_bReadLoginSession(unsigned char *p_ucResult, int *p_iError);
    bool fn_bReadMasterChanged(int *p_iId, char *szName);
    bool fn_bReadPlayerKick(int *p_iId, char *szText, char *szName);
    bool fn_bReadNewBasicGroup(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame, char *szExtraData);
    bool fn_bReadMessage183(int *p_iId, int *p_iValue);
    bool fn_bAnswerPing(void);
    bool fn_bReadJoinNew(char *szName, int *p_iId, unsigned char *p_ucFlag);
    bool fn_bReadJoinLeave(char *szName, int *p_iId);
    bool fn_bReadFindGroup(int *p_iId, char *szName);
    bool fn_bReadSessionNew(char *szName, int *p_iId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame, int *p_iParentId);
    bool fn_bReadUpdateSessionState(int *p_iId, int *p_iState);
    bool fn_bReadSessionRemove(int *p_iId);
    bool fn_bReadMessage147(unsigned char *p_ucResult, int *p_iError, int *p_iId);
    bool fn_bReadStartGame(int *p_iId, char *szAddress, int *p_iPort, char *szOtherAddress);
    bool fn_bReadUpdatePlayerPing(char *szName, int *p_iId, unsigned char *p_ucPing);
    bool fn_bReadUpdateGroupPing(int *p_iId, unsigned char *p_ucPing);
    bool fn_bReadUpdateGroupSize(int *p_iId, int *p_iSize);
    bool fn_bReadSetGroupSzData(unsigned char *p_ucResult, int *p_iError, int *p_iId);
    bool fn_bReadGroupSzData(int *p_iId, char *szData);
    bool fn_bBeginGameEvent(void);
    bool fn_bBeginClientHostGameEvent(void);
    bool fn_bCreateSessionEvent(void);
    bool fn_bDeleteBasicGroupEvent(void);
    bool fn_bGroupInfoEvent(void);
    bool fn_bJoinFailedEvent(void);
    bool fn_bJoinSessionEvent(void);
    bool fn_bLoginSessionEvent(void);
    bool fn_bMasterChangedEvent(void);
    bool fn_bPlayerKickEvent(void);
    bool fn_bNewBasicGroupEvent(void);
    bool fn_bMessage183Event(void);
    bool fn_bJoinNewEvent(void);
    bool fn_bJoinLeaveEvent(void);
    bool fn_bFindGroupEvent(void);
    bool fn_bSessionNewEvent(void);
    bool fn_bUpdateSessionStateEvent(void);
    bool fn_bSessionRemoveEvent(void);
    bool fn_bMessage147Event(void);
    bool fn_bStartGameEvent(void);
    bool fn_bUpdatePlayerPingEvent(void);
    bool fn_bUpdateGroupPingEvent(void);
    bool fn_bUpdateGroupSizeEvent(void);
    bool fn_bSetGroupSzDataEvent(void);
    bool fn_bGroupSzDataEvent(void);
    bool fn_bGroupDataEvent(void);
    bool fn_bDisconnectedEvent(void);
    CCurMessage     *m_poMessage;
    CConnection     *m_poConnection;
    CArenaConnectionList *m_poArena;
    clSessionCB          *m_poCallbacks;
    bool                  m_bOwnCallbacks;
    CMsgQueue            *m_poQueue;
    clPointerMap<int, clGameResult *> m_oResults;
};

class clOnlineClient : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clOnlineClient(void);
    ~clOnlineClient();
    int fn_iReceive(void);
    int fn_iSortMessage(void);
    bool fn_bUpdateLogin(void);
    bool fn_bConnect(const char *szAddress, int iPort);
    bool fn_bDisconnect(void);
    bool fn_bLogin(char *szName, char *szPassword, char *szVersion);
    bool fn_bLoginWaitModule(char *szName);
    bool fn_bJoinWaitModule(void);
    bool fn_bSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
    bool fn_bSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int));
    bool fn_bSetLogin(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetSystemPage(void (*pf_vCallback)(int, char *));
    bool fn_bSetDisconnected(void (*pf_vCallback)(void));
    bool fn_bSetNewUserRequest(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetModifyUser(void (*pf_vCallback)(unsigned char, int));
    bool fn_bUpdateSession(void);
    bool fn_bStartSession(void);
    bool fn_bStopSession(void);
    bool fn_bLoginSession(char *szGame);
    bool fn_bSetBeginGame(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int));
    bool fn_bSetDeleteBasicGroup(void (*pf_vCallback)(int));
    bool fn_bSetGroupData(void (*pf_vCallback)(int, char *, int));
    bool fn_bSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *));
    bool fn_bSetJoinFailed(void (*pf_vCallback)(int, int));
    bool fn_bSetJoinSession(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bSetLoginSession(void (*pf_vCallback)(unsigned char, int));
    bool fn_bSetMasterChanged(void (*pf_vCallback)(int, char *));
    bool fn_bSetPlayerKick(void (*pf_vCallback)(int, char *, char *));
    bool fn_bSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
    bool fn_bSetMessage183(void (*pf_vCallback)(int, int));
    bool fn_bSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char));
    bool fn_bSetJoinLeave(void (*pf_vCallback)(char *, int));
    bool fn_bSetFindGroup(void (*pf_vCallback)(int, char *));
    bool fn_bSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int));
    bool fn_bSetUpdateSessionState(void (*pf_vCallback)(int, int));
    bool fn_bSetSessionRemove(void (*pf_vCallback)(int));
    bool fn_bSetMessage147(void (*pf_vCallback)(unsigned char, int, int));
    bool fn_bSetStartGame(void (*pf_vCallback)(int, char *, int, char *));
    bool fn_bSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char));
    bool fn_bSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char));
    bool fn_bSetUpdateGroupSize(void (*pf_vCallback)(int, int));
    bool fn_bSetArenasLost(void (*pf_vCallback)(void));
    CConnection *m_poConnection;
    char              m_a16_cName[16];
    bool              m_bSession;
    CCurMessage *m_poMessage;
    CMsgQueue        *m_poQueue;
    CMsgQueue        *m_poLoginQueue;
    clOnlineLogin *m_poLogin;
    CMsgQueue         m_oFriendsQueue;
    clOnlineFriends *m_poFriends;
    CMsgQueue         m_oSessionQueue;
    clOnlineSession *m_poSession;
};

#ifndef NET_NETGAMEDATA_CPP
#include "NET/netgamedatainl.hpp"
#endif

#endif
