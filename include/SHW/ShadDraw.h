/* SHW/ShadDraw.h -- functions of SHW/ShadDraw.c for other files. */
#ifndef SHW_SHADDRAW_H
#define SHW_SHADDRAW_H

struct HIE_tdstSuperObject_;
void SHW_fn_vFreeShadowBuffers(short hDevice);
unsigned char SHW_bDidCharacterHaveAShadowLastFrame(struct HIE_tdstSuperObject_* _hHandleOfCharacter);

#endif
