#ifndef SND_SNDTHREAD_HPP
#define SND_SNDTHREAD_HPP

extern "C"
{
struct tdstCritSect;
tdstCritSect *usnd_p_stCreateCritSect(void);
void usnd_vDeleteCritSect(tdstCritSect *p_stCritSect);
void usnd_vEnterCritSect(tdstCritSect *p_stCritSect);
void usnd_vLeaveCritSect(tdstCritSect *p_stCritSect);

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
    CCritSect(void) : m_p_stCritSect(usnd_p_stCreateCritSect()) {}
    ~CCritSect() { if (m_p_stCritSect) usnd_vDeleteCritSect(m_p_stCritSect); }
    void f_vEnter(void) { if (m_p_stCritSect) usnd_vEnterCritSect(m_p_stCritSect); }
    void f_vLeave(void) { if (m_p_stCritSect) usnd_vLeaveCritSect(m_p_stCritSect); }
    tdstCritSect *m_p_stCritSect;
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
