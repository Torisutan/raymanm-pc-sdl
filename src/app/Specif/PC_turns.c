/* app/Specif/PC_turns.c -- LAN runs on Windows */
#ifdef _WIN32

#include <windows.h>
#include <stdio.h>
#include "app/Specif/turns.h"

static HANDLE gs_a_hTurn[REGRESS_C_iMaxNet];

SDL_AtomicInt *REGRESS_fn_p_stOpenTurns(unsigned long ulGroup, int iNbNet)
{
    char   szName[40];
    HANDLE hMap;
    int    i;

    for (i = 0; i < iNbNet; i++)
    {
        sprintf(szName, "RM_REGRESS_%lu_%d", ulGroup, i);
        gs_a_hTurn[i] = CreateSemaphoreA(NULL, 0, 1000, szName);
        if (gs_a_hTurn[i] == NULL)
            return NULL;
    }
    sprintf(szName, "RM_REGRESS_%lu_M", ulGroup);
    hMap = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(SDL_AtomicInt), szName);
    return hMap == NULL ? NULL : (SDL_AtomicInt *)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, sizeof(SDL_AtomicInt));
}

void REGRESS_fn_vGiveTurn(int iNet)
{
    ReleaseSemaphore(gs_a_hTurn[iNet], 1, NULL);
}

int REGRESS_fn_bWaitTurn(int iNet, unsigned long ulMilliseconds)
{
    return WaitForSingleObject(gs_a_hTurn[iNet], ulMilliseconds) == WAIT_OBJECT_0;
}

void REGRESS_fn_vDie(void)
{
    TerminateProcess(GetCurrentProcess(), 0);
}

#endif
