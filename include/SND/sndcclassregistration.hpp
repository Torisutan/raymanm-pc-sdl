#ifndef SND_SNDCCLASSREGISTRATION_HPP
#define SND_SNDCCLASSREGISTRATION_HPP

class CClassRegistration
{
public:
    CClassRegistration(void);
    ~CClassRegistration() {}
    static CClassRegistration &fs_roGetInst(void);
    bool f_bRegisterClasses(void);
    bool m_bRegistered;
};

#endif
