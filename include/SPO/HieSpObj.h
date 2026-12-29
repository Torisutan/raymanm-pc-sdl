/* SPO/HieSpObj.h -- functions of SPO/HieSpObj.c for other files. */
#ifndef SPO_HIESPOBJ_H
#define SPO_HIESPOBJ_H

struct HIE_tdstSuperObject_;
void HIE_fn_SO_vSetOutLineMode(struct HIE_tdstSuperObject_ * _hSO, char bMode, unsigned int ulColor);
void HIE_fn_SO_SetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO, int _lTop, int _lLeft, int _lBottom, int _lRight);
void HIE_fn_SO_UnsetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO);

#endif
