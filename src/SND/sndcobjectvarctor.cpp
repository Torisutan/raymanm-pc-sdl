#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x0048E460 */
usnd::CObjectVar::CObjectVar(const sstring &ro_Name) : CVar(ro_Name), m_poValue(NULL)
{
}
