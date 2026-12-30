#include "SND/sndoutputinit.hpp"
#include "SND/sndoutput.hpp"

using namespace usnd;

/* 0x00463840 */
tdstSoundOutputInit::tdstSoundOutputInit(void) : m_stFormat(tdstSampleFormat::ms_c_iPCM, 2, 44100, 16, 4), m_iPeriod(20)
{
}

/* 0x00463870 */
void fn_vInitSoundOutput(tdstSoundOutputInit *po_Init)
{
    fn_vStartOutputThread(po_Init->m_iPeriod);
    fn_bOpenDevice(po_Init->m_stFormat);
}

/* 0x004638F0 */
void fn_vDesInitSoundOutput(void)
{
    fn_vStopOutputThread();
    fn_vCloseDevice();
}

