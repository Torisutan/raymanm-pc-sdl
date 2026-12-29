#include "AI.h"
#include "RND/RND_Rand.h"
#include "SND/sndtype.h"
#include "SND/sound3D.h"
#include "AI/Specif/PC_Procedur.h"

#include <stdlib.h>
#include "MTH/MTH3D.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include "SAI/SAI.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Family.h"
#include "GAM/InitEnum.h"
#include "GAM/Actions/3dData.h"
#include "GAM/ZeMem.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "IPT/IPT_Main.h"
#include "GAM/Demos.h"
#include "VIG/Specif/PC_Vignette.h"
#include "SND/sndactor.h"



/* 0x0042B850 */
void fn_vLastDesinitEngine(void)
{
    GAM_fn_vSetEngineInFixMode();

    GAM_fn_vDestroyGameDeviceAndViewPorts();

    IPT_fn_vDesinitInput();

    VIG_fn_vCloseBigFileVignette();
    SND_fn_iDesInitSound();

    fn_vLastDesinitFamilyStructure();

    DEMO_fn_vDesInitGame();

}

/* 0x0043F380 */
void fnInvertPad(void)
{
    AI_PAD_lCurXValue = -AI_PAD_lCurXValue;
    AI_PAD_lCurYValue = -AI_PAD_lCurYValue;
}


/* 0x0043F3A0 */
void fnRandomPad(void)
{
    double Test;

    Test = (double) (RND_fn_iRand() *2);
    Test *= (float)(1.0f / RND_C_iMaxRand);
    AI_PAD_lCurXValue *= Test;
    AI_PAD_lCurYValue *= Test;
}



#include "TMR/TMR.h"
#include "GAM.h"
#include "GAM/PlayAnim.h"


/* 0x0043F3E0 */
void fnIncDeltaTime(void)
{
	stTimerCount stRealTimeCountTmp;
	unsigned long ulDeltaTime;

		TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle,&stRealTimeCountTmp);

		if ( stRealTimeCountTmp.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
		{
			ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
		}
		else
		{
			if ( stRealTimeCountTmp.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
			else
			{
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
			}
		}

		if ( g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart >= ulDeltaTime )
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;
		else
		{
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart--;
		}
}
#include "IPT/IPT.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/PlayAnim/Specif/PC_Playevts.h"
#include "GAM/STRUCTUR/Input_s.h"


#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/Input.h"


unsigned char g_ucDisplayWaypoints = 0;

#define				PRF_C_lMaxNbCheatCodeVariable 4
#define				CHEAT_CODE0	0
#define				CHEAT_CODE_DELTA_TIME	1
#define				CHEAT_CODE_INVERT_PAD	2
#define				CHEAT_CODE_RANDOM_PAD 3

int				a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable] = {FALSE, FALSE, FALSE, FALSE};

#include <string.h>
#include "GAM/ToolCam.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Chat.h"
#include "GAM/Specif/PC/SnapShot.h"

unsigned char DAT_008528CC;

static char gs_a256_cUnknown00626368[256] = {0};
unsigned char g_ucDebugCamera = 0;

/* 0x0043F440 */
void FUN_0043F440(void)
{
    tdxHandleToNodeCamera p_stNode;
    long i;
    unsigned char ucKey;
    HIE_tdxHandleToSuperObject hCamera;
    struct tdstCineinfo_ *hCineinfo;

    ucKey = IPT_fn_ucScanForAnASCIIKey();
    if (ucKey)
    {
        memmove(&gs_a256_cUnknown00626368[1], gs_a256_cUnknown00626368, 255);
        gs_a256_cUnknown00626368[0] = ucKey;
        if (!strncmp(gs_a256_cUnknown00626368, "esrever", 7))
        {
            hCineinfo = M_GetMSHandle(g_stEngineStructure.hCameraList.hFirstElementDyn->p_stSuperObjectCamera, Cineinfo);
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
            {
                LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNode, i)
                    CAM_fn_vSetMirrorFlag(M_GetMSHandle(p_stNode->p_stSuperObjectCamera, Cineinfo), FALSE);
            }
            else
            {
                LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNode, i)
                    CAM_fn_vSetMirrorFlag(M_GetMSHandle(p_stNode->p_stSuperObjectCamera, Cineinfo), TRUE);
            }
        }
    }
    if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hScreenSnapShot) == TRUE)
    {
        fn_vSaveEngineClock();
        FUN_00449F40();
        fn_vLoadEngineClock();
    }
    if (IPT_fn_bIsJustValidated(g_st_3DOS_EntryActions.hDebugCamera) == TRUE && g_stEngineStructure.h_DbgCamCharacter)
    {
        if (g_ucDebugCamera && !DAT_008528CC)
        {
            DAT_008528CC = TRUE;
            g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
            return;
        }
        g_ucDebugCamera++;
        if (g_ucDebugCamera < LST2_M_DynamicGetNumberOfElements(&g_stEngineStructure.hCameraList))
        {
            DAT_008528CC = FALSE;
            hCamera = fn_hGetDebugCamera(g_ucDebugCamera);
            if (hCamera)
            {
                CAM_fn_vAssignCameraToAViewport(0, hCamera);
                if (g_ucDebugCamera == 1)
                {
                    CAM_fn_vAssignCameraToAViewport(1, g_stEngineStructure.h_StdCamCaracter);
                    g_stEngineStructure.h_DbgCamCharacter = g_stEngineStructure.h_StdCamCaracter;
                }
                g_stEngineStructure.h_StdCamCaracter = fn_hGetDebugCamera(g_ucDebugCamera);
                return;
            }
        }
        else
        {
            g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
            CAM_fn_vAssignCameraToAViewport(0, g_stEngineStructure.h_DbgCamCharacter);
        }
        g_ucDebugCamera = 0;
    }
}

void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void) = {NULL, fnIncDeltaTime, fnInvertPad, fnRandomPad};

/* 0x0043F5F0 */
void fn_vEngineReadInput(void)
{
    if (g_stEngineStructure.eInputMode == 0)
    {
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        FUN_0043F440();
    }
    FUN_004403a0();
}

