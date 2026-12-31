#include "FIL/Specif/PC_ByteOrder.h"
#include <SDL3/SDL_endian.h>
#include <string.h>

/* numbers of a file as this machine keeps them, or the other way round */
void FIL_fn_vConvertNumbers(void *p_vNumbers, unsigned int ulSize, unsigned int ulCount)
{
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    unsigned char *p_ucNumber = (unsigned char *)p_vNumbers;
    unsigned char ucByte;
    unsigned int i;

    for (; ulCount != 0; ulCount--, p_ucNumber += ulSize)
    {
        for (i = 0; i < ulSize / 2; i++)
        {
            ucByte = p_ucNumber[i];
            p_ucNumber[i] = p_ucNumber[ulSize - 1 - i];
            p_ucNumber[ulSize - 1 - i] = ucByte;
        }
    }
#endif
}

size_t FIL_fn_ulReadNumbers(void *p_vNumbers, unsigned int ulSize, unsigned int ulCount, FILE *p_stFile)
{
    size_t ulRead = fread(p_vNumbers, ulSize, ulCount, p_stFile);

    FIL_fn_vConvertNumbers(p_vNumbers, ulSize, (unsigned int)ulRead);
    return ulRead;
}

void FIL_fn_vWriteNumbers(const void *p_vNumbers, unsigned int ulSize, unsigned int ulCount, FILE *p_stFile)
{
    unsigned char a4_ucNumber[4];
    unsigned int i;

    for (i = 0; i < ulCount; i++)
    {
        memcpy(a4_ucNumber, (const unsigned char *)p_vNumbers + i * ulSize, ulSize);
        FIL_fn_vConvertNumbers(a4_ucNumber, ulSize, 1);
        fwrite(a4_ucNumber, ulSize, 1, p_stFile);
    }
}
