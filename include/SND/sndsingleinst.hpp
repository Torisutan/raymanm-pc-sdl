#ifndef SND_SNDSINGLEINST_HPP
#define SND_SNDSINGLEINST_HPP


namespace usnd
{
template <class T> struct TSingleInst
{
    static T &fs_roGetLocal(void);
};

template <class T> inline T &TSingleInst<T>::fs_roGetLocal(void)
{
    static T o_Inst;

    return o_Inst;
}

}

#define SND_M_LookupSingleInst(T) usnd::TSingleInst<T>::fs_roGetLocal()

#endif
