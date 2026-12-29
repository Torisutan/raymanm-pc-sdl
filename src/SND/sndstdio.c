#define _CRTIMP
#include <stdio.h>
#include "CPA_std.h"
#include "SND/SND.h"
#include "SND/sndfile.h"
#include "FIL/Specif/PC_Path.h"

/* 0x00485450 */
FILE *FUN_00485450(const char *czName, const char *czMode)
{
    return FIL_fn_p_stOpenFile(czName, czMode);
}

/* 0x00485460 */
int FUN_00485460(FILE *p_File)
{
    return fclose(p_File);
}

/* 0x00485470 */
int FUN_00485470(FILE *p_File, long lOffset, int iFrom)
{
    fseek(p_File, lOffset, iFrom);
    return ftell(p_File);
}

/* 0x00485490 */
int FUN_00485490(FILE *p_File)
{
    return ftell(p_File);
}

/* 0x004854A0 */
unsigned int FUN_004854A0(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fread(pv_Data, uiSize, uiCount, p_File);
}

/* 0x004854B0 */
unsigned int FUN_004854B0(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fwrite(pv_Data, uiSize, uiCount, p_File);
}

/* 0x004854C0 */
int FUN_004854C0(FILE *p_File)
{
    return feof(p_File);
}

/* 0x004854D0 */
SndBool SND_CALL SND_fn_bLoadDataInMemAndSwap(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset, SndBool bSwap)
{
    return FALSE;
}

/* 0x004854E0 */
SndBool SND_CALL SND_fn_bLoadDataInMem(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset)
{
    return FALSE;
}
