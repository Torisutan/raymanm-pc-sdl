#include "FIL/Specif/PC_File.h"
#include "GAM.h"
#include "PLD/pld_path.h"
#include <stdio.h>
#include <string.h>

char PLD_g_szAreaFileName[4 * FIL_PATH_BUFFER_SIZE];
unsigned char bUseMultiPath = 1;
extern char *PLD_szFixName(char *szName);
extern char *PLD_szLevelName(char *szName);
extern char *PLD_szTransitionName(char *szName);
extern char *PLD_szVertexBufferName(char *szName);
extern char *PLD_szAnimationName(char *szName);

char *(*a_p_fn_szNameFunction[105])(char *szName) =
{
    PLD_szFixName,
    PLD_szLevelName,
    PLD_szTransitionName,
    PLD_szTransitionName,
    PLD_szVertexBufferName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName,
    PLD_szAnimationName
};

/* 0x0042B6B0 */
char *PLD_szFixName(char *szName)
{
    strcpy(PLD_g_szAreaFileName, "fix");
    return PLD_g_szAreaFileName;
}

/* 0x0042B6C0 */
char *PLD_szLevelName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s", szName, szName);
    return PLD_g_szAreaFileName;
}

/* 0x0042B6E0 */
char *PLD_szTransitionName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\transit", szName);
    return PLD_g_szAreaFileName;
}

/* 0x0042B700 */
char *PLD_szVertexBufferName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s\\%s_vb", szName, szName);
    return PLD_g_szAreaFileName;
}

/* 0x0042B720 */
char *PLD_szAnimationName(char *szName)
{
    sprintf(PLD_g_szAreaFileName, "%s", szName);
    return PLD_g_szAreaFileName;
}

/* 0x0042B740 */
char *PLD_fn_szGetAreaName(long lType, char *szName)
{
    return a_p_fn_szNameFunction[lType](szName);
}

/* 0x0042B760 */
char *MNC_fn_pcGetCurrentDirectory(void)
{
    static char str[FIL_PATH_BUFFER_SIZE + 8];

    sprintf(str, "%s%s", bUseMultiPath ? FIL_PATH_BUFFER(0) : "GAMEDATA", "BIN");
    return str;
}

/* 0x0042B7A0 */
char *PLD_szPrependGamedataName(char *szName)
{
    char szFile[2 * FIL_PATH_BUFFER_SIZE];

    strcpy(szFile, szName);
    sprintf(PLD_g_szAreaFileName, "%s\\%s", MNC_fn_pcGetCurrentDirectory(), szFile);
    return PLD_g_szAreaFileName;
}

/* 0x0042B7F0 */
char *PLD_fn_szAddMultiPlayer(char *szName)
{
    if (GAM_fn_vGetLoadingLevel(2))
        strcat(szName, "MP");
    return szName;
}

/* 0x0042B830 */
char *PLD_szLocationFromAreaId(long lType, char *szName)
{
    return PLD_szPrependGamedataName(PLD_fn_szAddMultiPlayer(PLD_fn_szGetAreaName(lType, szName)));
}
