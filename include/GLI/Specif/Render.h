/* GLI/Specif/Render.h -- the renderer: draws with the state of GLI/Specif/PC_DeviceState.h. Each system has its own behind these
 * functions, one of them is built: GLI/Specif/SDL_Render.c, on the Wii GLI/Specif/WII_Render.c */
#ifndef GLI_SPECIF_RENDER_H
#define GLI_SPECIF_RENDER_H

#include "GLI/Specif/PC_DeviceState.h"

/* the bits of a pixel, the highest first. In memory its lowest byte comes first, as in the files, on every machine */
typedef enum GLI_tdePixel_
{
    GLI_ePixelX8R8G8B8,
    GLI_ePixelA8R8G8B8,
    GLI_ePixelR8G8B8,
    GLI_ePixelR5G6B5,
    GLI_ePixelA1R5G5B5,
    GLI_ePixelA4R4G4B4
} GLI_tdePixel;

/* a picture in memory, line after line without gaps */
typedef struct GLI_tdstSurface_
{
    int            lWidth, lHeight;
    GLI_tdePixel   ePixel;
    unsigned char *p_ucPixels;
} GLI_tdstSurface;

/* the window is the one of GAM_fn_p_vGetWindow. A card that cannot do it ends the program with a message */
void GLI_fn_vStartRender(void *_p_vWindow, int lWidth, int lHeight);
void GLI_fn_vStopRender(void);
void GLI_fn_vResizePicture(int lWidth, int lHeight);      /* between two frames */
double GLI_fn_xGetRefreshRate(void);

/* what is drawn is collected and goes to the card at the end of the frame, or before when its order asks for it */
void GLI_fn_vGetPictureInWindow(int lWindowWidth, int lWindowHeight, int *p_lLeft, int *p_lTop, int *p_lWidth, int *p_lHeight);
void GLI_fn_vClearTarget(unsigned char bDepth, unsigned char bColor, unsigned int ulColor);
void GLI_fn_vSetViewport(int lLeft, int lTop, int lWidth, int lHeight);
int GLI_fn_lAddElement(GLI_tdstElementBuffers *p_stBuffers, int lPass);
/* the vertices of an element that does not change stay on the card: new buffers are told to the renderer, those that go away too, and
 * who changes vertices or colours counts ulChange up */
void GLI_fn_vInitKeptVertices(GLI_tdstElementBuffers *p_stBuffers);
void GLI_fn_vReleaseKeptVertices(GLI_tdstElementBuffers *p_stBuffers);
void GLI_fn_vDrawElement(int lFirstVertex, const short *d_xIndex, int lNbIndices, unsigned char bStrip);
void GLI_fn_vDrawSprites(const GLI_tdstSpriteVertex *d_stVertex, int lNbVertices, unsigned char bQuads);
void GLI_fn_vDrawScreen(const GLI_tdstScreenVertex *d_stVertex, int lNbVertices, unsigned char bQuads);
void GLI_fn_vPresent(void);
void GLI_fn_vWaitForScreen(void);
/* pictures between the frame before and this one, until GLI_fn_vEndPresentBetween, in place of GLI_fn_vPresent */
extern unsigned char GLI_g_ucInterpolation;
unsigned char GLI_fn_bCanPresentBetween(void);
unsigned char GLI_fn_bPresentBetween(float (*p_fn_xPart)(void), unsigned long long ulEnd);
void GLI_fn_vEndPresentBetween(void);

/* textures of the card, p_stSpecParam of a GLI_tdstTexture; the levels of a picture lie one after the other, each half the size
 * of the one before. A texture without levels can be drawn to */
void *GLI_fn_p_vCreateTexture(int lWidth, int lHeight, int lNbLevels);
void GLI_fn_vLoadTexture(void *_p_vTexture, int lWidth, int lHeight, int lNbLevels, GLI_tdePixel ePixel, const void *p_vPixels);
void GLI_fn_vReleaseTexture(void *_p_vTexture);
/* NULL: the screen */
void GLI_fn_vSetTarget(void *_p_vTexture, int lWidth, int lHeight);

/* pictures on the screen; one that is got belongs to the caller, who frees it with GLI_fn_vFreeSurfaceForBlit */
void GLI_fn_vBlitToTarget(const GLI_tdstSurface *p_stSurface, int lLeft, int lTop, int lWidth, int lHeight);
GLI_tdstSurface *GLI_fn_p_stGetPicture(unsigned char bPresented);

#endif
