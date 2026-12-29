/* app/main.c -- the program's entry; not part of the tests, which have their own. */
#include <SDL3/SDL_main.h>
#include "GAM/GameITF.h"

int main(int argc, char **argv)
{
    return GAM_fn_iMain(argc, argv);
}
