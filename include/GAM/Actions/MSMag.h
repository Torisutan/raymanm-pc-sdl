#if !defined(__MSMagnet_H__)
#define __MSMagnet_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"
#include "MTH/MTH3D.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/InitEnum.h"

#undef EXTERN
#undef extern
#define EXTERN extern

#if defined(__cplusplus)
extern "C"
{
#endif
#include "MGT/MGTStruc.h"

#define MAGNETOFF			0
#define MAGNETON			1
#define MAGNETGROWING		2
#define MAGNETRECOVERING	3

#define MAGNET_STRENGTH_MODIFIED	1
#define MAGNET_NEARFAR_MODIFIED		2
#define MAGNET_POSITION_MODIFIED	4

typedef struct tdstMSMagnet_ * MS_tdxHandleToMSMagnet;

#define C_SectionMSMagnetDescription	"MSMagnet"
#define C_EntryMSMagnetChamp            "Champ"
#define C_EntryMagnetStatus             "Status"
#define C_EntryMagnetFar                "Far"
#define C_EntryMagnetNear               "Near"
#define C_EntryMagnetStrength           "Strength"
#define C_EntryMagnetDuration           "Duration"

#if defined(__cplusplus)
}
#endif

#endif
