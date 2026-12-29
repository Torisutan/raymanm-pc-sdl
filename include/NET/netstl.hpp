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
#include "NET/netsession.h"   /* FUN_0049CB30, FUN_0049CB70 */
}

template <class T> class CUnknownAllocator
{
public:
    typedef T value_type;
    CUnknownAllocator(void) {}
    template <class U> CUnknownAllocator(const CUnknownAllocator<U> &) {}
    template <class U> bool operator==(const CUnknownAllocator<U> &) const { return true; }
    template <class U> bool operator!=(const CUnknownAllocator<U> &) const { return false; }
    static void *fn_p_vAlloc(size_t uiSize) { return FUN_0049CB30(uiSize); }
    static void fn_vFree(void *p_vMem) { FUN_0049CB70(p_vMem); }
    T *allocate(size_t uiNb) { return uiNb ? (T *)fn_p_vAlloc(uiNb * sizeof(T)) : 0; }
    void deallocate(T *p_Mem, size_t) { fn_vFree(p_Mem); }
};

template <class T> class CUnknownVector : public std::vector<T, CUnknownAllocator<T> >
{
public:
    CUnknownVector(void) {}
};

template <class K, class T> class CUnknownMap : public std::map<K, T, std::less<K>, CUnknownAllocator<std::pair<const K, T> > >
{
};

template <class T> class CUnknownQueue : public std::queue<T, std::deque<T, CUnknownAllocator<T> > >
{
};

typedef std::basic_string<char, std::char_traits<char>, CUnknownAllocator<char> > tdNetString;

#endif
