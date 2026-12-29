#include "NET/netshared.hpp"
#include "NET/netserverway.hpp"
#include <malloc.h>
#include "GAM/GameITF.h"
#include "NET/netmenu.h"
#include "NET/netsession.h"

extern "C" long FUN_0049C9F0(long lPlayer);
extern "C" long FUN_0049B680(void);

#define M_poGetShared(hPerso) ((CUnknown004A2C40 *)((hPerso)->hLinkedObject.p_stCharacter->h_Unknown_2C->hUnknown14))

static tdstUnknown0049B360 DAT_00627578(255);
CUnknown00598678 *DAT_0062757C = NULL;
unsigned long DAT_00627580;

/* 0x0049B370 */
extern "C" long FUN_0049B370(void)
{
    FUN_0049CDA0();
    return 1;
}

/* 0x0049B380 */
extern "C" void FUN_0049B380(long lMode)
{
    FUN_0049CFD0()->FUN_0049D0E0(lMode);
}

/* 0x0049B3A0 */
extern "C" void FUN_0049B3A0(char *szText)
{
    ((CUnknown0049F290 *)DAT_006276AC)->FUN_0049F5D0();
    ((CUnknown0049F290 *)DAT_006276AC)->FUN_0049F760();
    ((CUnknown0049F290 *)DAT_006276AC)->m_oUnknown20 = szText;
}

/* 0x0049B430 */
extern "C" long FUN_0049B430(void)
{
    return ((CUnknown0049F290 *)DAT_006276AC)->m_oGames.size();
}

/* 0x0049B450 */
extern "C" void FUN_0049B450(char *szText)
{
    if (FUN_0049B660() == 3)
        FUN_0049CFD0()->FUN_0049D0A0(szText);
}

/* 0x0049B470 */
extern "C" long FUN_0049B470(long lGame)
{
    if (FUN_0049B660() == 3 && lGame < (long)((CUnknown0049F290 *)DAT_006276AC)->m_oGames.size())
    {
        CUnknown0049FD40 *po_Game = ((CUnknown0049F290 *)DAT_006276AC)->m_oGames[lGame];

        if (po_Game)
        {
            FUN_0049CFD0()->FUN_0049D0C0(0);
            FUN_0049CFD0()->FUN_0049DB10(1);
            FUN_0049CFD0()->FUN_0049D030(po_Game->f_szUnknown14());
            FUN_0049CFD0()->FUN_004A5EA0(po_Game->m_iUnknown2C);
            FUN_0049CFD0()->FUN_0049D070(po_Game->m_iUnknownC);
            if (FUN_0049B680())
                return 1;
        }
    }
    return 0;
}

/* 0x0049B500 */
extern "C" long FUN_0049B500(char *szText1, char *szText2, long lNbPlayers)
{
    if (FUN_0049B660() == 3)
    {
        FUN_0049CFD0()->FUN_0049D070((char)lNbPlayers);
        FUN_0049CFD0()->FUN_0049D0C0(1);
        FUN_0049CFD0()->FUN_0049DB10(1);
        if (FUN_0049B680())
        {
            ((CUnknown0049F290 *)DAT_006276AC)->m_iUnknown10 = ((CUnknown00598630 *)DAT_0062757C->m_poWay)->m_iPort;
            ((CUnknown0049F290 *)DAT_006276AC)->m_bUnknown50 = true;
            ((CUnknown0049F290 *)DAT_006276AC)->FUN_0049F820(szText1, szText2, (unsigned char)lNbPlayers);
            return 1;
        }
    }
    return 0;
}

/* 0x0049B590 */
extern "C" long FUN_0049B590(void)
{
    if (FUN_0049B660() == 3)
        return ((CUnknown0049F290 *)DAT_006276AC)->FUN_0049F800();
    return 0;
}

/* 0x0049B5B0 */
extern "C" void FUN_0049B5B0(char *szText1, char *szText2)
{
    if (FUN_0049B660() == 3)
        ((CUnknown0049F290 *)DAT_006276AC)->FUN_0049F930(szText1, szText2);
}

/* 0x0049B5D0 */
extern "C" long FUN_0049B5D0(long lGame, char *szName, char *szValue)
{
    if (FUN_0049B660() == 3 && lGame < (long)((CUnknown0049F290 *)DAT_006276AC)->m_oGames.size())
    {
        CUnknown0049FD40 *po_Game = ((CUnknown0049F290 *)DAT_006276AC)->m_oGames[lGame];

        if (po_Game)
        {
            tdNetString oValue;

            if (po_Game->FUN_0049FD40(szName, oValue))
            {
                strcpy(szValue, oValue.c_str());
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0049B660 */
extern "C" long FUN_0049B660(void)
{
    if (FUN_0049CFD0())
        return FUN_0049CFD0()->FUN_0049D0D0();
    return 0;
}

/* 0x0049B680 */
extern "C" long FUN_0049B680(void)
{
    return FUN_0049CFD0()->FUN_0049D210(1);
}

/* 0x0049B6A0 */
extern "C" void FUN_0049B6A0(void)
{
    unsigned long ulTime = FUN_005426A0();

    if (DAT_006276AC)
    {
        DAT_006276AC->fv_vUnknown4();
        if (DAT_0062757C && DAT_0062757C->m_iState == 3)
        {
            if (DAT_00627580 == 0)
            {
                DAT_0062757C->fv_vUnknown34(ulTime, true);
                DAT_00627580 = FUN_0049CFD0()->FUN_0049D020();
            }
            else
            {
                DAT_0062757C->fv_vUnknown34(ulTime, false);
                DAT_00627580--;
            }
        }
    }
}

/* 0x0049B700 */
extern "C" void FUN_0049B700(void)
{
    FUN_0049CFD0()->FUN_0049DAC0();
}

/* Rayman Arena, 0x004B4410: whether all players are ready, without a session always */
extern "C" long NET_fn_bIsEveryoneReady(void)
{
    return DAT_0062757C == NULL;
}

/* 0x0049B710 */
extern "C" long FUN_0049B710(void)
{
    if (DAT_0062757C)
        return DAT_0062757C->fv_lUnknown10();
    return 0;
}

/* 0x0049B730 */
extern "C" long FUN_0049B730(void)
{
    if (!DAT_0062757C)
        return 0;
    return DAT_0062757C->fv_lUnknown14();
}

/* 0x0049B750 */
extern "C" long FUN_0049B750(HIE_tdstSuperObject *hPerso)
{
    if (DAT_0062757C && DAT_006276B0)
        return DAT_006276B0->FUN_004A1720(hPerso);
    return 0;
}

inline bool fn_bUnknownInlined(void)
{
    return DAT_0062757C && DAT_006276B0;
}

inline CUnknown004A1580 *fn_poUnknownInlined(void)
{
    if (DAT_0062757C)
        return DAT_006276B0;
    return NULL;
}

/* 0x0049B780 */
extern "C" void FUN_0049B780(HIE_tdstSuperObject *hPerso)
{
    fn_poUnknownInlined()->FUN_004A1B50(hPerso);
}

/* 0x0049B7A0 */
extern "C" void FUN_0049B7A0(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, unsigned short uwValue)
{
    CUnknown004A2060 *po_Var = fn_poUnknownInlined()->FUN_004A1A70(hPerso, ucVarId);

    if (po_Var)
        po_Var->m_bUnknown21 = uwValue > 0;
}

/* 0x0049B7E0 */
extern "C" void FUN_0049B7E0(HIE_tdstSuperObject *hPerso, void *p_vVar)
{
    fn_poUnknownInlined()->FUN_004A1A00(hPerso, (CUnknown004A2060 *)p_vVar);
}

/* 0x0049B810 */
extern "C" void *FUN_0049B810(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stUnknown)
{
    return new CUnknown004A24D0(ucVarId, p_stPosition, p_stSpeed, p_stUnknown);
}

/* 0x0049B840 */
extern "C" void FUN_0049B840(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, long lValue)
{
    if (hPerso)
    {
        CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

        if (po_Shared)
        {
            CUnknown004A24D0 *po_Var = po_Shared->FUN_004A2E90(ucVarId);

            if (po_Var)
                po_Var->FUN_004A2580((unsigned char)lValue);
        }
    }
}

/* 0x0049C7F0 */
extern "C" long FUN_0049C7F0(HIE_tdstSuperObject *hPerso)
{
    if (!fn_bUnknownInlined())
        return 1;

    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->m_iState;
    return 0;
}

/* 0x0049C820 */
extern "C" void FUN_0049C820(CUnknown004A2F40 *po_Shared, unsigned long ulRank)
{
    if (po_Shared)
    {
        po_Shared->m_lAlways = ulRank;
        po_Shared->FUN_004A2F20();
    }
}

/* 0x0049C840 */
extern "C" long FUN_0049C840(HIE_tdstSuperObject *hPerso)
{
    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
    {
        bool bResult = po_Shared->m_bUnknown28;

        po_Shared->m_bUnknown28 = false;
        return bResult;
    }
    return 1;
}

/* 0x0049C870 */
extern "C" long FUN_0049C870(HIE_tdstSuperObject *hPerso, long lVarId)
{
    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->FUN_004A2D50(lVarId);
    return 1;
}

/* 0x0049C8A0 */
extern "C" void FUN_0049C8A0(HIE_tdstSuperObject *hPerso)
{
    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared && po_Shared->m_iState == 3)
        po_Shared->FUN_005455D0();
}

/* 0x0049C8C0 */
extern "C" void FUN_0049C8C0(HIE_tdstSuperObject *hPerso)
{
    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared && po_Shared->m_iState == 1)
        po_Shared->FUN_00545660();
}

/* 0x0049C8E0 */
extern "C" long FUN_0049C8E0(HIE_tdstSuperObject *hPerso)
{
    CUnknown004A2C40 *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->m_ulTime;
    return 0;
}

/* 0x0049C900 */
extern "C" long FUN_0049C900(void)
{
    if (DAT_0062757C)
        return DAT_0062757C->fv_lUnknown38();
    /* as Rayman Arena: Rayman M took clock(), which runs on in a pause */
    return g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

/* 0x0049C920 */
extern "C" void FUN_0049c920(char *szText)
{
    if (DAT_006276B4)
        DAT_006276B4->fv_vUnknown10(szText);
}

/* 0x0049C940 */
extern "C" void FUN_0049c940(HIE_tdstSuperObject *hPerso, long bUnknown)
{
    if (DAT_0062757C && DAT_006276B0)
        DAT_006276B0->FUN_004A1D00(hPerso, bUnknown != 0);
}

/* 0x0049C970 */
extern "C" long FUN_0049C970(void)
{
    if (DAT_0062757C)
        return DAT_0062757C->m_iState;
    return 0;
}

/* 0x0049C980 */
extern "C" long FUN_0049C980(void)
{
    if (DAT_0062757C)
        return DAT_0062757C->fv_lUnknown28();
    return 0;
}

/* 0x0049C9A0 */
extern "C" char FUN_0049C9A0(unsigned char ucPlayer)
{
    long lPlayer = FUN_0049C9F0(ucPlayer);

    if (!lPlayer)
        return 0;
    if (lPlayer == (unsigned char)DAT_0062757C->fv_lUnknown10())
        return 1;
    return DAT_0062757C->fv_bUnknownC(lPlayer);
}

/* 0x0049C9F0 */
extern "C" long FUN_0049C9F0(long lPlayer)
{
    if (!DAT_0062757C)
        return 0;
    if (lPlayer == DAT_0062757C->fv_lUnknown14())
        return DAT_0062757C->fv_lUnknown10();
    return DAT_0062757C->fv_lUnknown20(lPlayer);
}

/* 0x0049CA20 */
extern "C" char *FUN_0049CA20(unsigned char ucPlayer)
{
    if (!DAT_0062757C)
        return "< Unknown >";

    long lPlayer = FUN_0049C9F0(ucPlayer);

    if (!lPlayer)
        return "< Unknown >";
    if (lPlayer == (unsigned char)DAT_0062757C->fv_lUnknown10())
    {
        if (!FUN_0049CFD0())
            return "< Unknown >";
        return FUN_0049CFD0()->FUN_0049D090();
    }
    if (!DAT_0062757C->fv_bUnknownC(lPlayer))
        return "< Unknown >";
    CUnknown005984E0 *po_Player = DAT_0062757C->fv_poUnknown8(lPlayer);

    return (char *)po_Player->m_oName.c_str();
}

/* 0x0049CAB0 */
extern "C" long FUN_0049CAB0(void)
{
    if (FUN_0049CFD0())
        return FUN_0049CFD0()->FUN_0049D080();
    return 0;
}

/* 0x0049CAD0 */
extern "C" float FUN_0049CAD0(void)
{
    if (!DAT_0062757C)
        return 0.0f;
    return (double)((CUnknown00598480 *)DAT_0062757C)->FUN_005426B0();
}

/* 0x0049CAF0 */
extern "C" char FUN_0049CAF0(void)
{
    if (!DAT_0062757C)
        return 0;
    return (char)((CUnknown00598480 *)DAT_0062757C)->FUN_00542730();
}

/* 0x0049CB10 */
extern "C" float FUN_0049CB10(void)
{
    if (!DAT_0062757C)
        return 0.0f;
    return (double)((CUnknown00598480 *)DAT_0062757C)->FUN_00542780();
}

/* 0x0049CB30. The memory of the network code; not the engine's, whose blocks go with a level: a session stays. */
extern "C" void *FUN_0049CB30(size_t uiSize)
{
    return malloc(uiSize);
}

/* 0x0049CB70 */
extern "C" void FUN_0049CB70(void *p_vMem)
{
    free(p_vMem);
}
