#ifndef _ANIM_H_
#define _ANIM_H_

#if _MSC_VER >= 1000
#pragma once
#endif


#ifndef __ANIM_S_H__
typedef struct tdstAnim3d_ tdstAnim3d;
#endif

struct HIE_tdstSuperObject_;
struct tdstFamilyList_;

#if defined(__cplusplus)
extern "C"
{
#endif

extern void ANI_fn_vFreeze(struct HIE_tdstSuperObject_ *hSuperObjPerso);
extern void ANI_fn_vUnFreeze(struct HIE_tdstSuperObject_ *hSuperObjPerso);

extern tdstAnim3d * fn_p_stLoadAnimationFile(char * szFileName,struct tdstFamilyList_ *p_stFamily);

#if defined(__cplusplus)
}
#endif

#endif
