#ifndef SND_SNDVALUE_HPP
#define SND_SNDVALUE_HPP

#include "FIL/Specif/PC_ByteOrder.h"
#include <stdint.h>
#include <string.h>

namespace usnd
{
/* The programs of the sounds keep their code, their variables and their parameters without gaps: a value may stand at any address,
 * which not every processor reads in one piece */
template <class T> struct CProgValue
{
    static T fs_oGet(const void *p_vValue)
    {
        T oValue;

        memcpy(&oValue, p_vValue, sizeof(T));
        return oValue;
    }
    static void fs_vSet(void *p_vValue, T oValue) { memcpy(p_vValue, &oValue, sizeof(T)); }
};

/* A pointer has 4 bytes there, the compiler of the programs has counted so: the address itself, or where that is longer, its number in a
 * table. The parameters of the commands (fv_vExecCmd) are laid out in the same way */
typedef unsigned int tdxProgPointer;

#if UINTPTR_MAX > 0xFFFFFFFF
tdxProgPointer fn_xGetProgPointer(const void *p_vPointer);
void *fn_pvGetPointer(tdxProgPointer xPointer);
#else
inline tdxProgPointer fn_xGetProgPointer(const void *p_vPointer) { return (tdxProgPointer)p_vPointer; }
inline void *fn_pvGetPointer(tdxProgPointer xPointer) { return (void *)xPointer; }
#endif

template <class T> struct CProgValue<T *>
{
    static T *fs_oGet(const void *p_vValue) { return (T *)fn_pvGetPointer(CProgValue<tdxProgPointer>::fs_oGet(p_vValue)); }
    static void fs_vSet(void *p_vValue, T *p_oValue) { CProgValue<tdxProgPointer>::fs_vSet(p_vValue, fn_xGetProgPointer(p_oValue)); }
};

template <class T> inline T fn_oGetValue(const void *p_vValue)
{
    return CProgValue<T>::fs_oGet(p_vValue);
}

/* a number in the code of a program, which stays as the file has it */
template <class T> inline T fn_oGetCodeValue(const void *p_vValue)
{
    T oValue = fn_oGetValue<T>(p_vValue);

    FIL_fn_vConvertNumbers(&oValue, sizeof(T), 1);
    return oValue;
}

template <class T> inline void fn_vSetValue(void *p_vValue, T oValue)
{
    CProgValue<T>::fs_vSet(p_vValue, oValue);
}

template <class T> inline void fn_vReadValue(unsigned char *p_ucBase, unsigned int uiOffset, T &ro_Value)
{
    ro_Value = fn_oGetValue<T>(&p_ucBase[uiOffset]);
}

template <class T> inline void fn_vWriteValue(unsigned char *p_ucBase, unsigned int uiOffset, T oValue)
{
    fn_vSetValue<T>(&p_ucBase[uiOffset], oValue);
}
}

#endif
