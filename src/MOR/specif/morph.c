#include "HIE/HieSpObj.h"
#include "MOR/Specif/morph.h"

extern MOR_tdstMorphStruct g_MorphTasksList[50];

/* 0x0053AD00 */
PO_tdstPhysicalObject* MOR_fn_hGetMorphedObject(short _xIndex)
{
    return g_MorphTasksList[(int)_xIndex].pMorphedPhysicalObject;
}
