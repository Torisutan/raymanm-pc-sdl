#ifndef SND_SNDVALUE_HPP
#define SND_SNDVALUE_HPP

#include <string.h>

namespace usnd
{
/* The programs of the sounds keep their code, their variables and their parameters without gaps: a value may stand at any address,
 * which not every processor reads in one piece */
template <class T> inline T fn_oGetValue(const void *p_vValue)
{
    T oValue;

    memcpy(&oValue, p_vValue, sizeof(T));
    return oValue;
}

template <class T> inline void fn_vSetValue(void *p_vValue, T oValue)
{
    memcpy(p_vValue, &oValue, sizeof(T));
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
