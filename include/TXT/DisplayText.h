#ifndef __DISPLAYTEXT_H__
#define __DISPLAYTEXT_H__

#include "MTH/MTH3D.h"

typedef struct _tdstDefCharacter
{
	unsigned short uwX;
	unsigned short uwY;
	unsigned short uwH;
	unsigned short uwW;
	unsigned short uwXBlackBox;
	short wYBaseLine;
	unsigned char ucRefToFontBitmap;
	unsigned char ucDef;
} _tdstDefCharacter;

typedef struct tdstKerningPair
{
	short wFirst;
	short wSecond;
	short wKernAmount;
} tdstKerningPair;

typedef struct _tdstFont
{
	_tdstDefCharacter TabOfCharacter[256];
	tdstKerningPair TabOfKerningPairsNotNull[200];
	unsigned short uwNbKerning;
} _tdstFont;

typedef struct _tdstBitmapFont
{
	struct GLI_tdstTexture_ *p_TextureData;
} _tdstBitmapFont;

typedef struct _JFFTXT_
{
	char *pString;
	float a3_Pos[3];
	float xTempSize;
	unsigned long ulColor;
	unsigned char ucTransparency;
	unsigned char bFrozenDisplay;
	unsigned char bOther;
	long EffectParameter;
	unsigned char ucForcedColor;
	unsigned char DestinationViewport;
	unsigned char ucDrawThisStringDuringPauseGame;
	unsigned char ucDrawThisStringDuringPauseInventory;
	unsigned char ucDrawThisStringDuringSaveGame;
} _JFFTXT_;

extern _JFFTXT_ g_JFFTXT[200];
extern _tdstFont g_ListOfFonts[50];
extern _tdstBitmapFont g_TabBitmapFont[50];
extern unsigned char g_NbFont;
extern unsigned char g_ucNbFontBitmap;
extern unsigned long TXT_g_ulDefaultColor;

void TXT_GetBoundingBox(int Index, int *x1, int *y1, int *x2, int *y2);

struct GLD_tdstViewportAttributes_;
void TXT_ChangeDefaultColor(float xR, float xG, float xB);
void TXT_vInit(void);
void TXT_PauseIWantToDrawThisStringNumber(int _iStringNumber);
void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber);
void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, char* pszString, float xParameter);
void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, float xSize, char* pszString, float xParameter);
void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue);
void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence);
void TXT_vDoFadeIn(int StringNumber);
void TXT_vDoFadeOut(int StringNumber);
void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff);
void TXT_vAffiche(struct GLD_tdstViewportAttributes_* p_stVpt, float fFrameLenght);
void TXT_fn_vInitFont(void);

#endif
