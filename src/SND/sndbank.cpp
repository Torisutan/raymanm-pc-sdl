#include <stdio.h>
#include "SND/sndcidobjbank.hpp"
#include "SND/sndctextstdfile.hpp"
#include "SND/sndbank.h"
#include "SND/snddirectory.h"
#include <string.h>

using namespace usnd;

struct CIdIsLess
{
    bool operator()(const CUUID &ro_Left, const CUUID &ro_Right) const
    {
        if (ro_Left.f_uiGetLowWord() == ro_Right.f_uiGetLowWord())
            return ro_Left.f_uiGetHighWord() < ro_Right.f_uiGetHighWord();
        else
            return ro_Left.f_uiGetLowWord() < ro_Right.f_uiGetLowWord();
    }
};

struct tdoIds : public sset<CUUID, CIdIsLess>
{
};

static CIdObjBankMgr &gs_roBanks = CIdObjBankMgr::fs_roGetInst();
static CIdObjSource &gs_roSource = gs_roBanks.m_oSource;
static CIdObjPtrMgr     &gs_roIdObjPtrMgr = CIdObjPtrMgr::fs_roGetInst();
static tdoIds            gs_oIdsToLoad;
static char              gs_szProjectDirectory[0x400];
static char              gs_szProjectTitle[0x100];

/* 0x00460430 */
extern "C" int SND_fn_bInitDataLoadSnd(const char *szName)
{
    char szPath[0x400];

    strcpy(gs_szProjectTitle, szName);
    sprintf(szPath, "%s.def", szName);
    if (SND_fn_bResolveFileName(szPath, gs_szProjectDirectory))
    {
        CTextStdFile o_File(gs_szProjectDirectory);

        *strrchr(gs_szProjectDirectory, '\\') = 0;

        sstring o_Line("");

        while (o_File.f_bReadLine(o_Line) && SND_fn_bResolveFileName(o_Line.c_str(), szPath) && gs_roSource.fv_bOpenBankFile(szPath))
            ;
    }
    return 0;
}

inline unsigned char fn_ucHexaDigit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    else if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    else if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return 0;
}

/* 0x00460560 */
unsigned int fn_uiHexaToInt(const sstring &ro_Text)
{
    const char   *szText = ro_Text.c_str();
    unsigned char c0 = fn_ucHexaDigit(szText[0]);
    unsigned char c1 = fn_ucHexaDigit(szText[1]);
    unsigned char c2 = fn_ucHexaDigit(szText[2]);
    unsigned char c3 = fn_ucHexaDigit(szText[3]);
    unsigned char c4 = fn_ucHexaDigit(szText[4]);
    unsigned char c5 = fn_ucHexaDigit(szText[5]);
    unsigned char c6 = fn_ucHexaDigit(szText[6]);
    unsigned char c7 = fn_ucHexaDigit(szText[7]);

    return ((((((((((((((unsigned int)c0 << 4) | c1) << 4) | c2) << 4) | c3) << 4) | c4) << 4) | c5) << 4) | c6) << 4) | c7;
}

/* 0x004607A0 */
extern "C" int SND_fn_bLoadBank(const char *szName)
{
    char szFile[0x400];
    char szPath[0x400];

    sprintf(szFile, "%s.bnh", szName);
    if (SND_fn_bResolveFileName(szFile, szPath))
    {
        CTextStdFile o_File(szPath);
        sstring          o_Line("");

        while (true)
        {
            if (!o_File.f_bReadLine(o_Line))
                break;

            const char *szLine = o_Line.c_str();
            sstring     o_Low(szLine + 21);
            sstring     o_High(szLine + 9);

            gs_oIdsToLoad.insert(CUUID(fn_uiHexaToInt(o_High), fn_uiHexaToInt(o_Low)));
        }
    }
    return 0;
}

/* 0x004609E0 */
extern "C" int SND_fn_bUnloadBank(const char *szName)
{
    int bAnswer = 0;

    if (gs_roBanks.f_bDeleteBank(szName))
        bAnswer = 1;
    gs_roSource.f_vClearObjs();
    gs_roSource.f_vClearInfos();
    return bAnswer;
}

/* 0x00460A20 */
extern "C" void SND_fn_vFinishLoad(const char *szName)
{
    CIdObjBank *po_Bank = gs_roBanks.f_poGetBank(szName);

    if (po_Bank)
    {
        for (tdoIds::iterator o_It = gs_oIdsToLoad.begin(); o_It != gs_oIdsToLoad.end(); o_It++)
            po_Bank->f_poLoadIdObj(*o_It);
        gs_oIdsToLoad.clear();
        gs_roSource.f_vClearObjs();
        gs_roSource.f_vClearInfos();
    }
}

/* 0x00460B10 */
extern "C" const char *SND_fn_czGetProjectTitle(void)
{
    return gs_szProjectTitle;
}

/* 0x00460B20 */
extern "C" char *SND_fn_czGetProjectDirectory(void)
{
    return gs_szProjectDirectory;
}

/* 0x00460B30 */
extern "C" void *SND_fn_pstGetBlockEventFromId(unsigned int uiId)
{
    return gs_roIdObjPtrMgr.f_poGetIdObj(CUUID(1, uiId));
}

/* 0x00460B60 */
extern "C" int SND_fn_bLoadBinaryBank(int _iBankNum)
{
    return 0;
}

extern "C" int SND_fn_bUnLoadBinaryBank(int _iBankNum)
{
    return 0;
}

extern "C" int SND_fn_iGetNumberOfEventInBank(int bank)
{
    return 0;
}

extern "C" int SND_fn_iGetNumberOfBanks(void)
{
    return 0;
}

extern "C" int SND_fn_bDesInitDataLoadSnd(void)
{
    return 1;
}
