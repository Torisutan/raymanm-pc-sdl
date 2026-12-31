/* MNC/load/loadobj.c -- the engine's structures built from the image of an area (see the header) */
#include "cpa_std.h"
#include "ERM/CpaError.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/Edition.h"
#include "GAM/GameITF.h"
#include "MNC/load/loadobj.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MNC_C_lNbAreas          20              /* the fixed one, the level, the storage banks of the families */
#define MNC_C_ulAreaSize        0x4000000       /* an address is (area + 1) * this + offset */
#define MNC_C_ulArenaBanks      0x66
#define MNC_C_ulBlockSize       0x40000
#define MNC_C_ulPlaceSize       32              /* the objects that begin within so many bytes stand in one list */

/* an object that is loaded, or a list of plain values */
typedef struct MNC_tdstObject_
{
    MNC_tdxAddress xAddress;
    const MNC_tdstLoader *p_stLoader;
    char *p_cObject;
    int lNumber;
    unsigned int ulNext;                        /* the one before it from the same place, 0: none */
} MNC_tdstObject;

typedef struct MNC_tdstBlock_
{
    struct MNC_tdstBlock_ *p_stNext;
    unsigned int ulSize;
    unsigned int ulUsed;
} MNC_tdstBlock;

/* a pointer in another area, already loaded, that this area changes as long as it is there */
typedef struct MNC_tdstLink_
{
    MNC_tdxAddress xPlace;
    char *p_cField;                             /* NULL: not in anything that is loaded */
    char *p_cOldValue;
} MNC_tdstLink;

typedef struct MNC_tdstImage_
{
    unsigned char *d_ucData;
    unsigned char *d_ucIsPointer;               /* one bit for each 4 bytes */
    unsigned int *d_ulFirst;                    /* the last object from this place */
    unsigned int ulSize;
    MNC_tdstObject *d_stObject;                 /* from 1 on */
    unsigned int ulNbObjects;
    unsigned int ulMaxObjects;
    MNC_tdstBlock *p_stBlock;
    MNC_tdstLink *d_stLink;
    unsigned int ulNbLinks;
    unsigned char bLinksToSet;
} MNC_tdstImage;

typedef struct MNC_tdstReference_
{
    char *p_cField;
    MNC_tdxAddress xAddress;
    const MNC_tdstLoader *p_stLoader;
} MNC_tdstReference;

typedef struct MNC_tdstToFill_
{
    int lArea;
    unsigned int ulObject;
} MNC_tdstToFill;

static MNC_tdstImage gs_a_stImage[MNC_C_lNbAreas];
static MNC_tdstReference *gs_d_stReference;
static unsigned int gs_ulNbReferences, gs_ulMaxReferences;
static MNC_tdstToFill *gs_d_stToFill;
static unsigned int gs_ulNbToFill, gs_ulMaxToFill;

/* the pointer that is looked for in fn_vSetLink, and what its loader asks for it */
static MNC_tdxAddress gs_xLink;
static char *gs_p_cLinkObject;
static int gs_lLinkField;
static const MNC_tdstLoader *gs_p_stLinkLoader;
static int gs_lLinkNumber;

static void fn_vNoMemory(unsigned int ulSize)
{
    char szText[80];

    sprintf(szText, "Not enough memory for the level data: %u bytes", ulSize);
    Erm_fn_iMessageBox(szText, "Error", 0);
    exit(1);
}

/* the C library's memory: what loading needs is there for the rest of the game afterwards (30 MB of their own in the original) */
static void *fn_p_vAlloc(unsigned int ulSize)
{
    void *p_vNew = malloc(ulSize);

    if (p_vNew == NULL)
        fn_vNoMemory(ulSize);
    return p_vNew;
}

static void *fn_p_vAllocZero(unsigned int ulSize)
{
    void *p_vNew = fn_p_vAlloc(ulSize);

    memset(p_vNew, 0, ulSize);
    return p_vNew;
}

/* room for one more element of a list that grows */
static void *fn_p_vGrow(void *p_vList, unsigned int ulNumber, unsigned int *p_ulMax, unsigned int ulSize)
{
    void *p_vNew;

    if (ulNumber < *p_ulMax)
        return p_vList;
    *p_ulMax = *p_ulMax ? *p_ulMax + *p_ulMax / 2 : 1024;
    p_vNew = realloc(p_vList, *p_ulMax * ulSize);
    if (p_vNew == NULL)
        fn_vNoMemory(*p_ulMax * ulSize);
    return p_vNew;
}

static MNC_tdstImage *fn_p_stImage(MNC_tdxAddress xAddress)
{
    return &gs_a_stImage[xAddress / MNC_C_ulAreaSize - 1];
}

static unsigned char *fn_p_ucData(MNC_tdxAddress xAddress)
{
    return &fn_p_stImage(xAddress)->d_ucData[xAddress % MNC_C_ulAreaSize];
}

static unsigned int fn_ulGet(const unsigned char *p_ucData)
{
    return p_ucData[0] | (unsigned int)p_ucData[1] << 8 | (unsigned int)p_ucData[2] << 16 | (unsigned int)p_ucData[3] << 24;
}

/* the area of a pointer in a file: the banks of the families have in Rayman M the numbers of the banks, in Arena they begin at 0x66 */
static unsigned int fn_ulGetArea(const unsigned char *p_ucData)
{
    unsigned int ulArea = fn_ulGet(p_ucData);

    if (GAM_g_eEdition == GAM_eRaymanArena && ulArea >= MNC_C_ulArenaBanks)
        ulArea -= MNC_C_ulArenaBanks;
    return ulArea;
}

static void fn_vPutAddress(MNC_tdxAddress xPlace, unsigned int ulArea, unsigned int ulOffset)
{
    unsigned char *p_ucData = fn_p_ucData(xPlace);
    unsigned int ulAddress = (ulArea + 1) * MNC_C_ulAreaSize + ulOffset;

    p_ucData[0] = (unsigned char)ulAddress;
    p_ucData[1] = (unsigned char)(ulAddress >> 8);
    p_ucData[2] = (unsigned char)(ulAddress >> 16);
    p_ucData[3] = (unsigned char)(ulAddress >> 24);
    fn_p_stImage(xPlace)->d_ucIsPointer[xPlace % MNC_C_ulAreaSize / 32] |= 1 << xPlace % 32 / 4;
}

static unsigned char *fn_d_ucReadFile(char *szName, char *szExtension, unsigned int *p_ulSize)
{
    char szFilename[256];
    unsigned char *d_ucFile;
    FILE *p_stFile;

    sprintf(szFilename, "%s%s", szName, szExtension);
    p_stFile = FIL_fn_p_stOpenFile(szFilename, "rb");
    if (p_stFile == NULL)
        fn_vFileNotFound(szFilename);
    *p_ulSize = FIL_fn_ulGetFileSize(szFilename);
    d_ucFile = (unsigned char *)fn_p_vAlloc(*p_ulSize + 1);
    if (fread(d_ucFile, 1, *p_ulSize, p_stFile) != *p_ulSize)
        *p_ulSize = 0;
    fclose(p_stFile);
    return d_ucFile;
}

MNC_tdxAddress MNC_fn_xOpenImage(char *_szAreaName, int _lAreaId)
{
    MNC_tdstImage *p_stImage = &gs_a_stImage[_lAreaId];
    unsigned char *d_ucFile, *p_ucTable;
    unsigned int ulFileSize, ulNbLinks, ulNbPointers, i;
    MNC_tdxAddress xStart = (_lAreaId + 1) * MNC_C_ulAreaSize;

    MNC_fn_vCloseImage(_lAreaId);
    d_ucFile = fn_d_ucReadFile(_szAreaName, ".lvl", &ulFileSize);
    if (ulFileSize <= 4)
    {
        free(d_ucFile);
        return 0;
    }
    ulNbLinks = fn_ulGet(d_ucFile);
    p_stImage->ulSize = ulFileSize - 4;
    memmove(d_ucFile, d_ucFile + 4, p_stImage->ulSize);
    p_stImage->d_ucData = d_ucFile;
    p_stImage->d_ucIsPointer = (unsigned char *)fn_p_vAllocZero(p_stImage->ulSize / 32 + 1);
    p_stImage->d_ulFirst = (unsigned int *)fn_p_vAllocZero((p_stImage->ulSize / MNC_C_ulPlaceSize + 1) * sizeof(unsigned int));

    /* pointers: area and offset, then links: the place and where it leads, both with area and offset */
    d_ucFile = fn_d_ucReadFile(_szAreaName, ".ptr", &ulFileSize);
    ulNbPointers = fn_ulGet(d_ucFile);
    p_ucTable = d_ucFile + 4;
    for (i = 0; i < ulNbPointers; i++, p_ucTable += 8)
        fn_vPutAddress(xStart + fn_ulGet(p_ucTable + 4), fn_ulGetArea(p_ucTable), fn_ulGet(fn_p_ucData(xStart + fn_ulGet(p_ucTable + 4))));
    if (ulNbLinks != 0)
        p_stImage->d_stLink = (MNC_tdstLink *)fn_p_vAllocZero(ulNbLinks * sizeof(MNC_tdstLink));
    p_stImage->ulNbLinks = ulNbLinks;
    p_stImage->bLinksToSet = 1;
    for (i = 0; i < ulNbLinks; i++, p_ucTable += 16)
    {
        p_stImage->d_stLink[i].xPlace = (fn_ulGetArea(p_ucTable + 4) + 1) * MNC_C_ulAreaSize + fn_ulGet(p_ucTable);
        fn_vPutAddress(p_stImage->d_stLink[i].xPlace, fn_ulGetArea(p_ucTable + 12), fn_ulGet(p_ucTable + 8));
    }
    free(d_ucFile);
    return xStart;
}

void MNC_fn_vEndLoad(int _lAreaId)
{
    MNC_tdstImage *p_stImage = &gs_a_stImage[_lAreaId];

    if (p_stImage->d_ucData == NULL)
        return;
    free(p_stImage->d_ucData);
    free(p_stImage->d_ucIsPointer);
    free(p_stImage->d_ulFirst);
    free(p_stImage->d_stObject);
    p_stImage->d_ucData = p_stImage->d_ucIsPointer = NULL;
    p_stImage->d_ulFirst = NULL;
    p_stImage->d_stObject = NULL;
    p_stImage->ulNbObjects = p_stImage->ulMaxObjects = 0;
}

void MNC_fn_vCloseImage(int _lAreaId)
{
    MNC_tdstImage *p_stImage = &gs_a_stImage[_lAreaId];
    MNC_tdstBlock *p_stBlock;
    unsigned int i;

    for (i = 0; i < p_stImage->ulNbLinks; i++)
    {
        if (p_stImage->d_stLink[i].p_cField != NULL)
            memcpy(p_stImage->d_stLink[i].p_cField, &p_stImage->d_stLink[i].p_cOldValue, sizeof(char *));
    }
    free(p_stImage->d_stLink);
    while ((p_stBlock = p_stImage->p_stBlock) != NULL)
    {
        p_stImage->p_stBlock = p_stBlock->p_stNext;
        free(p_stBlock);
    }
    MNC_fn_vEndLoad(_lAreaId);
    memset(p_stImage, 0, sizeof(*p_stImage));
}

unsigned char MNC_fn_ucRead(MNC_tdxAddress _xAddress)
{
    return *fn_p_ucData(_xAddress);
}

unsigned short MNC_fn_uwRead(MNC_tdxAddress _xAddress)
{
    unsigned char *p_ucData = fn_p_ucData(_xAddress);

    return (unsigned short)(p_ucData[0] | p_ucData[1] << 8);
}

unsigned int MNC_fn_ulRead(MNC_tdxAddress _xAddress)
{
    return fn_ulGet(fn_p_ucData(_xAddress));
}

int MNC_fn_lRead(MNC_tdxAddress _xAddress)
{
    return (int)(int)MNC_fn_ulRead(_xAddress);
}

float MNC_fn_xRead(MNC_tdxAddress _xAddress)
{
    float xValue;

    MNC_fn_vReadFloats(&xValue, _xAddress, 1);
    return xValue;
}

void MNC_fn_vReadBytes(void *_p_vBytes, MNC_tdxAddress _xAddress, int _lNumber)
{
    memcpy(_p_vBytes, fn_p_ucData(_xAddress), _lNumber);
}

/* as bits: a value that is no number stays what it is */
void MNC_fn_vReadFloats(void *_p_vFloats, MNC_tdxAddress _xAddress, int _lNumber)
{
    unsigned int uiBits;
    int i;

    for (i = 0; i < _lNumber; i++)
    {
        uiBits = (unsigned int)MNC_fn_ulRead(_xAddress + 4 * i);
        memcpy((char *)_p_vFloats + 4 * i, &uiBits, 4);
    }
}

MNC_tdxAddress MNC_fn_xReadPointer(MNC_tdxAddress _xAddress)
{
    return fn_p_stImage(_xAddress)->d_ucIsPointer[_xAddress % MNC_C_ulAreaSize / 32] >> _xAddress % 32 / 4 & 1 ? MNC_fn_ulRead(_xAddress) : 0;
}

static void fn_vLoadByte(void *p_vObject, MNC_tdxAddress xAddress)
{
    *(unsigned char *)p_vObject = MNC_fn_ucRead(xAddress);
}

static void fn_vLoadWord(void *p_vObject, MNC_tdxAddress xAddress)
{
    *(unsigned short *)p_vObject = MNC_fn_uwRead(xAddress);
}

static void fn_vLoadFloat(void *p_vObject, MNC_tdxAddress xAddress)
{
    MNC_fn_vReadFloats(p_vObject, xAddress, 1);
}

const MNC_tdstLoader MNC_g_stLoadBytes = { "byte", fn_vLoadByte, 1, 1 };
const MNC_tdstLoader MNC_g_stLoadWords = { "word", fn_vLoadWord, 2, 2 };
const MNC_tdstLoader MNC_g_stLoadFloats = { "float", fn_vLoadFloat, 4, 4 };

/* the caller fills them */
static void fn_vLoadNothing(void *p_vObject, MNC_tdxAddress xAddress)
{
}

const MNC_tdstLoader MNC_g_stLoadPointers = { "pointer", fn_vLoadNothing, 4, sizeof(void *) };
static const MNC_tdstLoader gs_stLoadPlace = { "place", fn_vLoadNothing, 1, 1 };

static MNC_tdstObject *fn_p_stFind(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(xAddress);
    unsigned int i;

    for (i = p_stImage->d_ulFirst[xAddress % MNC_C_ulAreaSize / MNC_C_ulPlaceSize]; i != 0; i = p_stImage->d_stObject[i].ulNext)
    {
        if (p_stImage->d_stObject[i].xAddress == xAddress && (p_stLoader == NULL || p_stImage->d_stObject[i].p_stLoader == p_stLoader))
            return &p_stImage->d_stObject[i];
    }
    return NULL;
}

static void fn_vWrongData(char *szName, MNC_tdxAddress xAddress)
{
    char szText[200];

    sprintf(szText, "Level data: %s at 0x%x", szName, xAddress);
    Erm_fn_iMessageBox(szText, "Error", 0);
    exit(1);
}

/* memory that lives as long as the image */
static char *fn_p_cAlloc(MNC_tdstImage *p_stImage, unsigned int ulSize)
{
    MNC_tdstBlock *p_stBlock = p_stImage->p_stBlock;
    unsigned int ulBlockSize;

    ulSize = (ulSize + 7) & ~7U;
    if (p_stBlock == NULL || p_stBlock->ulSize - p_stBlock->ulUsed < ulSize)
    {
        ulBlockSize = ulSize > MNC_C_ulBlockSize ? ulSize : MNC_C_ulBlockSize;
        p_stBlock = (MNC_tdstBlock *)fn_p_vAllocZero(((sizeof(MNC_tdstBlock) + 7) & ~7) + ulBlockSize);
        p_stBlock->p_stNext = p_stImage->p_stBlock;
        p_stBlock->ulSize = ulBlockSize;
        p_stBlock->ulUsed = 0;
        p_stImage->p_stBlock = p_stBlock;
    }
    p_stBlock->ulUsed += ulSize;
    return (char *)p_stBlock + ((sizeof(MNC_tdstBlock) + 7) & ~7) + p_stBlock->ulUsed - ulSize;
}

void *MNC_fn_p_vAlloc(int _lAreaId, unsigned int _ulSize)
{
    return fn_p_cAlloc(&gs_a_stImage[_lAreaId], _ulSize);
}

/* lists of plain values are one object, of structures each element is one: pointers may lead to it */
static void fn_vAddObject(MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader, char *p_cObject, int lNumber)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(xAddress);
    unsigned int *p_ulFirst = &p_stImage->d_ulFirst[xAddress % MNC_C_ulAreaSize / MNC_C_ulPlaceSize];
    MNC_tdstObject *p_stObject;

    if (p_stImage->ulNbObjects == 0)
        p_stImage->ulNbObjects = 1;
    p_stImage->d_stObject = (MNC_tdstObject *)fn_p_vGrow(p_stImage->d_stObject, p_stImage->ulNbObjects, &p_stImage->ulMaxObjects, sizeof(MNC_tdstObject));
    p_stObject = &p_stImage->d_stObject[p_stImage->ulNbObjects];
    p_stObject->xAddress = xAddress;
    p_stObject->p_stLoader = p_stLoader;
    p_stObject->p_cObject = p_cObject;
    p_stObject->lNumber = lNumber;
    p_stObject->ulNext = *p_ulFirst;
    *p_ulFirst = p_stImage->ulNbObjects;
    gs_d_stToFill = (MNC_tdstToFill *)fn_p_vGrow(gs_d_stToFill, gs_ulNbToFill, &gs_ulMaxToFill, sizeof(MNC_tdstToFill));
    gs_d_stToFill[gs_ulNbToFill].lArea = (int)(xAddress / MNC_C_ulAreaSize - 1);
    gs_d_stToFill[gs_ulNbToFill++].ulObject = p_stImage->ulNbObjects++;
}

/* only one pointer of the structure is looked for: this one? _lNumber 0: a reference */
static void fn_vIsLink(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber)
{
    if (_xAddress != gs_xLink)
        return;
    gs_lLinkField = (int)((char *)_pp_vField - gs_p_cLinkObject);
    gs_p_stLinkLoader = _p_stLoader;
    gs_lLinkNumber = _lNumber;
}

/* _ulRoom: the memory for it, if that is more than it needs */
static void fn_vLoadWithRoom(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber, unsigned int _ulRoom)
{
    MNC_tdxAddress xObject = MNC_fn_xReadPointer(_xAddress);
    MNC_tdstObject *p_stObject;
    char *p_cObject = NULL;
    int i;

    if (gs_xLink != 0)
    {
        fn_vIsLink(_pp_vField, _xAddress, _p_stLoader, _lNumber);
        return;
    }
    if (xObject != 0 && _lNumber > 0)
    {
        p_stObject = fn_p_stFind(xObject, _p_stLoader);
        if (p_stObject != NULL)
        {
            /* a list whose first element was loaded alone */
            p_cObject = p_stObject->p_cObject;
            if (_lNumber > p_stObject->lNumber)
            {
                p_stObject = fn_p_stFind(xObject + (_lNumber - 1) * _p_stLoader->ulSizeInFile, _p_stLoader);
                if (p_stObject == NULL || p_stObject->p_cObject != p_cObject + (_lNumber - 1) * _p_stLoader->ulSize)
                    fn_vWrongData(_p_stLoader->szName, xObject);
            }
        }
        else
        {
            if (_ulRoom < _lNumber * _p_stLoader->ulSize)
                _ulRoom = _lNumber * _p_stLoader->ulSize;
            p_cObject = fn_p_cAlloc(fn_p_stImage(xObject), _ulRoom);
            if (_p_stLoader->ulSizeInFile <= 4)
                fn_vAddObject(xObject, _p_stLoader, p_cObject, _lNumber);
            else
            {
                for (i = 0; i < _lNumber; i++)
                    fn_vAddObject(xObject + i * _p_stLoader->ulSizeInFile, _p_stLoader, p_cObject + i * _p_stLoader->ulSize, 1);
            }
        }
    }
    memcpy(_pp_vField, &p_cObject, sizeof(p_cObject));
}

void MNC_fn_vLoad(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber)
{
    fn_vLoadWithRoom(_pp_vField, _xAddress, _p_stLoader, _lNumber, 0);
}

MNC_tdxAddress MNC_fn_xLoadPointers(void *_pp_vField, MNC_tdxAddress _xAddress, int _lNumber)
{
    MNC_fn_vLoad(_pp_vField, _xAddress, &MNC_g_stLoadPointers, _lNumber);
    return _lNumber > 0 && gs_xLink == 0 ? MNC_fn_xReadPointer(_xAddress) : 0;
}

void MNC_fn_vLoadOwn(void *_pp_vField, MNC_tdxAddress _xAddress, unsigned int _ulSize)
{
    char *p_cOwn = NULL;

    if (gs_xLink == 0 && _ulSize != 0)
        p_cOwn = fn_p_cAlloc(fn_p_stImage(_xAddress), _ulSize);
    memcpy(_pp_vField, &p_cOwn, sizeof(p_cOwn));
}

void MNC_fn_vLoadText(void *_pp_vField, MNC_tdxAddress _xAddress, unsigned int _ulRoom)
{
    MNC_tdxAddress xText = MNC_fn_xReadPointer(_xAddress);
    int lNumber = 0;

    while (xText != 0 && MNC_fn_ucRead(xText + lNumber++) != 0)
        ;
    fn_vLoadWithRoom(_pp_vField, _xAddress, &MNC_g_stLoadBytes, lNumber, _ulRoom);
}

void MNC_fn_vLoadString(void *_pp_vField, MNC_tdxAddress _xAddress)
{
    MNC_fn_vLoadText(_pp_vField, _xAddress, 0);
}

void MNC_fn_vLoadInside(void *_p_vObject, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber)
{
    if (gs_xLink != 0)
        return;
    memset(_p_vObject, 0, _lNumber * _p_stLoader->ulSize);
    fn_vAddObject(_xAddress, _p_stLoader, (char *)_p_vObject, _lNumber);
}

void MNC_fn_vLoadPlace(void *_p_vField, MNC_tdxAddress _xAddress)
{
    if (gs_xLink == 0)
        fn_vAddObject(_xAddress, &gs_stLoadPlace, (char *)_p_vField, 1);
}

void MNC_fn_vLoadReference(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader)
{
    MNC_tdxAddress xObject = MNC_fn_xReadPointer(_xAddress);

    if (gs_xLink != 0)
    {
        fn_vIsLink(_pp_vField, _xAddress, _p_stLoader, 0);
        return;
    }
    if (xObject == 0)
        return;
    gs_d_stReference = (MNC_tdstReference *)fn_p_vGrow(gs_d_stReference, gs_ulNbReferences, &gs_ulMaxReferences, sizeof(MNC_tdstReference));
    gs_d_stReference[gs_ulNbReferences].p_cField = (char *)_pp_vField;
    gs_d_stReference[gs_ulNbReferences].xAddress = xObject;
    gs_d_stReference[gs_ulNbReferences++].p_stLoader = _p_stLoader;
}

void MNC_fn_vForEachObject(int _lAreaId, const MNC_tdstLoader *_p_stLoader, void (*_p_fn_vDo)(void *_p_vObject))
{
    MNC_tdstImage *p_stImage = &gs_a_stImage[_lAreaId];
    unsigned int i;

    for (i = 1; i < p_stImage->ulNbObjects; i++)
    {
        if (p_stImage->d_stObject[i].p_stLoader == _p_stLoader)
            _p_fn_vDo(p_stImage->d_stObject[i].p_cObject);
    }
}

/* the loader of the structure around the place tells which field it is and what it leads to; it fills a copy, for the structure itself is
   in use */
static void fn_vSetLink(MNC_tdstLink *p_stLink)
{
    MNC_tdstImage *p_stImage = fn_p_stImage(p_stLink->xPlace);
    MNC_tdstObject stObject;
    void *p_vCopy;
    unsigned int i, ulElement;

    for (i = 1; i < p_stImage->ulNbObjects && p_stLink->p_cField == NULL; i++)
    {
        stObject = p_stImage->d_stObject[i];
        if (p_stLink->xPlace < stObject.xAddress || p_stLink->xPlace >= stObject.xAddress + stObject.lNumber * stObject.p_stLoader->ulSizeInFile)
            continue;
        ulElement = (p_stLink->xPlace - stObject.xAddress) / stObject.p_stLoader->ulSizeInFile;
        p_vCopy = fn_p_vAllocZero(stObject.p_stLoader->ulSize);
        gs_p_cLinkObject = (char *)p_vCopy;
        gs_lLinkField = -1;
        gs_xLink = p_stLink->xPlace;
        stObject.p_stLoader->p_fn_vLoad(p_vCopy, stObject.xAddress + ulElement * stObject.p_stLoader->ulSizeInFile);
        gs_xLink = 0;
        if (gs_lLinkField != -1)
        {
            /* read into a variable of the loader: which field gets it is not known */
            if (gs_lLinkField < 0 || gs_lLinkField >= (int)stObject.p_stLoader->ulSize)
                fn_vWrongData(stObject.p_stLoader->szName, p_stLink->xPlace);
            p_stLink->p_cField = stObject.p_cObject + ulElement * stObject.p_stLoader->ulSize + gs_lLinkField;
            memcpy(&p_stLink->p_cOldValue, p_stLink->p_cField, sizeof(char *));
            if (gs_lLinkNumber == 0)
                MNC_fn_vLoadReference(p_stLink->p_cField, p_stLink->xPlace, gs_p_stLinkLoader);
            else
                MNC_fn_vLoad(p_stLink->p_cField, p_stLink->xPlace, gs_p_stLinkLoader, gs_lLinkNumber);
        }
        free(p_vCopy);
    }
}

/* the structures asked for; a loader may ask for more */
static void fn_vFill(void)
{
    MNC_tdstObject stObject;
    int j;

    while (gs_ulNbToFill != 0)
    {
        gs_ulNbToFill--;
        stObject = gs_a_stImage[gs_d_stToFill[gs_ulNbToFill].lArea].d_stObject[gs_d_stToFill[gs_ulNbToFill].ulObject];
        for (j = 0; j < stObject.lNumber; j++)
            stObject.p_stLoader->p_fn_vLoad(stObject.p_cObject + j * stObject.p_stLoader->ulSize, stObject.xAddress + j * stObject.p_stLoader->ulSizeInFile);
    }
}

void MNC_fn_vFinishLoad(void)
{
    MNC_tdstImage *p_stImage;
    MNC_tdstObject *p_stObject;
    unsigned int i;

    fn_vFill();
    for (p_stImage = gs_a_stImage; p_stImage < gs_a_stImage + MNC_C_lNbAreas; p_stImage++)
    {
        for (i = 0; p_stImage->bLinksToSet && i < p_stImage->ulNbLinks; i++)
            fn_vSetLink(&p_stImage->d_stLink[i]);
        p_stImage->bLinksToSet = 0;
    }
    fn_vFill();
    for (i = 0; i < gs_ulNbReferences; i++)
    {
        p_stObject = fn_p_stFind(gs_d_stReference[i].xAddress, gs_d_stReference[i].p_stLoader);
        if (p_stObject != NULL)
            memcpy(gs_d_stReference[i].p_cField, &p_stObject->p_cObject, sizeof(p_stObject->p_cObject));
    }
    gs_ulNbReferences = gs_ulMaxReferences = gs_ulMaxToFill = 0;
    free(gs_d_stReference);
    free(gs_d_stToFill);
    gs_d_stReference = NULL;
    gs_d_stToFill = NULL;
}
