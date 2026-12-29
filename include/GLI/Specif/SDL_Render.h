/* GLI/Specif/SDL_Render.h -- the renderer: draws with the state of GLI/Specif/PC_DeviceState.h through SDL_GPU */
#ifndef GLI_SPECIF_SDL_RENDER_H
#define GLI_SPECIF_SDL_RENDER_H

#include "GLI/Specif/PC_DeviceState.h"

unsigned char GLI_fn_bStartRender(SDL_Window *p_stWindow, long lWidth, long lHeight);
void GLI_fn_vStopRender(void);
double GLI_fn_xGetRefreshRate(void);

/* what is drawn is collected and goes to the card at the end of the frame, or before when its order asks for it */
void GLI_fn_vClearTarget(unsigned char bDepth, unsigned char bColor, unsigned long ulColor);
void GLI_fn_vSetViewport(long lLeft, long lTop, long lWidth, long lHeight);
long GLI_fn_lAddElement(GLI_tdstElementBuffers *p_stBuffers, long lPass);
void GLI_fn_vDrawElement(long lFirstVertex, const short *d_xIndex, long lNbIndices, unsigned char bStrip);
void GLI_fn_vDrawSprites(const GLI_tdstSpriteVertex *d_stVertex, long lNbVertices, unsigned char bQuads);
void GLI_fn_vDrawScreen(const GLI_tdstScreenVertex *d_stVertex, long lNbVertices, unsigned char bQuads);
void GLI_fn_vPresent(void);

/* textures; the levels of a picture lie one after the other, each half the size of the one before.
 * A texture without levels can be drawn to */
SDL_GPUTexture *GLI_fn_p_stCreateTexture(long lWidth, long lHeight, long lNbLevels);
void GLI_fn_vLoadTexture(SDL_GPUTexture *p_stTexture, long lWidth, long lHeight, long lNbLevels, SDL_PixelFormat eFormat, const void *p_vPixels);
void GLI_fn_vReleaseTexture(SDL_GPUTexture *p_stTexture);
/* NULL: the screen */
void GLI_fn_vSetTarget(SDL_GPUTexture *p_stTexture, long lWidth, long lHeight);

/* pictures on the screen; a picture that is got belongs to the caller */
void GLI_fn_vBlitToTarget(SDL_Surface *p_stSurface, const SDL_Rect *p_stDest);
SDL_Surface *GLI_fn_p_stGetPicture(unsigned char bPresented);

#endif
