#ifndef SND_SNDCBOOLREFPARAM_HPP
#define SND_SNDCBOOLREFPARAM_HPP

#include "SND/sndvalue.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

class CBoolRefParam
{
public:
    CBoolRefParam(void);
    CBoolRefParam(int *p_iValue);
    char f_bGetValue(void);
    static void fs_vSetValue(void *pv_Param, char bValue);     /* a program's parameter: at any address */
    int uiRefType;
    union
    {
        int             *p_iValue;
        TTypedVar<char> *poVar;
    } m_uValue;
    int m_uiValue;
};

#endif
