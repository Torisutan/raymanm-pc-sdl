/*
 * tests/loadtest.c -- the loaders of the modules without the game: loadtest FIX LEVEL (names without extension). In 32 bits a loaded
 * object equals its place in the file but for the pointers, which must lead to what was loaded from the place they name, and for what
 * Rayman Arena stores in another way (the edition is that of the data in the working directory). In 64 bits the places are others:
 * each pointer of the file must be somewhere in the object, and objects without pointers equal their place in the file. Prints what
 * differs and how many pointers were followed. tools/loadtest.py runs it over all levels. The exit code is 1 if something differs.
 */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <stdlib.h>
#include "../src/MNC/load/loadobj.c"
#include "AI.h"
#include "AI/StrIntel.h"
#include "AI/Specif/ConvEdit.h"
#include "COL/Specif/LoadCol.h"
#include "FON/Specif/LoadFon.h"
#include "GAM/Specif/LoadAnim.h"
#include "GAM/Specif/LoadCine.h"
#include "GAM/Specif/LoadGam.h"
#include "GAM/Specif/LoadObj.h"
#include "GAM/Edition.h"
#include "GAM/Actions/3dData.h"
#include "GEO/Specif/LoadGeo.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "IPT/Specif/LoadIPT.h"
#include "ISI/Specif/LoadISI.h"
#include "RND/Specif/LoadRnd.h"
#include "SAI/Specif/LoadSAI.h"
#include "SND/Specif/LoadSnd.h"
#include "VID/Specif/LoadVid.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

unsigned char IPO_g_ucNumberOfRLITables;
tdstStackInfos g_tdstStackInfos[100][13];
void *g_ax_pA3dGENERAL[100], *g_ax_pVectors[100], *g_ax_pQuaternions[100], *g_ax_pHierarchies[100], *g_ax_pNTTO[100], *g_ax_pOnlyFrames[100],
    *g_ax_pChannels[100], *g_ax_pFramesNumOfNTTO[100], *g_ax_pFramesKFIndex[100], *g_ax_pKeyFrames[100], *g_ax_pEvents[100], *g_ax_pMorphData[100],
    *g_ax_pDeformations[100];

static unsigned char *gs_a_ucReached[MNC_C_lNbAreas];
static MNC_tdstObject **gs_a_p_stOwner[MNC_C_lNbAreas];
static unsigned int gs_ulErrors;
static unsigned int gs_ulNbObjectsInFix;
static MNC_tdxAddress gs_a_xEvents[2];

/* no sound: the numbers of the events stay */
void *SND_fn_pstGetBlockEventFromId(unsigned int uiId) { return (void *)(size_t)uiId; }

/* the memory of the engine */
void *HMU_fn_p_vMalloc(unsigned int ulSize, unsigned char bTempMalloc) { return malloc(ulSize); }
void HMU_fn_vFree(void *p_vPointer, unsigned char bTempFree) { free(*(void **)p_vPointer); *(void **)p_vPointer = NULL; }
void HMU_fn_vSetMemoriesInBinaryMode(void) {}
void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber) {}
unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void) { return 0; }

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

unsigned int FIL_fn_ulGetFileSize(char *_szFileName)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile(_szFileName, "rb");
    int lSize;

    fseek(p_stFile, 0, SEEK_END);
    lSize = ftell(p_stFile);
    fclose(p_stFile);
    return lSize;
}

static void fn_vError(const char *szWhat, MNC_tdstObject *p_stObject, unsigned int ulOffset)
{
    if (gs_ulErrors++ < 20)
        printf("%s: 0x%x + 0x%x of %s at 0x%x\n", szWhat, ulOffset / p_stObject->p_stLoader->ulSizeInFile, ulOffset % p_stObject->p_stLoader->ulSizeInFile,
            p_stObject->p_stLoader->szName, p_stObject->xAddress);
}

/* a byte that is not 0 in the file, but in the loaded object: padding, or a field that was forgotten */
static void fn_vNotRead(const MNC_tdstLoader *p_stLoader, unsigned int ulOffset)
{
    static struct { const MNC_tdstLoader *p_stLoader; unsigned int ulOffset; } a_stNotRead[1000];
    static unsigned int ulNumber;
    unsigned int i;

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
    printf("not read: 0x%x of %s\n", ulOffset, p_stLoader->szName);
}

/* is there an object of this memory from this place */
static int fn_bLoadedFrom(char *p_cObject, MNC_tdxAddress xAddress)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(xAddress);
    unsigned int i;

    for (i = p_stImage->d_ulFirst[xAddress % MNC_C_ulAreaSize / 4]; i != 0; i = p_stImage->d_stObject[i].ulNext)
    {
        if (p_stImage->d_stObject[i].xAddress == xAddress && p_stImage->d_stObject[i].p_cObject == p_cObject)
            return 1;
    }
    return 0;
}

/* where a byte of the file stands in the object; -1: nowhere, the object has nothing or something else for it */
static int fn_lPlaceInObject(const MNC_tdstLoader *p_stLoader, int lOffset)
{
    int lElement = lOffset / p_stLoader->ulSizeInFile;
    static const char a_cKeyFrame[] = { 0x10, 0x12, 0x14, 0x16, 0x18, 0x1A, 0x22 };

    lOffset %= p_stLoader->ulSizeInFile;
    if (GAM_g_eEdition != GAM_eRaymanArena)
    {
        /* the forced frame is whole there: fn_bSameForcedFrame */
        if (strcmp(p_stLoader->szName, "tdst3dData") == 0 && lOffset >= 0x8C)
            lOffset = lOffset < 0x8E ? -1 : lOffset < 0x90 ? lOffset + 2 : lOffset + 4;
    }
    else if (strcmp(p_stLoader->szName, "GEO_tdstGeometricObject") == 0 && lOffset >= 0x0C)
        lOffset = lOffset < 0x10 ? -1 : lOffset - 4;
    else if (strcmp(p_stLoader->szName, "tdst3dData") == 0 && lOffset >= 0x92 && lOffset < 0x94)
        lOffset = -1;
    else if (strcmp(p_stLoader->szName, "tdstFileKeyFrame") == 0)
        lOffset = a_cKeyFrame[lOffset / 2] + lOffset % 2;
    return lOffset < 0 ? -1 : lElement * p_stLoader->ulSize + lOffset;
}

/* memory of the file that is loaded twice at different places: one structure, or a pointer into another one, taken for two */
static void fn_vCheckPlace(MNC_tdstObject *p_stObject)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stObject->xAddress);
    unsigned int ulStart = p_stObject->xAddress % MNC_C_ulAreaSize;
    unsigned int i;
    MNC_tdstObject **p_p_stOwner;
    MNC_tdstObject *p_stOwner;

    for (i = 0; i < p_stObject->lNumber * p_stObject->p_stLoader->ulSizeInFile; i += 4)
    {
        p_p_stOwner = &gs_a_p_stOwner[p_stImage - gs_a_stImage][(ulStart + i) / 4];
        p_stOwner = *p_p_stOwner;
        if (p_stOwner == NULL)
            *p_p_stOwner = p_stObject;
        else if (fn_lPlaceInObject(p_stObject->p_stLoader, i) >= 0
            && p_stOwner->p_cObject + fn_lPlaceInObject(p_stOwner->p_stLoader, p_stObject->xAddress + i - p_stOwner->xAddress) != p_stObject->p_cObject + fn_lPlaceInObject(p_stObject->p_stLoader, i))
        {
            if (gs_ulErrors++ < 20)
                printf("loaded twice: 0x%x of %s and 0x%x of %s, 0x%x\n", i, p_stObject->p_stLoader->szName, p_stObject->xAddress + i - p_stOwner->xAddress,
                    p_stOwner->p_stLoader->szName, p_stObject->xAddress);
            return;
        }
    }
}

/* the number of a command is the edition's, in the object the engine's */
static int fn_bSameNumber(tdstNodeInterpret *p_stNode, MNC_tdxAddress xAddress)
{
    switch (p_stNode->eType)
    {
    case E_ti_Condition:
        return p_stNode->uId.eCondId == fn_eGetConditionOfEdition(MNC_fn_ulRead(xAddress));
    case E_ti_Function:
        return p_stNode->uId.eFuncId == fn_eGetFunctionOfEdition(MNC_fn_ulRead(xAddress));
    case E_ti_Procedure:
        return p_stNode->uId.eProcedureId == fn_eGetProcedureOfEdition(MNC_fn_ulRead(xAddress));
    default:
        return p_stNode->uParam.lValue == MNC_fn_lRead(xAddress);
    }
}

/* the forced frame of Rayman M is whole in the file, in the object a real number */
static int fn_bSameForcedFrame(struct tdst3dData_ *p_st3dData, MNC_tdxAddress xAddress)
{
    return p_st3dData->xForcedFrame == MNC_fn_uwRead(xAddress + 0x8C);
}

/* with longer pointers the fields stand elsewhere */
static void fn_vCheckWideObject(MNC_tdstObject *p_stObject)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stObject->xAddress);
    unsigned int ulStart = p_stObject->xAddress % MNC_C_ulAreaSize;
    unsigned int ulSize = p_stObject->lNumber * p_stObject->p_stLoader->ulSize;
    unsigned int i, j;
    char *p_cTarget;

    for (i = 0; i + 4 <= p_stObject->lNumber * p_stObject->p_stLoader->ulSizeInFile; i += 4)
    {
        if (!p_stImage->d_ucIsPointer[(ulStart + i) / 4])
            continue;
        for (j = 0; j + sizeof(p_cTarget) <= ulSize; j += sizeof(p_cTarget))
        {
            memcpy(&p_cTarget, p_stObject->p_cObject + j, sizeof(p_cTarget));
            if (p_cTarget != NULL && fn_bLoadedFrom(p_cTarget, fn_ulGet(&p_stImage->d_ucData[ulStart + i])))
                break;
        }
        if (j + sizeof(p_cTarget) > ulSize)
            fn_vError("pointer not loaded", p_stObject, i);
        else
            gs_a_ucReached[p_stImage - gs_a_stImage][(ulStart + i) / 4] = 1;
    }
}

static void fn_vCheckObject(MNC_tdstObject *p_stObject)
{
    int lPlace;
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stObject->xAddress);
    unsigned int ulStart = p_stObject->xAddress % MNC_C_ulAreaSize;
    unsigned int ulSize = p_stObject->lNumber * p_stObject->p_stLoader->ulSizeInFile;
    unsigned int i;
    char *p_cTarget;

    if (GAM_g_eEdition != GAM_eRaymanArena && strcmp(p_stObject->p_stLoader->szName, "tdst3dData") == 0
        && !fn_bSameForcedFrame((struct tdst3dData_ *)p_stObject->p_cObject, p_stObject->xAddress))
        fn_vError("forced frame", p_stObject, 0x8C);
    for (i = 0; i < ulSize; i++)
    {
        lPlace = fn_lPlaceInObject(p_stObject->p_stLoader, i);
        /* the places of the variables of scripts, whose memory holds pointers */
        if (sizeof(void *) != 4 && i % 0x10 < 4 && strcmp(p_stObject->p_stLoader->szName, "tdstDsgVarInfo") == 0)
        {
            if (i % 0x10 == 0 && *(unsigned int *)(p_stObject->p_cObject + lPlace) != MNC_fn_ulRead(p_stObject->xAddress + i) * (sizeof(void *) / 4))
                fn_vError("place of a variable", p_stObject, i);
            continue;
        }
        if (lPlace == -1)
            continue;
        if (strcmp(p_stObject->p_stLoader->szName, "tdstNodeInterpret") == 0 && i % 8 < 4 && !p_stImage->d_ucIsPointer[(ulStart + i) / 4])
        {
            if (i % 8 == 0 && !fn_bSameNumber((tdstNodeInterpret *)(p_stObject->p_cObject + i), p_stObject->xAddress + i))
                fn_vError("number of a command", p_stObject, i);
            continue;
        }
        if (!p_stImage->d_ucIsPointer[(ulStart + i) / 4])
        {
            if (p_stObject->p_cObject[lPlace] == (char)p_stImage->d_ucData[ulStart + i])
                continue;
            if (p_stObject->p_cObject[lPlace] == 0)
                fn_vNotRead(p_stObject->p_stLoader, i % p_stObject->p_stLoader->ulSizeInFile);
            else
                fn_vError("value", p_stObject, i);
        }
        else if ((ulStart + i) % 4 != 0 || i + 4 > ulSize)
            fn_vError("pointer among values", p_stObject, i);
        else
        {
            memcpy(&p_cTarget, p_stObject->p_cObject + lPlace, sizeof(p_cTarget));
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

/* a pointer of the head: the game has what it leads to in a variable of its own */
static MNC_tdxAddress fn_xFollow(MNC_tdxAddress xAddress)
{
    gs_a_ucReached[xAddress / MNC_C_ulAreaSize - 1][xAddress % MNC_C_ulAreaSize / 4] = 1;
    return MNC_fn_xReadPointer(xAddress);
}

static void fn_vLoadList(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader, int lNumber)
{
    void *p_vObject;

    if (fn_xFollow(xAddress) != 0)
        MNC_fn_vLoad(&p_vObject, xAddress, p_stLoader, lNumber);
}

static void fn_vLoadRoot(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader)
{
    fn_vLoadList(xAddress, p_stLoader, 1);
}

static void fn_vLoadRoots(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader, unsigned int ulNumber)
{
    MNC_tdxAddress xList = fn_xFollow(xAddress);
    unsigned int i;

    for (i = 0; xList != 0 && i < ulNumber; i++)
        fn_vLoadRoot(xList + 4 * i, p_stLoader);
}

/* what the game has in its own variables */
static void fn_vLoadInside(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader)
{
    MNC_fn_vLoadInside(calloc(1, p_stLoader->ulSize), xAddress, p_stLoader, 1);
}

/* the last key has the number 0xFFFF */
static void fn_vLoadKeys(MNC_tdxAddress xAddress)
{
    MNC_tdxAddress xKey = MNC_fn_xReadPointer(xAddress);
    int lNumber = 0;

    while (xKey != 0 && MNC_fn_uwRead(xKey + 12 * lNumber++) != 0xFFFF)
        ;
    fn_vLoadList(xAddress, &IPT_g_stLoadKeyAndPadDefine, lNumber);
}

/* the banks: in the areas behind the pointer that ends their head, in the file of a family behind its first */
static void fn_vLoadBanks(MNC_tdxAddress xBanks, int iStartBank, int iNumberOfBanks)
{
    int i;

    GAM_fn_vLoadAnimationsBanks(xBanks, iStartBank, iNumberOfBanks);
    /* the pointers to the lists stand behind the table */
    for (i = 0; i < 13 * iNumberOfBanks; i++)
        fn_xFollow(xBanks + 0x104 * iNumberOfBanks + 4 * i);
}

/* the table with the places of the sound events: the loaders have to know them all without it, and no other */
static void fn_vCheckEvents(MNC_tdxAddress xAddress)
{
    MNC_tdxAddress xArea = xAddress - xAddress % MNC_C_ulAreaSize;
    MNC_tdxAddress xTable = fn_xFollow(xAddress + 4);
    unsigned int ulNumber = xTable != 0 ? MNC_fn_ulRead(xAddress) : 0;
    MNC_tdstImage *p_stImage = fn_p_stImage(xAddress);
    unsigned int i, ulLoaded = 0;

    for (i = 0; i < ulNumber; i++)
    {
        if (fn_p_stFind(xArea + MNC_fn_ulRead(xTable + 4 * i), &SND_g_stLoadBlockEvent) == NULL && gs_ulErrors++ < 20)
            printf("not known as a sound event: 0x%x\n", xArea + MNC_fn_ulRead(xTable + 4 * i));
    }
    for (i = 1; i < p_stImage->ulNbObjects; i++)
        ulLoaded += p_stImage->d_stObject[i].p_stLoader == &SND_g_stLoadBlockEvent;
    if (ulLoaded != ulNumber && gs_ulErrors++ < 20)
        printf("%u sound events, %u in the table\n", ulLoaded, ulNumber);
}

/* the head of the fixed area in the order of PLD_fn_vLoadFix */
static void fn_vLoadFix(MNC_tdxAddress xAddress)
{
    unsigned int i, ulNumber;
    unsigned char ucNbFontBitmap, ucNbFont;

    /* the game does not use this one */
    fn_xFollow(xAddress + 0x18);
    xAddress += 0x1C;
    fn_vLoadInside(xAddress, &FON_g_stLoadGeneral);
    xAddress += 0x14;
    /* names of the levels and demos */
    xAddress += 8 + 24 * MNC_fn_ucRead(xAddress + 4) + 30 * MNC_fn_ucRead(xAddress) + 90;
    xAddress += 4 - (xAddress & 3);
    fn_vLoadList(xAddress + 4, &MNC_g_stLoadBytes, 40 * MNC_fn_ucRead(xAddress));
    xAddress += 8;
    ulNumber = MNC_fn_ulRead(xAddress);
    for (i = 0; i < ulNumber; i++)
        fn_vLoadRoot(xAddress + 4 + 4 * i, &GLI_g_stLoadTexture);
    xAddress += 4 + 8 * ulNumber;
    fn_vLoadInside(xAddress, &IPT_g_stLoadInput);
    xAddress += 0x1ADC;
    fn_vLoadKeys(xAddress);
    xAddress += 4;
    fn_vLoadInside(xAddress, &GAM_g_stLoadEntryActions);
    xAddress += 0xDC;
    gs_ulNbObjectsInFix = MNC_fn_ulRead(xAddress);
    for (i = 0; i < gs_ulNbObjectsInFix; i++)
        fn_vLoadRoot(xAddress + 4 + 4 * i, &GAM_g_stLoadEngineObject);
    xAddress += 4 + 4 * gs_ulNbObjectsInFix;
    fn_vLoadInside(xAddress, &RND_g_stLoadRandom);
    xAddress += 0xDC;
    gs_a_xEvents[0] = xAddress;
    xAddress += 8;
    ucNbFontBitmap = MNC_fn_ucRead(xAddress);
    ucNbFont = MNC_fn_ucRead(xAddress + 1);
    xAddress = (xAddress + 2 + 0x12B2 * ucNbFont + 3) & ~3U;
    for (i = 0; i < ucNbFontBitmap; i++)
        fn_vLoadRoot(xAddress + 4 * i, &GLI_g_stLoadTexture);
    xAddress += 4 * ucNbFontBitmap;
    fn_vLoadInside(xAddress, &VID_g_stLoadGeneral);
    fn_vLoadBanks(fn_xFollow(xAddress + 0x18), 0, 1);
}

/* the head of a level in the order of PLD_fn_vLoadLevel */
static void fn_vLoadLevel(MNC_tdxAddress xAddress)
{
    unsigned int i, ulNumber;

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
    fn_vLoadList(xAddress + 0x68, &GAM_g_stLoadViewport, 5);
    fn_vLoadInside(xAddress + 0x6C, &GAM_g_stLoadCameraList);
    fn_vLoadInside(xAddress + 0x78, &GAM_g_stLoadFamilyList);
    fn_vLoadInside(xAddress + 0x84, &GAM_g_stLoadAlwaysActiveList);
    fn_vLoadInside(xAddress + 0x90, &GAM_g_stLoadMainCharacterList);
    fn_vLoadRoot(xAddress + 0x9C, &HIE_g_stLoadSuperObject);
    fn_vLoadRoot(xAddress + 0xAC, &GAM_g_stLoadCineManager);
    fn_vLoadRoot(xAddress + 0xBC, &COL_g_stLoadCollideObject);
    fn_vLoadRoot(xAddress + 0xC0, &COL_g_stLoadCollideObject);
    ulNumber = MNC_fn_ulRead(xAddress + 0xD8);
    fn_vLoadList(xAddress + 0xB4, &MNC_g_stLoadFloats, MNC_fn_lRead(xAddress + 0xB8));
    gs_a_xEvents[1] = xAddress + 0xC8;
    fn_vLoadInside(xAddress + 0xD0, &SAI_g_stLoadInternalStructure);
    fn_vLoadRoots(xAddress + 0xDC, &GEO_g_a_stLoadGeometricObject[GAM_g_eEdition], ulNumber);
    fn_vLoadRoots(xAddress + 0xE0, &ISI_g_stLoadISI, ulNumber);
    fn_vLoadRoots(xAddress + 0xE8, &GLI_g_stLoadMaterial, MNC_fn_ulRead(xAddress + 0xE4));
    fn_vLoadInside(xAddress + 0x34, &GAM_g_stLoadObjectType);
    fn_vLoadRoot(xAddress + 0xEC, &GAM_g_stLoadDemoList);
    /* behind the matrices of the actors in the fixed area */
    fn_vLoadBanks(fn_xFollow(xAddress + 0xF0 + 0x54 * gs_ulNbObjectsInFix), 1, 4);
    /* the last is filled first: the always objects are lists, and others point to single ones of them */
    fn_vLoadInside(xAddress + 0x18, &GAM_g_stLoadAlways);
}

/* the sum of the first objects loaded from the fixed area; a level may load more of them */
static unsigned int fn_ulSumOfFix(unsigned int ulNbObjects)
{
    MNC_tdstObject *p_stObject;
    unsigned int i, j, ulSum = 0;

    for (i = 1; i < ulNbObjects; i++)
    {
        p_stObject = &gs_a_stImage[0].d_stObject[i];
        for (j = 0; j < p_stObject->lNumber * p_stObject->p_stLoader->ulSize; j++)
            ulSum = ulSum * 31 + (unsigned char)p_stObject->p_cObject[j];
    }
    return ulSum;
}

int main(int argc, char **argv)
{
    unsigned int i, ulReached, ulPointers, ulNbInFix = 0, ulSum = 0;
    MNC_tdstObject *p_stObject;
    MNC_tdxAddress xArea;
    int lArea, a_lArea[MNC_C_lNbAreas], lNbAreas, lRank;

    /* the fixed area, the level, then the animations of families: bank and file */
    if (argc < 3 || argc % 2 == 0 || argc > 2 * MNC_C_lNbAreas - 1)
        return 2;
    lNbAreas = 2 + (argc - 3) / 2;
    for (lRank = 0; lRank < lNbAreas; lRank++)
        a_lArea[lRank] = lRank < 2 ? lRank : atol(argv[2 * lRank - 1]);
    GAM_fn_vInitEdition();
    for (lRank = 0; lRank < lNbAreas; lRank++)
    {
        lArea = a_lArea[lRank];
        xArea = MNC_fn_xOpenImage(argv[lRank < 2 ? 1 + lRank : 2 * lRank], lArea);
        if (xArea == 0)
            return 2;
        gs_a_p_stOwner[lArea] = (MNC_tdstObject **)calloc(gs_a_stImage[lArea].ulSize / 4 + 1, sizeof(MNC_tdstObject *));
        gs_a_ucReached[lArea] = (unsigned char *)calloc(1, gs_a_stImage[lArea].ulSize / 4 + 1);
        if (lArea == 0)
            fn_vLoadFix(xArea);
        else if (lArea == 1)
            fn_vLoadLevel(xArea);
        else
            fn_vLoadBanks(fn_xFollow(xArea), lArea, 1);
        MNC_fn_vFinishLoad();
        if (lArea == 0)
        {
            ulNbInFix = gs_a_stImage[0].ulNbObjects;
            ulSum = fn_ulSumOfFix(ulNbInFix);
        }
    }
    for (lRank = 0; lRank < lNbAreas; lRank++)
    {
        lArea = a_lArea[lRank];
        if (lArea < 2)
            fn_vCheckEvents(gs_a_xEvents[lArea]);
        for (i = 1; i < gs_a_stImage[lArea].ulNbObjects; i++)
        {
            p_stObject = &gs_a_stImage[lArea].d_stObject[i];
            if (sizeof(void *) == 4)
                fn_vCheckPlace(p_stObject);
            if (p_stObject->p_stLoader == &gs_stLoadPlace)
                continue;
            if (sizeof(void *) == 4 || p_stObject->p_stLoader->ulSize == p_stObject->p_stLoader->ulSizeInFile)
                fn_vCheckObject(p_stObject);
            else
                fn_vCheckWideObject(p_stObject);
        }
        ulReached = ulPointers = 0;
        for (i = 0; i <= gs_a_stImage[lArea].ulSize / 4; i++)
        {
            if (!gs_a_stImage[lArea].d_ucIsPointer[i])
                continue;
            ulPointers++;
            if (gs_a_ucReached[lArea][i])
                ulReached++;
            else if (gs_ulErrors++ < 20)
                printf("nobody follows the pointer at 0x%x\n", (lArea + 1) * MNC_C_ulAreaSize + 4 * i);
        }
        printf("area %d: %u objects, %u of %u pointers\n", lArea, gs_a_stImage[lArea].ulNbObjects, ulReached, ulPointers);
    }
    for (lRank = lNbAreas - 1; lRank >= 0; lRank--)
    {
        lArea = a_lArea[lRank];
        MNC_fn_vCloseImage(lArea);
        if (lArea == 1 && fn_ulSumOfFix(ulNbInFix) != ulSum && gs_ulErrors++ < 20)
            printf("the level leaves the fixed area changed\n");
        free(gs_a_ucReached[lArea]);
        free(gs_a_p_stOwner[lArea]);
    }
    printf("%u errors\n", gs_ulErrors);
    return gs_ulErrors != 0;
}
