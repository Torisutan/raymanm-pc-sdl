/* app/Specif/LNX_turns.c -- LAN runs on Linux and macOS. The names stay after a run (Linux: in /dev/shm): who starts the runs removes them
 * before */
#ifndef _WIN32

#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <SDL3/SDL_timer.h>
#include "app/Specif/turns.h"

static sem_t *gs_a_p_stTurn[REGRESS_C_iMaxNet];

SDL_AtomicInt *REGRESS_fn_p_stOpenTurns(unsigned int ulGroup, int iNbNet)
{
    char  szName[40];
    void *p_vShared;
    int   i, iFile;
    struct stat stFile;

    for (i = 0; i < iNbNet; i++)
    {
        sprintf(szName, "/RM_REGRESS_%u_%d", ulGroup, i);
        gs_a_p_stTurn[i] = sem_open(szName, O_CREAT, 0600, 0);
        if (gs_a_p_stTurn[i] == SEM_FAILED)
            return NULL;
    }
    sprintf(szName, "/RM_REGRESS_%u_M", ulGroup);
    iFile = shm_open(szName, O_CREAT | O_RDWR, 0600);
    if (iFile < 0)
        return NULL;
    /* macOS gives it a size only once: another instance may have been first */
    if (ftruncate(iFile, sizeof(SDL_AtomicInt)) != 0 && (fstat(iFile, &stFile) != 0 || stFile.st_size < (off_t)sizeof(SDL_AtomicInt)))
        return NULL;
    p_vShared = mmap(NULL, sizeof(SDL_AtomicInt), PROT_READ | PROT_WRITE, MAP_SHARED, iFile, 0);
    close(iFile);
    return p_vShared == MAP_FAILED ? NULL : (SDL_AtomicInt *)p_vShared;
}

void REGRESS_fn_vGiveTurn(int iNet)
{
    sem_post(gs_a_p_stTurn[iNet]);
}

int REGRESS_fn_bWaitTurn(int iNet, unsigned int ulMilliseconds)
{
#ifdef __APPLE__ /* has no sem_timedwait */
    Uint64 ulEnd = SDL_GetTicks() + ulMilliseconds;

    while (sem_trywait(gs_a_p_stTurn[iNet]) != 0)
    {
        if (SDL_GetTicks() >= ulEnd)
            return 0;
        usleep(20);
    }
#else
    struct timespec stEnd;

    clock_gettime(CLOCK_REALTIME, &stEnd);
    stEnd.tv_sec += ulMilliseconds / 1000;
    while (sem_timedwait(gs_a_p_stTurn[iNet], &stEnd) != 0)
        if (errno != EINTR)
            return 0;
#endif
    return 1;
}

void REGRESS_fn_vDie(void)
{
    _exit(0);
}

#endif
