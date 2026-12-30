#ifndef NET_NETGAMESTL_HPP
#define NET_NETGAMESTL_HPP

#include <stddef.h>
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
    void *operator new(size_t uiSize) { return NET_fn_p_vMalloc(uiSize); }
    void operator delete(void *p_vMem) { NET_fn_vFree(p_vMem); }
};
}

#include <ostream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>

namespace ExtAlloc
{
template <class T> class Allocator
{
public:
    typedef T value_type;
    Allocator(void) {}
    template <class U> Allocator(const Allocator<U> &) {}
    template <class U> bool operator==(const Allocator<U> &) const { return true; }
    template <class U> bool operator!=(const Allocator<U> &) const { return false; }
    T *allocate(size_t uiNb) { return (T *)NET_fn_p_vMalloc(uiNb * sizeof(T)); }
    void deallocate(T *p_Mem, size_t) { NET_fn_vFree(p_Mem); }
};
}

namespace ExtAlloc
{
template <class T> class vector : public std::vector<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    vector(void) {}
};

template <class K, class T> class map : public std::map<K, T, std::less<K>, Allocator<std::pair<const K, T> > >, public virtual OverrideAllocOperators
{
public:
    map(void) {}
    explicit map(const std::less<K> &r_o) : std::map<K, T, std::less<K>, Allocator<std::pair<const K, T> > >(r_o) {}
};

template <class K> class set : public std::set<K, std::less<K>, Allocator<K> >, public virtual OverrideAllocOperators
{
public:
    set(void) {}
    set(const set<K> &r_o) : std::set<K, std::less<K>, Allocator<K> >(r_o) {}
};

template <class T> class list : public std::list<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    list(void) {}
    list(const list<T> &r_o) : std::list<T, Allocator<T> >(r_o) {}
};
}

template <class T> class clPointerList : public ExtAlloc::list<T>
{
public:
    typedef std::list<T, ExtAlloc::Allocator<T> > tList;
    typedef typename tList::iterator iterator;
    typedef typename tList::reverse_iterator reverse_iterator;
    using tList::begin;
    using tList::end;
    using tList::rbegin;
    using tList::empty;
    virtual ~clPointerList() { clear(); }
    virtual void clear(void) { erase(begin(), end()); }
    virtual void pop_front(void)
    {
        if (!empty())
        {
            iterator oIt = begin();

            delete *oIt;
            *oIt = NULL;
            tList::pop_front();
        }
    }
    virtual void pop_back(void)
    {
        if (!empty())
        {
            reverse_iterator oIt = rbegin();   /* retail: rend(), which is no entry */

            delete *oIt;
            *oIt = NULL;
            tList::pop_back();
        }
    }
    virtual iterator erase(iterator oIt)
    {
        if (oIt != end())
        {
            delete *oIt;
            *oIt = NULL;
            tList::erase(oIt++);
        }
        return oIt;
    }
    virtual iterator erase(iterator oFirst, iterator oLast)
    {
        iterator oIt = oFirst;

        while (oIt != oLast && oIt != end())
        {
            delete *oIt;
            *oIt = NULL;
            ++oIt;
        }
        return tList::erase(oFirst, oLast);
    }
};

template <class K, class T> class clPointerMap : public ExtAlloc::map<K, T>
{
public:
    typedef std::map<K, T, std::less<K>, ExtAlloc::Allocator<std::pair<const K, T> > > tMap;
    typedef typename tMap::iterator iterator;
    using tMap::begin;
    using tMap::end;
    clPointerMap(void) {}
    clPointerMap(const std::less<K> &r_o) : ExtAlloc::map<K, T>(r_o) {}
    virtual ~clPointerMap() { clear(); }
    virtual void clear(void) { erase(begin(), end()); }
    virtual iterator erase(iterator oIt)
    {
        if (oIt != end())
        {
            delete (*oIt).second;
            (*oIt).second = NULL;
            tMap::erase(oIt++);
        }
        return oIt;
    }
    virtual int erase(iterator oFirst, iterator oLast)
    {
        int iNb = 0;

        for (iterator oIt = oFirst; oIt != oLast && oIt != end(); ++oIt)
        {
            delete (*oIt).second;
            (*oIt).second = NULL;
            iNb++;
        }
        tMap::erase(oFirst, oLast);
        return iNb;
    }
    virtual void erase(K oKey) { erase(this->find(oKey)); }
};

#endif
