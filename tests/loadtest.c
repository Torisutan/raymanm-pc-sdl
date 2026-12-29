/*
 * tests/loadtest.c -- the loaders of the modules without the game: loadtest FIX LEVEL (names without extension). In 32 bits a loaded
 * object equals its place in the file but for the pointers, which must lead to what was loaded from the place they name. Prints what
 * differs and how many pointers were followed. tools/loadtest.py runs it over all levels. The exit code is 1 if something differs.
 */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <stdlib.h>
#include "../src/MNC/load/loadobj.c"
#include "COL/Specif/LoadCol.h"
#include "GAM/Specif/LoadGam.h"
#include "GEO/Specif/LoadGeo.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "ISI/Specif/LoadISI.h"

unsigned char IPO_g_ucNumberOfRLITables;

static unsigned char *gs_a_ucReached[2];
static MNC_tdstObject **gs_a_p_stOwner[2];
static unsigned long gs_ulErrors;

/* the memory of the engine */
void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char bTempMalloc) { return malloc(ulSize); }
void HMU_fn_vFree(void *p_vPointer, unsigned char bTempFree) { free(*(void **)p_vPointer); *(void **)p_vPointer = NULL; }
void HMU_fn_vSetMemoriesInBinaryMode(void) {}

void fn_vFileNotFound(char *_szFileName)
{
    printf("no file %s\n", _szFileName);
    exit(2);
}

int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    printf("%s\n", _szText);
    return 0;
}

unsigned long FIL_fn_ulGetFileSize(char *_szFileName)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile(_szFileName, "rb");
    long lSize;

    fseek(p_stFile, 0, SEEK_END);
    lSize = ftell(p_stFile);
    fclose(p_stFile);
    return lSize;
}

static void fn_vError(const char *szWhat, MNC_tdstObject *p_stObject, unsigned long ulOffset)
{
    if (gs_ulErrors++ < 20)
        printf("%s: 0x%lx + 0x%lx of %s at 0x%lx\n", szWhat, ulOffset / p_stObject->p_stLoader->ulSizeInFile, ulOffset % p_stObject->p_stLoader->ulSizeInFile,
            p_stObject->p_stLoader->szName, p_stObject->xAddress);
}

/* a byte that is not 0 in the file, but in the loaded object: padding, or a field that was forgotten */
static void fn_vNotRead(const MNC_tdstLoader *p_stLoader, unsigned long ulOffset)
{
    static struct { const MNC_tdstLoader *p_stLoader; unsigned long ulOffset; } a_stNotRead[1000];
    static unsigned long ulNumber;
    unsigned long i;

    for (i = 0; i < ulNumber; i++)
    {
        if (a_stNotRead[i].p_stLoader == p_stLoader && a_stNotRead[i].ulOffset == ulOffset)
            return;
    }
    if (ulNumber < 1000)
    {
        a_stNotRead[ulNumber].p_stLoader = p_stLoader;
        a_stNotRead[ulNumber++].ulOffset = ulOffset;
    }
    printf("not read: 0x%lx of %s\n", ulOffset, p_stLoader->szName);
}

/* is there an object of this memory from this place */
static int fn_bLoadedFrom(char *p_cObject, MNC_tdxAddress xAddress)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(xAddress);
    unsigned long i;

    for (i = p_stImage->d_ulFirst[xAddress % MNC_C_ulAreaSize / 4]; i != 0; i = p_stImage->d_stObject[i].ulNext)
    {
        if (p_stImage->d_stObject[i].xAddress == xAddress && p_stImage->d_stObject[i].p_cObject == p_cObject)
            return 1;
    }
    return 0;
}

/* memory of the file that is loaded twice at different places: one structure, or a pointer into another one, taken for two */
static void fn_vCheckPlace(MNC_tdstObject *p_stObject)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stObject->xAddress);
    unsigned long ulStart = p_stObject->xAddress % MNC_C_ulAreaSize;
    unsigned long i;
    MNC_tdstObject **p_p_stOwner;
    MNC_tdstObject *p_stOwner;

    for (i = 0; i < p_stObject->lNumber * p_stObject->p_stLoader->ulSizeInFile; i += 4)
    {
        p_p_stOwner = &gs_a_p_stOwner[p_stImage - gs_a_stImage][(ulStart + i) / 4];
        p_stOwner = *p_p_stOwner;
        if (p_stOwner == NULL)
            *p_p_stOwner = p_stObject;
        else if (p_stOwner->p_cObject + (p_stObject->xAddress + i - p_stOwner->xAddress) != p_stObject->p_cObject + i)
        {
            if (gs_ulErrors++ < 20)
                printf("loaded twice: 0x%lx of %s and 0x%lx of %s, 0x%lx\n", i, p_stObject->p_stLoader->szName, p_stObject->xAddress + i - p_stOwner->xAddress,
                    p_stOwner->p_stLoader->szName, p_stObject->xAddress);
            return;
        }
    }
}

static void fn_vCheckObject(MNC_tdstObject *p_stObject)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stObject->xAddress);
    unsigned long ulStart = p_stObject->xAddress % MNC_C_ulAreaSize;
    unsigned long ulSize = p_stObject->lNumber * p_stObject->p_stLoader->ulSizeInFile;
    unsigned long i;
    char *p_cTarget;

    for (i = 0; i < ulSize; i++)
    {
        if (!p_stImage->d_ucIsPointer[(ulStart + i) / 4])
        {
            if (p_stObject->p_cObject[i] == (char)p_stImage->d_ucData[ulStart + i])
                continue;
            if (p_stObject->p_cObject[i] == 0)
                fn_vNotRead(p_stObject->p_stLoader, i % p_stObject->p_stLoader->ulSizeInFile);
            else
                fn_vError("value", p_stObject, i);
        }
        else if ((ulStart + i) % 4 != 0 || i + 4 > ulSize)
            fn_vError("pointer among values", p_stObject, i);
        else
        {
            memcpy(&p_cTarget, p_stObject->p_cObject + i, sizeof(p_cTarget));
            if (p_cTarget == NULL)
                fn_vError("pointer not loaded", p_stObject, i);
            else if (!fn_bLoadedFrom(p_cTarget, fn_ulGet(&p_stImage->d_ucData[ulStart + i])))
                fn_vError("pointer to something else", p_stObject, i);
            else
                gs_a_ucReached[p_stImage - gs_a_stImage][(ulStart + i) / 4] = 1;
            i += 3;
        }
    }
}

static void fn_vLoadRoot(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader)
{
    void *p_vObject;

    MNC_fn_vLoad(&p_vObject, xAddress, p_stLoader, 1);
}

static void fn_vLoadRoots(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader, unsigned long ulNumber)
{
    MNC_tdxAddress xList = MNC_fn_xReadPointer(xAddress);
    unsigned long i;

    for (i = 0; xList != 0 && i < ulNumber; i++)
        fn_vLoadRoot(xList + 4 * i, p_stLoader);
}

/* what the game has in its own variables */
static void fn_vLoadInside(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader)
{
    MNC_fn_vLoadInside(calloc(1, p_stLoader->ulSize), xAddress, p_stLoader, 1);
}

/* the head of a level in the order of PLD_fn_vLoadLevel, what belongs to the modules above */
static void fn_vLoadLevel(MNC_tdxAddress xAddress)
{
    unsigned long i, ulNumber;
    void *p_vViewports;

    xAddress += 0x120;
    ulNumber = 1024 - MNC_fn_ulRead(xAddress);
    for (i = 0; i < ulNumber; i++)
        fn_vLoadRoot(xAddress + 4 + 4 * i, &GLI_g_stLoadTexture);
    xAddress += 4 + 8 * ulNumber;
    fn_vLoadRoot(xAddress, &GLI_g_stLoadTexture);
    IPO_g_ucNumberOfRLITables = MNC_fn_ucRead(xAddress + 0xB1);
    for (i = 0; i < 4; i++)
        fn_vLoadRoot(xAddress + 4 + 4 * i, &HIE_g_stLoadSuperObject);
    fn_vLoadRoot(xAddress + 0x58, &GLI_g_stLoadLight);
    fn_vLoadRoot(xAddress + 0x5C, &HIE_g_stLoadSuperObject);
    fn_vLoadRoot(xAddress + 0x60, &COL_g_stLoadCollideObject);
    fn_vLoadRoot(xAddress + 0x64, &COL_g_stLoadCollideObject);
    MNC_fn_vLoad(&p_vViewports, xAddress + 0x68, &GAM_g_stLoadViewport, 5);
    fn_vLoadInside(xAddress + 0x6C, &GAM_g_stLoadCameraList);
    fn_vLoadInside(xAddress + 0x78, &GAM_g_stLoadFamilyList);
    fn_vLoadInside(xAddress + 0x84, &GAM_g_stLoadAlwaysActiveList);
    fn_vLoadInside(xAddress + 0x90, &GAM_g_stLoadMainCharacterList);
    fn_vLoadRoot(xAddress + 0x9C, &HIE_g_stLoadSuperObject);
    fn_vLoadRoot(xAddress + 0xBC, &COL_g_stLoadCollideObject);
    fn_vLoadRoot(xAddress + 0xC0, &COL_g_stLoadCollideObject);
    ulNumber = MNC_fn_ulRead(xAddress + 0xD8);
    fn_vLoadRoots(xAddress + 0xDC, &GEO_g_stLoadGeometricObject, ulNumber);
    fn_vLoadRoots(xAddress + 0xE0, &ISI_g_stLoadISI, ulNumber);
    fn_vLoadRoots(xAddress + 0xE8, &GLI_g_stLoadMaterial, MNC_fn_ulRead(xAddress + 0xE4));
    fn_vLoadInside(xAddress + 0x34, &GAM_g_stLoadObjectType);
    /* the last is filled first: the always objects are lists, and others point to single ones of them */
    fn_vLoadInside(xAddress + 0x18, &GAM_g_stLoadAlways);
}

int main(int argc, char **argv)
{
    unsigned long i, ulReached, ulPointers;
    long lArea;

    if (argc != 3)
        return 2;
    for (lArea = 0; lArea < 2; lArea++)
    {
        if (MNC_fn_xOpenImage(argv[1 + lArea], lArea) == 0)
            return 2;
        gs_a_p_stOwner[lArea] = (MNC_tdstObject **)calloc(gs_a_stImage[lArea].ulSize / 4 + 1, sizeof(MNC_tdstObject *));
        gs_a_ucReached[lArea] = (unsigned char *)calloc(1, gs_a_stImage[lArea].ulSize / 4 + 1);
    }
    fn_vLoadLevel(2 * MNC_C_ulAreaSize);
    MNC_fn_vFinishLoad();
    for (lArea = 0; lArea < 2; lArea++)
    {
        for (i = 1; i < gs_a_stImage[lArea].ulNbObjects; i++)
        {
            fn_vCheckPlace(&gs_a_stImage[lArea].d_stObject[i]);
            fn_vCheckObject(&gs_a_stImage[lArea].d_stObject[i]);
        }
        ulReached = ulPointers = 0;
        for (i = 0; i <= gs_a_stImage[lArea].ulSize / 4; i++)
            ulReached += gs_a_ucReached[lArea][i], ulPointers += gs_a_stImage[lArea].d_ucIsPointer[i];
        printf("area %ld: %lu objects, %lu of %lu pointers\n", lArea, gs_a_stImage[lArea].ulNbObjects, ulReached, ulPointers);
    }
    for (lArea = 0; lArea < 2; lArea++)
    {
        MNC_fn_vCloseImage(lArea);
        free(gs_a_ucReached[lArea]);
        free(gs_a_p_stOwner[lArea]);
    }
    printf("%lu errors\n", gs_ulErrors);
    return gs_ulErrors != 0;
}
