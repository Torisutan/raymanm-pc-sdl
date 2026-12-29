#ifndef __PCSStruc_H__
#define __PCSStruc_H__

#include "HDL/HDL.h"

#ifdef PCS_MAIN

#ifdef  __cplusplus
struct COL_tdstCollideObject_;
extern "C" {
#endif

typedef struct tdstPhysicalCollSet_
{
   struct COL_tdstCollideObject_ *hZdm;
   struct COL_tdstCollideObject_ *hZdd;
   struct COL_tdstCollideObject_ *hZde;
   struct COL_tdstCollideObject_ *hZdr;

} tdstPhysicalCollSet;

#ifdef  __cplusplus
}
#endif

#endif

#endif
