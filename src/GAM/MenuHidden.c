/* The pages that no button leads to. Of the front end: language and video; they are complete in both editions, only their buttons on
 * the disc "Options" are missing, whose texts are in the game too. Of the pause menu: cheats and music, which a secret sequence of
 * buttons of a PlayStation pad opens. */
#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "GAM/Edition.h"
#include "GAM/MenuHidden.h"
#include "GAM/MenuTool.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLD/GLD_Pub.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/Render.h"
#include "GLI/mater_st.h"
#include "FON/fontext.h"
#include "NET/netsession.h"
#include "ORB/ORBApi.h"

#define C_lOptionsPage      7       /* numbers of the scripts of MenuBin */
#define C_lLanguagePage     10
#define C_lVideoPage        13
#define C_lToPage           1       /* type of a button: to the page that is its data */
#define C_lLanguageButton   63      /* free there: between the numbers of the other buttons of the disc */
#define C_lVideoButton      66

#define C_szPauseMenu       "OLI_InGame_MNU"
#define C_ucCheatsOpen      55      /* set by its scripts after the sequence */
#define C_ucMusicOpen       77
#define C_lSessionRuns      3

unsigned char GAM_g_ucUnusedContent = 0;

static struct GLI_tdstMaterial_ gs_stLanguageIcon, gs_stVideoIcon;
static unsigned char            gs_bNewPicture;     /* its shape was chosen in the frame before */

static void fn_vAddButton(int lButton, int lText, int lPage, struct GLI_tdstMaterial_ *p_stIcon, char *szTexture)
{
    if (!GAM_fn_bMakeMenuIcon(p_stIcon, szTexture) || !ORB_fn_bButtonSetAddButton(lButton))
        return;
    ORB_fn_vButtonSetData(FON_fn_szGetTextPointerForHandle(lText), "", C_lToPage, 2.0f, lPage);
    ORB_fn_vButtonSetIconData(p_stIcon, p_stIcon, 0.35f, 0.46f);
}

/* Before the separators of a disc are made: the last buttons of the options */
void GAM_fn_vAddHiddenButtons(void)
{
    tdstEngineObject *p_stLauncher;
    unsigned char     bArena = GAM_g_eEdition == GAM_eRaymanArena;

    if (!GAM_g_ucUnusedContent)
        return;
    switch (ORB_fn_lMenuGetCurrentPage())
    {
    case C_lOptionsPage:
        fn_vAddButton(C_lLanguageButton, bArena ? 373 : 366, C_lLanguagePage, &gs_stLanguageIcon, "icons\\icona_uk.tga");
        fn_vAddButton(C_lVideoButton, bArena ? 421 : 414, C_lVideoPage, &gs_stVideoIcon, "icons\\icona_169.tga");
        break;
    case C_lVideoPage:      /* shows the choice kept in Ubi.ini: it belongs to the screen, not to the save */
        p_stLauncher = GAM_fn_p_stFindMenuActor("XTE_Waitress_I1");
        if (p_stLauncher != NULL)
            GAM_fn_vSetMenuVariable(p_stLauncher, bArena ? 48 : 42, GLI_g_ucWidescreen);
        break;
    }
}

/* The scripts also do this with the value of the save: only what is chosen on the page counts */
void GAM_fn_vSetWidescreen(unsigned char bWidescreen)
{
    if (!GAM_g_ucUnusedContent || ORB_fn_lMenuGetCurrentPage() != C_lVideoPage || GLI_g_ucWidescreen == bWidescreen)
        return;
    GLI_fn_vSetWidescreen(bWidescreen);
    GAM_fn_vWriteStringInUbiIniFile("Widescreen", bWidescreen ? "1" : "0");
    gs_bNewPicture = 1;
}

/* After a level has been loaded or begins again. Not in a LAN game: there the cheats would hold for one machine only */
void GAM_fn_vOpenPausePages(void)
{
    tdstEngineObject *p_stPauseMenu;

    if (!GAM_g_ucUnusedContent || NET_fn_lGetSessionState() == C_lSessionRuns)
        return;
    p_stPauseMenu = GAM_fn_p_stFindMenuActor(C_szPauseMenu);
    if (p_stPauseMenu == NULL)
        return;
    GAM_fn_vSetMenuVariable(p_stPauseMenu, C_ucCheatsOpen, 1);
    GAM_fn_vSetMenuVariable(p_stPauseMenu, C_ucMusicOpen, 1);
}

/* Every frame, before the scripts run: the picture changes while nothing is drawn */
void GAM_fn_vUpdateHiddenPages(void)
{
    GLD_tdstDeviceAttributes *p_stDevAttrib;
    unsigned char             ucViewport;

    if (!gs_bNewPicture)
        return;
    gs_bNewPicture = 0;
    p_stDevAttrib = &GLD_pGetDevice(g_stEngineStructure.hGLDDevice)->stDevAttrib;
    p_stDevAttrib->dwWidth = GLI_fn_lDisplayModeWidth();
    GLI_fn_vResizePicture(p_stDevAttrib->dwWidth, p_stDevAttrib->dwHeight);
    for (ucViewport = 0; ucViewport < C_ucMaxNbViewports; ucViewport++)     /* to the corner, where they are: the size is computed anew */
    {
        fn_vChangeViewPortPercent(ucViewport, 1, 5, 0, 0, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucViewport, 2, 5, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}
