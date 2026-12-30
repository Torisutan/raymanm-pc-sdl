/* The LAN entry of Rayman M's front end, whose scripts have none. It uses the calls and pictures of the scripts of the
 * front end's own pages (docs/NETWORK.md). Rayman Arena has its LAN menu in its data. */
#include "GAM.h"
#include "GLI.h"
#include "GAM/Edition.h"
#include "GAM/MenuLan.h"
#include "GLI/mater_st.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Tex.h"
#include "ORB/ORBApi.h"
#include "app/regress.h"
#include <string.h>

#define C_lMainPage     2       /* numbers of the scripts of MenuBin */
#define C_lLanButtonSet 1100    /* own numbers, free there */
#define C_lLanButton    1101

static struct GLI_tdstMaterial_ gs_stIcon;

/* Before the separators of a disc are made: the last button of the main menu */
void GAM_fn_vAddLanButton(void)
{
    struct GLI_tdstMaterial_ *p_stModel;
    struct GLI_tdstTexture_  *p_stTexture;

    if (GAM_g_eEdition != GAM_eRaymanM || ORB_fn_lMenuGetCurrentPage() != C_lMainPage)
        return;
    if (REGRESS_fn_bActive() && !REGRESS_fn_bNetMenu())     /* compared with the original, which has no such button */
        return;
    p_stModel = (struct GLI_tdstMaterial_ *)ORB_fn_hButtonGetIcon();
    p_stTexture = GLI_fn_p_stFindTexture("icons\\icona_arcade.tga");
    if (p_stModel == NULL || p_stTexture == NULL)
        return;
    gs_stIcon = *p_stModel;
    gs_stIcon.a_stMultiMaterial[0].pst_Texture = p_stTexture;
    ORB_fn_vDiscAddButtonSet(C_lLanButtonSet);
    if (!ORB_fn_bButtonSetAddButton(C_lLanButton))
        return;
    ORB_fn_vButtonSetData("LAN GAME", "", 0, 1.0f, 0);
    ORB_fn_vButtonSetIconData(&gs_stIcon, &gs_stIcon, 0.35f, 0.46f);
}
