/* test only, never in src/: the MPEG decoder (maplay, a library) as one that opens nothing, so MPEG sounds are silent */
#include "SND/sndsampledata.hpp"
using namespace usnd;
usnd::CUnknown0048F6A0::CUnknown0048F6A0(void) { m_bOpen = false; }
usnd::CUnknown0048F6A0::~CUnknown0048F6A0() {}
bool usnd::CUnknown0048F6A0::FUN_0048F750(CUnknown00487330 *, unsigned int) { return false; }
unsigned int usnd::CUnknown0048F6A0::FUN_0048F950(void *, unsigned int) { return 0; }
void usnd::CUnknown0048F6A0::FUN_0048FEA0(void) {}
usnd::CUnknown0048F6F0::CUnknown0048F6F0(void) {}
usnd::CUnknown0048F6F0::~CUnknown0048F6F0() {}
usnd::CUnknown0048F720::~CUnknown0048F720() {}
