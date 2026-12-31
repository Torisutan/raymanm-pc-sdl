/*
 * tests/ordertest.cpp -- the readers of the files with numbers in them, whose bytes are little-endian: archives and their pictures,
 * banks of sounds, saves. Prints a line for each file; a machine of either order of bytes must print the same.
 * Linked with all objects of the game. Usage: ordertest [-v] FILE.. (.cnt, .hxd; -v: a line for each object); the exit code is the number of errors.
 */
#include "SND/sndcidobjsource.hpp"
#include "SND/sndcprogramresobj.hpp"
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

extern "C"
{
#include "HMU/HMU_Priv.h"
#include "MMG/ErrMmg.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "FIL/Specif/PC_PicBMP.h"
#include "FIL/Specif/PC_PicGF.h"
#include "FIL/Specif/PC_Picture.h"
#include "GAM/GamOpt.h"
#include "GAM/GamSave2.h"
SAV2_tdstElement *SAV2_fn_p_stFindElementByName(char *p_szElementName);
void *SAV2_fn_p_vMalloc(unsigned int ulSize);
void FIL_fn_vLoadBMP(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF);
}
#undef min
#undef max

using namespace usnd;

static int  gs_iErrors;
static bool gs_bEach;   /* a line for each object */

#define M_CHECK(bCondition) do { if (!(bCondition)) { gs_iErrors++; printf("ERROR %d: %s\n", __LINE__, #bCondition); } } while (0)

static unsigned int fn_ulHash(unsigned int ulHash, const void *p_vData, size_t ulSize)
{
    const unsigned char *p_ucData = (const unsigned char *)p_vData;

    while (ulSize--)
        ulHash = (ulHash ^ *p_ucData++) * 16777619;
    return ulHash;
}

/* '\\' and '/' count as the same: the system's own one stands in the paths of the banks */
static unsigned int fn_ulHashFlow(unsigned int ulHash, const void *p_vData, size_t ulSize)
{
    const unsigned char *p_ucData = (const unsigned char *)p_vData;

    for (; ulSize--; p_ucData++)
        ulHash = (ulHash ^ (*p_ucData == '\\' ? '/' : *p_ucData)) * 16777619;
    return ulHash;
}

/* by its value, not by its bytes in memory */
static unsigned int fn_ulHashNumber(unsigned int ulHash, unsigned int ulValue)
{
    for (int i = 0; i < 4; i++, ulValue >>= 8)
        ulHash = (ulHash ^ (ulValue & 0xFF)) * 16777619;
    return ulHash;
}

/* ---- archives ---- */

static unsigned int fn_ulHashPicture(unsigned int ulHash, FIL_tdstGF *p_stGF)
{
    ulHash = fn_ulHashNumber(ulHash, p_stGF->lWidth);
    ulHash = fn_ulHashNumber(ulHash, p_stGF->lHeight);
    ulHash = fn_ulHashNumber(ulHash, p_stGF->lFormat);
    return fn_ulHash(ulHash, p_stGF->p_ucBitMap, p_stGF->lWidth * p_stGF->lHeight * p_stGF->ucBytesPerPixel);
}

static void fn_vTestArchive(char *szFile)
{
    FIL_tdxHandleToConcatFile hFile = FIL_fn_vOpenConcatFile(szFile);
    unsigned int              ulHash = 2166136261u;
    char                      szName[260];
    FIL_tdstGF                stGF;

    M_CHECK(hFile != NULL);
    if (!hFile)
        return;
    for (unsigned int i = 0; i < hFile->ulNumberOfFile; i++)
    {
        FIL_fn_vBuildConcatCompleteFileName(szName, hFile, i);
        ulHash = fn_ulHash(ulHash, szName, strlen(szName));
        ulHash = fn_ulHashNumber(ulHash, hFile->d_stConcatFileElement[i].ulFileLength);
        if (i % 8)
            continue;
        FIL_fn_vLoadGFFromConcatFile(hFile, (char *)"", szName, &stGF);
        M_CHECK(stGF.p_ucBitMap != NULL);
        if (!stGF.p_ucBitMap)
            break;
        ulHash = fn_ulHashPicture(ulHash, &stGF);
        HMU_fn_vFree((void **)&stGF.p_ucBitMap, 1);
    }
    printf("%u files, %08x\n", hFile->ulNumberOfFile, ulHash);
    FIL_fn_vCloseConcatFile(&hFile);
}

/* ---- banks of sounds: every object read and written again ---- */

class CHashFlow : public CDestFlow
{
public:
    CHashFlow(void) : m_uiHash(2166136261u), m_uiSize(0) {}
    virtual unsigned int fv_uiGetPos(void) { return m_uiSize; }
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode) { return 0; }
    virtual unsigned int fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount)
    {
        m_uiHash = fn_ulHashFlow(m_uiHash, pv_Data, uiSize * uiCount);
        m_uiSize += uiSize * uiCount;
        return uiCount;
    }
    unsigned int m_uiHash;
    unsigned int m_uiSize;
};

static void fn_vTestBank(const char *szFile)
{
    CIdObjSource                  o_Source;
    sset<CUUID, less<CUUID> >     o_Ids;
    CHashFlow                     o_Flow;
    CFlowContext                  o_Context(false, szFile, o_Flow, 0);
    CIdObjSource::tdoInfos::iterator o_Info;
    CIdObjSource::tdoObjs::iterator  o_Obj;

    M_CHECK(o_Source.fv_bOpenBankFile(szFile));
    for (o_Info = o_Source.m_oInfos.begin(); o_Info != o_Source.m_oInfos.end(); o_Info++)
        o_Ids.insert((*o_Info).first);
    o_Source.fv_vLoadIdObjs(o_Ids);
    for (o_Obj = o_Source.m_oObjs.begin(); o_Obj != o_Source.m_oObjs.end(); o_Obj++)
    {
        (*o_Obj).second->fv_vWriteToFlow(o_Flow);
        if (gs_bEach)
            printf("\n%s %08x", (*o_Obj).second->fv_roGetClassInfo().m_oName.c_str(), o_Flow.m_uiHash);
    }
    printf("%u objects, %u bytes, %08x\n", (unsigned int)o_Source.m_oObjs.size(), o_Flow.m_uiSize, o_Flow.m_uiHash);
}

/* ---- saves ---- */

static SAV2_tdstElement *fn_p_stField(const char *szName, int iType, unsigned int ulNumber)
{
    SAV2_fn_vDeclareAField((char *)szName, iType, ulNumber, 1, 1);
    return SAV2_fn_p_stFindElementByName((char *)szName);
}

static void fn_vTestSave(void)
{
    static const float      a3_xNumber[3] = { 1.5f, -2.25f, 1000.125f };
    static const char      *a2_szText[2] = { "one", "eleven" };
    MTH3D_tdstVector        a3_stVector[3];
    SAV2_tdstElement       *p_stElement;
    SAV2_tdstHeader         stHeader;
    char                    szPath[520];
    std::vector<unsigned char> oFile;
    int                     i, c;

    for (i = 0; i < 3; i++)
        MTH3D_M_vSetVectorElements(&a3_stVector[i], a3_xNumber[i], a3_xNumber[(i + 1) % 3], (float)i);
    for (i = 0; i < 9; i++)
        ((unsigned int *)&g_stGameOptions)[i] = 0x01020304 * (i + 1);
    fn_p_stField("byte", SAV2_eU8, 1)->uData.u8Data = 0x12;
    fn_p_stField("short", SAV2_eU16, 1)->uData.u16Data = 0x1234;
    fn_p_stField("long", SAV2_eU32, 1)->uData.u32Data = 0x12345678;
    fn_p_stField("float", SAV2_eFloat, 1)->uData.fFloat = a3_xNumber[2];
    p_stElement = fn_p_stField("vector", SAV2_eVector, 1);
    p_stElement->uData.p_stVector = (MTH3D_tdstVector *)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
    *p_stElement->uData.p_stVector = a3_stVector[1];
    p_stElement = fn_p_stField("shorts", SAV2_eU16, 3);
    for (i = 0; i < 3; i++)
        ((unsigned short *)p_stElement->uData.p_vArray)[i] = 0x1234 + i;
    p_stElement = fn_p_stField("longs", SAV2_eU32, 3);
    for (i = 0; i < 3; i++)
        ((unsigned int *)p_stElement->uData.p_vArray)[i] = 0x12345678 + i;
    memcpy(fn_p_stField("floats", SAV2_eFloat, 3)->uData.p_vArray, a3_xNumber, sizeof(a3_xNumber));
    p_stElement = fn_p_stField("vectors", SAV2_eVector, 3);
    for (i = 0; i < 3; i++)
    {
        ((MTH3D_tdstVector **)p_stElement->uData.p_vArray)[i] = (MTH3D_tdstVector *)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
        *((MTH3D_tdstVector **)p_stElement->uData.p_vArray)[i] = a3_stVector[i];
    }
    p_stElement = fn_p_stField("texts", SAV2_eString, 2);
    for (i = 0; i < 2; i++)
    {
        ((char **)p_stElement->uData.p_vArray)[i] = (char *)SAV2_fn_p_vMalloc((unsigned int)strlen(a2_szText[i]) + 1);
        strcpy(((char **)p_stElement->uData.p_vArray)[i], a2_szText[i]);
    }

    M_CHECK(SAV2_fn_bSaveAllOnDisk((char *)"order"));
    snprintf(szPath, sizeof(szPath), "%s\\order.sav", fn_szGetSaveDataPath());
    FILE *p_stFile = FIL_fn_p_stOpenFile(szPath, "rb");

    M_CHECK(p_stFile != NULL);
    if (!p_stFile)
        return;
    while ((c = fgetc(p_stFile)) != EOF)
        oFile.push_back((unsigned char)c);
    fclose(p_stFile);
    if (oFile.size() > 20)
        memset(&oFile[12], 0, 8);   /* the time */
    printf("save: %u bytes, %08x\n", (unsigned int)oFile.size(), fn_ulHash(2166136261u, oFile.data(), oFile.size()));

    memset(&g_stGameOptions, 0, sizeof(g_stGameOptions));
    M_CHECK(SAV2_fn_bReadHeader((char *)"order", &stHeader));
    M_CHECK(strcmp(stHeader.szSaveName, "order") == 0 && stHeader.ulTime < 24 * 3600 * 1000);
    M_CHECK(SAV2_fn_bReadAllFromDisk((char *)"order"));
    for (i = 0; i < 9; i++)
        M_CHECK(((unsigned int *)&g_stGameOptions)[i] == 0x01020304u * (i + 1));
    M_CHECK(SAV2_fn_p_stFindElementByName((char *)"byte")->uData.u8Data == 0x12);
    M_CHECK(SAV2_fn_p_stFindElementByName((char *)"short")->uData.u16Data == 0x1234);
    M_CHECK(SAV2_fn_p_stFindElementByName((char *)"long")->uData.u32Data == 0x12345678);
    M_CHECK(SAV2_fn_p_stFindElementByName((char *)"float")->uData.fFloat == a3_xNumber[2]);
    M_CHECK(memcmp(SAV2_fn_p_stFindElementByName((char *)"vector")->uData.p_stVector, &a3_stVector[1], sizeof(MTH3D_tdstVector)) == 0);
    M_CHECK(memcmp(SAV2_fn_p_stFindElementByName((char *)"floats")->uData.p_vArray, a3_xNumber, sizeof(a3_xNumber)) == 0);
    for (i = 0; i < 3; i++)
    {
        M_CHECK(((unsigned short *)SAV2_fn_p_stFindElementByName((char *)"shorts")->uData.p_vArray)[i] == 0x1234 + i);
        M_CHECK(((unsigned int *)SAV2_fn_p_stFindElementByName((char *)"longs")->uData.p_vArray)[i] == 0x12345678u + i);
        M_CHECK(memcmp(((void **)SAV2_fn_p_stFindElementByName((char *)"vectors")->uData.p_vArray)[i], &a3_stVector[i], sizeof(MTH3D_tdstVector)) == 0);
    }
    for (i = 0; i < 2; i++)
        M_CHECK(strcmp(((char **)SAV2_fn_p_stFindElementByName((char *)"texts")->uData.p_vArray)[i], a2_szText[i]) == 0);
    SAV2_fn_bRemoveSaveFromDisk((char *)"order");
}

/* a BMP written and read again */
static void fn_vTestPicture(void)
{
    unsigned char a_ucPixel[5 * 3 * 3];
    FIL_tdstGF    stGF, stRead;
    char          szPath[520];

    memset(&stGF, 0, sizeof(stGF));
    for (unsigned int i = 0; i < sizeof(a_ucPixel); i++)
        a_ucPixel[i] = (unsigned char)(i * 7);
    stGF.p_ucBitMap = a_ucPixel;
    stGF.ucBytesPerPixel = 3;
    stGF.lWidth = 5;
    stGF.lHeight = 3;
    snprintf(szPath, sizeof(szPath), "%s\\order.bmp", fn_szGetSaveDataPath());
    FIL_fn_vSaveBMP(szPath, &stGF);
    FIL_fn_vLoadBMP(NULL, szPath, &stRead);
    M_CHECK(stRead.p_ucBitMap != NULL && stRead.lWidth == 5 && stRead.lHeight == 3 && stRead.ucBytesPerPixel == 3);
    if (stRead.p_ucBitMap)
        printf("picture: %08x\n", fn_ulHashPicture(2166136261u, &stRead));
}

int main(int argc, char **argv)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    Mmg_fn_vFirstInitMmgModule(10);
    HMU_fn_vFirstInit();
    HMU_fn_vInitTempFixMemory(60000000);
    SAV2_fn_vFirstInit();
    FIL_fn_vInitUserFolder("RaymanM");
    fn_vTestSave();
    fn_vTestPicture();
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-v") == 0)
        {
            gs_bEach = true;
            continue;
        }

        const char *szName = strrchr(argv[i], '/');

        printf("%s: ", szName ? szName + 1 : argv[i]);
        if (strlen(argv[i]) > 4 && strcmp(argv[i] + strlen(argv[i]) - 4, ".cnt") == 0)
            fn_vTestArchive(argv[i]);
        else
            fn_vTestBank(argv[i]);
    }
    printf("%d errors\n", gs_iErrors);
    fflush(stdout);
    _Exit(gs_iErrors > 100 ? 100 : gs_iErrors);
}
