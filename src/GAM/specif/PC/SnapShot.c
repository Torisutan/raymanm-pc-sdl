#include <SDL3/SDL_stdinc.h>
#include "GAM.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "FIL/Specif/PC_PicBMP.h"
#include "FIL/Specif/PC_PicGF.h"
#include "FIL/Specif/PC_PicJPG.h"
#include "FIL/Specif/PC_PicPNG.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GAM/Specif/PC/SnapShot.h"
#include "GLI/Specif/PC_Surface.h"
#include <stdio.h>
#include <string.h>

unsigned long gs_ulSnapShotNumber = 0;   /* 0x006264F4 */

/* 0x00449F40 */
void fn_vGetAndSaveSnapShotOfScreen(void)
{
    char szFormat[4];
    FIL_tdstGF stGF;
    char szFileName[2 * FIL_PATH_BUFFER_SIZE];
    unsigned char bFree;

    stGF.lWidth = (long)g_stEngineStructure.a_stViewportAttr[4].dwWidth;
    stGF.lHeight = (long)g_stEngineStructure.a_stViewportAttr[4].dwHeight;
    stGF.ucNbLevels = 0;
    stGF.ucBytesPerPixel = 3;
    stGF.lFormat = 0x378;
    stGF.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(stGF.lWidth * stGF.lHeight * 3, 1);
    GLI_fn_bSnapShotOfViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], stGF.lWidth, stGF.lHeight, stGF.p_ucBitMap);
    bFree = FALSE;
    while (!bFree && gs_ulSnapShotNumber < 10000)
    {
        bFree = TRUE;
        sprintf(szFileName, "%sSnapShot/Snap%04lu.bmp", FIL_fn_szGetUserFolder(), gs_ulSnapShotNumber);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "%sSnapShot/Snap%04lu.jpg", FIL_fn_szGetUserFolder(), gs_ulSnapShotNumber);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "%sSnapShot/Snap%04lu.png", FIL_fn_szGetUserFolder(), gs_ulSnapShotNumber);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        sprintf(szFileName, "%sSnapShot/Snap%04lu.gf", FIL_fn_szGetUserFolder(), gs_ulSnapShotNumber);
        if (FIL_fn_bIsFileExist(szFileName))
            bFree = FALSE;
        gs_ulSnapShotNumber++;
    }
    gs_ulSnapShotNumber--;
    strcpy(szFormat, "Bmp");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "SnapShotFormat", 4, szFormat);
    sprintf(szFileName, "%sSnapShot/Snap%04lu.%s", FIL_fn_szGetUserFolder(), gs_ulSnapShotNumber, szFormat);
    if (!SDL_strcasecmp(szFormat, "Bmp"))
        FIL_fn_vSaveBMP(szFileName, &stGF);
    else if (!SDL_strcasecmp(szFormat, "Jpg"))
        FIL_fn_vSaveJPG(szFileName, &stGF);
    else if (!SDL_strcasecmp(szFormat, "Png"))
        FIL_fn_vSavePNG(szFileName, &stGF);
    else if (!SDL_strcasecmp(szFormat, "Gf"))
        FIL_fn_vSaveGF(szFileName, &stGF);
    HMU_fn_vFree((void **)&stGF.p_ucBitMap, 1);
}
