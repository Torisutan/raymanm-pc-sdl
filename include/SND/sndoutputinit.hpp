#ifndef SND_SNDOUTPUTINIT_HPP
#define SND_SNDOUTPUTINIT_HPP

#include "SND/sndsampledata.hpp"

struct tdstSoundOutputInit
{
    tdstSoundOutputInit(void);
    usnd::tdstSampleFormat m_stFormat;
    int                    m_iPeriod;
};

void fn_vInitSoundOutput(tdstSoundOutputInit *po_Init);
void fn_vDesInitSoundOutput(void);

#endif
