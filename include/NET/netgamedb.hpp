#ifndef NET_NETGAMEDB_HPP
#define NET_NETGAMEDB_HPP

#include "NET/netgamesocket.hpp"

/* a data base of the service, and the state of the list of bases */
enum
{
    NET_eBase_Main = 1,
    NET_eBase_Backup,
    NET_eBase_None,
    NET_eBase_Lost          /* an answer did not come: the connection is to be checked */
};

/* clField, m_iType */
enum
{
    NET_eField_Long = 1,
    NET_eField_Float,
    NET_eField_String,
    NET_eField_Bin
};

/* types of a query's values, as ODBC numbers them: in C, and in SQL */
enum
{
    NET_eC_Binary = -2,
    NET_eC_Char = 1,
    NET_eC_Long = 4,
    NET_eC_Float = 7
};

enum
{
    NET_eSql_VarBinary = -3,
    NET_eSql_Char = 1,
    NET_eSql_Integer = 4,
    NET_eSql_Float = 6,
    NET_eSql_VarChar = 12
};

/* clAsyncDBQuery, m_iState */
enum
{
    NET_eQuery_Done = -1,
    NET_eQuery_New,
    NET_eQuery_Sent
};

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
    clDBConnection(const clDBInfo *po_Info);
    void fn_vOpen(void);
    int  fn_iSend(bool bAnswer, unsigned char ucType, clDataList *po_Data);
    void fn_vReceive(void);
    bool fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data);
    void fn_vDeleteOldAnswers(void);
    clDBInfo m_oInfo;
    bool     m_bConnected;
    clPointerList<clDBMessage *> m_oAnswers;
};

class clBaseList : public clPointerList<clDBInfo *>
{
public:
    clBaseList(void);
    virtual ~clBaseList();
    void fn_vUpdate(void);
    unsigned char fn_ucGetState(void) { return m_ucState; }
    void fn_vSetState(unsigned char ucState) { m_ucState = ucState; }
    void fn_vReceive(void);
    void fn_vAdd(const char *szName, const char *szAddress, int iPort, int iType);
    int  fn_iSend(bool bAnswer, unsigned char ucType, clDataList *po_Data);
    bool fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data);
    bool fn_bCheck(void);
    bool fn_bConnect(int iType);
    void fn_vClose(void);
    char            m_a33_cName[33];
    unsigned char   m_ucState;
    int             m_iDelay;
    int             m_iTime;        /* of the last attempt to connect */
    clDBConnection *m_poMain;
};

class clDBResult
{
public:
    clDBResult(void);
    clDataList *fn_poGetRow(unsigned int uiIndex);
    bool fn_bRead(clDataList *po_Data);
    int          m_iValue0;
    unsigned int m_uiNbRows;
    int          m_iValue2;
    int          m_iValue3;
    int          m_iValue4;
    clDataList   m_oColumns;
    clDataList   m_oRows;
};

class clDBQuery : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    void fn_vAddText(const char *szText, ...);
    void fn_vGetData(clDataList *po_Data);
    void fn_vTrace(int iId);
    tString    m_oText;
    clDataList m_oValues;
};

class clAsyncDBQuery : public clDBQuery
{
public:
    clAsyncDBQuery(void);
    virtual ~clAsyncDBQuery() {}
    int fn_iUpdate(clBaseList *po_Bases, clDBResult *po_Result);
    int  m_iId;
    int  m_iState;
    int  m_iTime;
    bool m_bAnswer;
};

class clField : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clField(const char *szName, int iType, int iSize);
    ~clField();
    void fn_vSet(const void *p_vData, int iSize);
    void fn_vSetNumber(const char *szValue);
    void fn_vSetBytes(const char *szValue);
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
    void  fn_vReadRow(clDataList *po_Row);
    char *fn_p_cGetData(int *p_iSize);
    void  fn_vSetData(const char *p_cData, int iSize);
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
    int m_iPlayer;
};

class clPlayerFields : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clPlayerFields(const char *szSetProc, const char *szGetProc);
    ~clPlayerFields();
    void fn_vAdd(const char *szName, int iType, const char *szValue, int iSize);
    clAsyncDBQuery *fn_poNewSetQuery(const char *szPlayer, const char *p_cData, int iSize);
    clAsyncDBQuery *fn_poNewGetQuery(int iPlayer, const char *szPlayer);
    clFieldList *m_poSet;
    clFieldList *m_poGet;       /* keeps the default values */
};

#endif
