/* app/Specif/WII_main.c -- the program's entry on the Wii (the others: SDL_main.c) */
#ifdef GEKKO

#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "GAM/GameITF.h"

/* no environment comes from the outside: a test run finds its own in a file beside the game's, NAME=VALUE in each line */
static void fn_vReadEnvironment(void)
{
    char  szLine[512], *p_cValue;
    FILE *p_stFile = fopen("regress.env", "rt");

    if (p_stFile == NULL)
        return;
    while (fgets(szLine, sizeof(szLine), p_stFile) != NULL)
    {
        szLine[strcspn(szLine, "\r\n")] = 0;
        if ((p_cValue = strchr(szLine, '=')) == NULL)
            continue;
        *p_cValue++ = 0;
        setenv(szLine, p_cValue, 1);
    }
    fclose(p_stFile);
}

/* SDL has opened the card; the game's files are in this folder of it */
int main(int argc, char **argv)
{
    if (chdir("/raymanm") != 0)
        return 1;
    fn_vReadEnvironment();
    return GAM_fn_iMain(0, NULL);
}

#endif
