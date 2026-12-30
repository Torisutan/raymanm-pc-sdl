#ifndef NET_NETSTL_HPP
#define NET_NETSTL_HPP

#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <memory>
#include <algorithm>
#include <stdexcept>

extern "C"
{
#include "HMU.h"
#include "NET/netsession.h"   /* NET_fn_p_vMalloc, NET_fn_vFree */
}

#define NET_M_NewDelete \
    void *operator new(size_t uiSize) { return NET_fn_p_vMalloc(uiSize); } \
    void operator delete(void *p_vMem) { NET_fn_vFree(p_vMem); }

template <class T> class CNetAllocator
{
public:
    typedef T value_type;
    CNetAllocator(void) {}
    template <class U> CNetAllocator(const CNetAllocator<U> &) {}
    template <class U> bool operator==(const CNetAllocator<U> &) const { return true; }
    template <class U> bool operator!=(const CNetAllocator<U> &) const { return false; }
    static void *fn_p_vAlloc(size_t uiSize) { return NET_fn_p_vMalloc(uiSize); }
    static void fn_vFree(void *p_vMem) { NET_fn_vFree(p_vMem); }
    T *allocate(size_t uiNb) { return uiNb ? (T *)fn_p_vAlloc(uiNb * sizeof(T)) : 0; }
    void deallocate(T *p_Mem, size_t) { fn_vFree(p_Mem); }
};

template <class T> class CNetVector : public std::vector<T, CNetAllocator<T> >
{
public:
    CNetVector(void) {}
};

template <class K, class T> class CNetMap : public std::map<K, T, std::less<K>, CNetAllocator<std::pair<const K, T> > >
{
};

template <class T> class CNetQueue : public std::queue<T, std::deque<T, CNetAllocator<T> > >
{
};

typedef std::basic_string<char, std::char_traits<char>, CNetAllocator<char> > tdNetString;

#endif
