#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{
unsigned int usnd_uiCreateCritSect(void);
void usnd_vDeleteCritSect(unsigned int uiCS);
void usnd_vEnterCritSect(unsigned int uiCS);
void usnd_vLeaveCritSect(unsigned int uiCS);

typedef void (*tdpfn_vTimer)(unsigned int uiId, void *pv_Param);
struct tdstTimer;
tdstTimer *fn_uiCreateTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param);
void fn_vDeleteTimer(tdstTimer *p_stTimer);
}

namespace usnd
{
class CCritSect
{
public:
    CCritSect(void) : m_uiCritSect(usnd_uiCreateCritSect()) {}
    ~CCritSect() { if (m_uiCritSect) usnd_vDeleteCritSect(m_uiCritSect); }
    void f_vEnter(void) { if (m_uiCritSect) usnd_vEnterCritSect(m_uiCritSect); }
    void f_vLeave(void) { if (m_uiCritSect) usnd_vLeaveCritSect(m_uiCritSect); }
    unsigned int m_uiCritSect;
};

/* One for the programs, the actors' lists, the streams and their buffers: the game's thread goes through them
   from the program to the buffer, the sound's thread from the buffer to the program. */
extern CCritSect g_oPlayCritSect;

class CCritSectUser
{
public:
    CCritSectUser(CCritSect &ro_CritSect) : m_roCritSect(ro_CritSect) { m_roCritSect.f_vEnter(); }
    ~CCritSectUser() { m_roCritSect.f_vLeave(); }
    CCritSect &m_roCritSect;
};
}

#endif
