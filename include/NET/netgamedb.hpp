#ifndef NET_NETGAMEDB_HPP
#define NET_NETGAMEDB_HPP

#include "NET/netgamesocket.hpp"

class clDBMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBMessage(int iId, unsigned char ucType, const clDataList *po_Data);
    ~clDBMessage();
    int           m_iId;
    unsigned char m_ucType;
    int           m_iTime;
    clDataList   *m_poData;
};

class clDBInfo : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBInfo(const char *szName, const char *szAddress, int iPort, int iType, const char *szUser);
    char m_a32_cName[32];
    char m_a33_cUser[33];
    char m_a129_cAddress[129];
    int  m_iType;
    int  m_iPort;
};

class clDBConnection : public clConnectElem
{
public:
    clDBConnection(const char *szName, const char *szAddress, int iPort, int iType, const char *szUser);
    bool fn_bOpen(void);
    int  fn_iSend(unsigned char ucMode, unsigned char ucType, clDataList *po_Data);
    int  fn_iNewId(unsigned char ucMode);
    bool fn_bReceive(void);
    bool fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data);
    void fn_vDeleteOldAnswers(void);
    char m_a32_cName[32];
    char m_a33_cUser[33];
    char m_a129_cAddress[129];
    int  m_iDBPort;
    bool m_bConnected;
    clPointerList<clDBMessage *> m_oAnswers;
};

class clBaseList : public clPointerList<clDBInfo *>
{
public:
    clBaseList(void);
    virtual ~clBaseList();
    bool fn_bUpdate(void);
    unsigned char fn_ucGetState(void);
    void fn_vSetState(unsigned char ucMode);
    bool fn_bReceive(void);
    bool fn_bAdd(const char *szName, const char *szAddress, int iPort, int iType);
    int  fn_iSend(unsigned char ucMode, unsigned char ucType, clDataList *po_Data);
    bool fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data);
    clDBInfo *fn_poFindFirst(int iFirst, int iType);
    clDBInfo *fn_poFindNext(int iType);
    bool fn_bCheck(clDBConnection *po_Base);
    clDBConnection *fn_poConnect(int iType);
    bool fn_bClose(clDBConnection **p_po_Base);
    void fn_vDeleteOldAnswers(void);
    char              m_a33_cName[33];
    unsigned char     m_ucMode;
    int               m_iPos;
    int               m_iDelay;
    clDBConnection *m_poMain;
    clDBConnection *m_poBackup;
};

class clDBResult : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBResult(void);
    clDBResult(const clDBResult *po_Result);
    ~clDBResult();
    clData *fn_poGetRow(unsigned int uiIndex);
    int     fn_iRead(clDataList *po_Data);
    int         m_iValue0;
    unsigned int m_uiNbRows;
    int         m_iValue2;
    int         m_iValue3;
    int         m_iValue4;
    clDataList *m_poColumns;
    clDataList *m_poRows;
};

class clDBQuery : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clDBQuery(void);
    ~clDBQuery();
    int         fn_iAddText(const char *szText, ...);
    clDataList *fn_poGetData(void);
    void        fn_vTrace(int iId);
    char       *m_szText;
    int         m_iValue1;
    clDataList *m_poValues;
};

class clAsyncDBQuery : public clDBQuery
{
public:
    clAsyncDBQuery(void);
    int fn_iUpdate(clBaseList *po_Bases, clDBResult *po_Result);
    void fn_vSetTime(void) { m_iTime = time(NULL); }
    int  fn_iGetQuery(void) { return m_iQuery; }
    int  fn_iGetIdleTime(void) { return time(NULL) - m_iTime; }
    int           m_iQuery;
    int           m_iId;
    int           m_iState;
    int           m_iTime;
    unsigned char m_ucMode;
    int           m_iValue24;
};

class clField : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clField(const char *szName, int iType, const void *p_vData, int iSize);
    ~clField();
    void fn_vSet(const void *p_vData);
    void fn_vSetCut(const void *p_vData, int iSize);
    char  m_a32_cName[32];
    int   m_iType;
    char *m_p_cData;
    int   m_iSize;
};

class clFieldList : public clPointerList<clField *>
{
public:
    clFieldList(const char *szSetProc, const char *szGetProc);
    void  fn_vAdd(const char *szName, int iType, const char *szValue, int iSize);
    void  fn_vReadRow(clDataList *po_Data, char *szName);
    char *fn_p_cGetData(int *p_iSize);
    bool  fn_bSetData(const char *p_cData);
    char *fn_p_cReadBytes(char *szBytes);
    char m_a30_cSetProc[30];
    char m_a30_cGetProc[30];
};

class clSetInfoQuery : public clAsyncDBQuery
{
public:
    clSetInfoQuery(const char *szPlayer, clFieldList *po_Fields);
};

class clGetInfoQuery : public clAsyncDBQuery
{
public:
    clGetInfoQuery(int iPlayer, const char *szPlayer, clFieldList *po_Fields);
    int fn_iGetPlayer(void) { return m_iPlayer; }
    int m_iPlayer;
};

class clSimpleResultSet : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clSimpleResultSet(int iId, const clDBResult *po_Result);
    ~clSimpleResultSet();
    int               m_iId;
    clDBResult *m_poResult;
};

class clPlayerFields : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clPlayerFields(const char *szSetProc, const char *szGetProc);
    ~clPlayerFields();
    void fn_vAdd(const char *szName, int iType, const char *szValue, int iSize);
    clAsyncDBQuery *fn_poNewSetQuery(clBaseList *po_Bases, int iPlayer, const char *szPlayer, const char *p_cData);
    clAsyncDBQuery *fn_poNewGetQuery(clBaseList *po_Bases, int iPlayer, const char *szPlayer);
    clFieldList *m_poSet;
    clFieldList *m_poGet;
};

#endif
