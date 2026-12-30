#include "SND/sndclogfile.hpp"
#include "SND/sndbank.h"
#include "SND/sndlog.h"
#include <stdio.h>

using namespace usnd;

/* 0x00467FA0 */
extern "C" void SND_fn_vWriteErrorInLog(char *szMessage, const char *szFile, int iLine)
{
    char szText[512];

    sprintf(szText, "Error detected in file %s at line %d\r\n", szFile, iLine);

    char                    szName[] = "sound.log";
    static CLogFileMap      gs_oFiles;
    CLogFile               *poFile = gs_oFiles.f_poFindLogFile(SND_fn_czGetProjectDirectory(), szName, "");

    if (!poFile)
        poFile = gs_oFiles.f_poCreateLogFile(SND_fn_czGetProjectDirectory(), szName, "");
    if (poFile)
        poFile->f_bWrite(szText);
}
