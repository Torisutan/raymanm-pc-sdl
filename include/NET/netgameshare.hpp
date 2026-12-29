#ifndef NET_NETGAMESHARE_HPP
#define NET_NETGAMESHARE_HPP

#include <windows.h>
#include <list>
#include "NET/netsession.h"

extern "C"
{
}

namespace ExtAlloc
{
class OverrideAllocOperators
{
public:
    OverrideAllocOperators(void) {}
    ~OverrideAllocOperators() {}
    void *operator new(size_t uiSize) { return FUN_0049CB30(uiSize); }
    void operator delete(void *p_vMem) { FUN_0049CB70(p_vMem); }
};

template <class T> class Allocator
{
public:
    typedef T         value_type;
    Allocator(void) {}
    template <class U> Allocator(const Allocator<U> &) {}
    T *allocate(size_t uiNb) { return (T *)FUN_0049CB30(uiNb * sizeof(T)); }
    void deallocate(T *p_Mem, size_t) { FUN_0049CB70(p_Mem); }
    template <class U> bool operator==(const Allocator<U> &) const { return true; }
    template <class U> bool operator!=(const Allocator<U> &) const { return false; }
};

template <class T> class list : public std::list<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    list(void) {}
};
}

struct CUnknown00000508
{
    char          a128_cTarget[128];
    char          a128_cSender[128];
    int           iUnknown100;
    unsigned char ucType;
    char          a1024_cText[1024];
};

struct CUnknown006276E4
{
    short wNbMessages;
    int   a_iOffsets[1];
};

class CUnknown004AE770 : public ExtAlloc::list<CUnknown00000508>
{
public:
    CUnknown004AE770(const char *szName, int iUnknown98);
    int FUN_004AE8A0(unsigned char ucType, const char *szSender, const char *szText);
    int FUN_004AE9B0(unsigned char ucType, const char *szTarget, char *p_cText, unsigned int uiSize, int bRemove);
    int FUN_004AEB50(void);
    int FUN_004AEBF0(void);
    int FUN_004AEC30(void);
    int FUN_004AED90(void);
    int FUN_004AEE30(unsigned char ucType, const char *szTarget, const char *szSender);

    int    m_bOpen;
    char   m_a128_cName[128];
    HANDLE m_hMapping;
    int    m_iUnknown98;
};

#endif
