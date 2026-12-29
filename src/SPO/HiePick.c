#include "CPA_std.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "HIE/HieSpObj.h"
#include "SPO/HiePick.h"
#include "HIE/HiePick.h"


/* 0x00408E00 */
MAT_tdstTransformation* GEO_fn_hCreateMatrix(void)
{
    MAT_tdstTransformation* hReturn;

    hReturn = (MAT_tdstTransformation *)HMU_fn_p_vMalloc(sizeof(MAT_tdstTransformation), 0);
    MAT_fn_vSetIdentity(hReturn);
    return hReturn;
}

