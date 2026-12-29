#include "CPA_std.h"
#include "MTH/MTH3D.h"
#include "GEO.h"
#include "GLD/GLD_Pub.h"
#include "GLI.h"
#include "GAM.h"
#include "TXT/DisplayText.h"
#include "GLI/u_Draw.h"
#include "GLI/Object.h"
#include "GLI/Material.h"
#include <stdlib.h>
#include "AGO/AGO_pub.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Tex.h"

unsigned char TXT_g_EndCode[2] = ":";
float TXT_g_CurrentHeightRatio = 1.0f;
float TXT_g_CurrentWidthRatio = 1.0f;
long TXT_g_GettingExtents = 0;
float g_fInterLetterRatio;
float g_fOOTexWidth = 0;
float g_fOOTexHeight = 0;
struct GLI_tdstMaterial_ *g_hMaterialForText = NULL;
long TXT_g_WeirdThing = 0;
float TXT_Time;
unsigned char g_ucPreviousChar;
GEO_tdstColor g_stCurrentColor;
GEO_tdstColor g_stColor;
float g_fLetterHeightMax;
unsigned char g_szTmpStringToDisplay[300];
GLD_tdstViewportAttributes *g_p_stVpt;
void *g_p_TextData;
float g_fCurrentSizeFontH;
float g_fCurrentSizeFontW;
unsigned char g_ucCurrentNumFont;
unsigned char g_ucCurrentNumTextureFont;
unsigned long TXT_g_ulDefaultColor;
_JFFTXT_ g_JFFTXT[200];
float TXT_g_StringExtents[4];
_tdstFont g_ListOfFonts[50];
_tdstBitmapFont g_TabBitmapFont[50];
unsigned char g_NbFont = 0;
unsigned char g_ucNbFontBitmap = 0;

extern void TXT_ChangeDefaultColor(float xR, float xG, float xB);
extern void TXT_vInit(void);

/* 0x0053F3F0 */
void fn_vInitFont(void)
{
    g_NbFont = 0;
    g_ucNbFontBitmap = 0;
    TXT_ChangeDefaultColor(1.0f, 1.0f, 1.0f);
    TXT_vInit();
}

/* 0x0053F420 */
void FUN_0053F420(int _iStringNumber)
{
    _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseGame = 1;
}

/* 0x0053F440 */
void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber)
{
    _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseInventory = 1;
}

extern unsigned char g_ucCurrentViewport;
extern char g_bCanResize2DSpriteWithPercentAccordingToViewportRatio;
extern void TXT_vDrawString(GLD_tdstViewportAttributes* p_stVpt, _JFFTXT_* p);
extern double TXT_fn_fGetKerning(unsigned char ucFont, unsigned char ucFirst, unsigned char ucSecond, _tdstDefCharacter* p_stDefC);
static int TXT_bFirstAlert = 1;
extern void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H);
extern double TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW);
extern double TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH);
extern void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, _JFFTXT_* p);
extern void TXT_vReinitStates(void);
extern unsigned char GLI_g_bUnknown6152EC;

static __inline unsigned int TXT_strlen(const char *s)
{
    unsigned int n = 0;
    while (s[n]) n++;
    return n;
}
static __inline char *TXT_strchr(char *s, char c)
{
    while (*s && *s != c) s++;
    return *s ? s : NULL;
}
static __inline void TXT_memcpy(char *d, char *s, unsigned int n)
{
    while (n--) *d++ = *s++;
}
static __inline int TXT_atoi(char *s)
{
    int n = 0;
    while (*s) n = n * 10 + (*s++ - '0');
    return n;
}

/* 0x0053F460 */
void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        p->pString = pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

/* 0x0053F4D0 */
void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, float xSize, char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        p->pString = pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->xTempSize = xSize;
        p->bOther = 0x60;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

/* 0x0053F540 */
void JFFTXT_vAddText(int StringNumber, MTH3D_tdstVector* p_stPosition, unsigned char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        p->pString = (char *)pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->ucDrawThisStringDuringSaveGame = 1;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        p->DestinationViewport = 255;
    }
}

/* 0x0053F5A0 */
void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->ulColor = (ulRed << 16) | (ulGreen << 8) | ulBlue;
    }
}

/* 0x0053F5D0 */
void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->ucTransparency = ulTransparence;
    }
}

/* 0x0053F5F0 */
void TXT_vDoFadeIn(int StringNumber)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->bOther = 1;
        p_stJFFTXT->ucTransparency = 1;
    }
}

/* 0x0053F610 */
void TXT_vDoFadeOut(int StringNumber)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->bOther = 2;
    }
}

/* 0x0053F630 */
void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        if (bOnOff)
            p_stJFFTXT->bOther |= 8;
        else
            p_stJFFTXT->bOther &= ~8;
    }
}

/* 0x0053F670 */
void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        switch (ID) {
        case 0:
            p->ucTransparency = (int)xParameter;
            break;
        case 2:
            p->bOther = 1;
            if (!p->ucTransparency) {
                p->ucTransparency = 1;
            }
            break;
        case 3:
            p->bOther = 2;
            break;
        case 4:
            p->a3_Pos[2] = xParameter;
            break;
        case 5:
            if ((int)xParameter == 0) {
                p->bOther &= ~4;
                break;
            }
            else {
                p->bOther |= 4;
                p->EffectParameter = (int)xParameter;
            }
            break;
        case 6:
            if (xParameter == 1.0f) {
                p->bOther |= 8;
            }
            else {
                p->bOther &= ~8;
            }
            break;
        case 7:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x10;
                p->ucForcedColor = 0;
                break;
            case 1:
                p->bOther |= 0x10;
                p->ucForcedColor = 1;
                break;
            case 2:
                p->bOther |= 0x10;
                p->ucForcedColor = 2;
                break;
            case 3:
                p->bOther |= 0x10;
                p->ucForcedColor = 3;
                break;
            }
            break;
        case 8:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x80;
                break;
            case 1:
                p->bOther |= 0x80;
            }
            break;
        }
    }
}

/* 0x0053F7C0 */
void JFFTXT_vModifyCaracter(int StringNumber, int Position, int newcar)
{
    _JFFTXT_* p;
    unsigned char* s;

    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        if (p->pString != 0)
        {
            s = (unsigned char*)p->pString;
            s += Position;
            *s = newcar;
        }
    }
}

/* 0x0053F7F0 */
void TXT_vAffiche(GLD_tdstViewportAttributes* p_stVpt, float fFrameLenght)
{
    _JFFTXT_* p;
    int i;
    unsigned char ucDrawThisString;
    int trsp;
    MTH3D_tdstVector x1;
    MTH3D_tdstVector x2;

    FUN_0040E890();
    for (i = 0; i < 200; i++)
    {
        p = &g_JFFTXT[i];
        if (p->ucTransparency && p->pString && (p->DestinationViewport == g_ucCurrentViewport))
        {
            if (!fn_bIsEngineInPause() || p->ucDrawThisStringDuringPauseGame)
            {
                if (p->bOther & 1)
                {
                    trsp = p->ucTransparency - (int)((double)fFrameLenght * -200.0f);
                    if (trsp >= 255)
                    {
                        trsp = 255;
                        p->bOther &= 0xFE;
                    }
                    p->ucTransparency = trsp;
                }
                else if (p->bOther & 2)
                {
                    trsp = p->ucTransparency - (int)((double)fFrameLenght * 200.0f);
                    if (trsp <= 0)
                    {
                        trsp = 0;
                        p->bOther &= 0xFD;
                    }
                    p->ucTransparency = trsp;
                }

                if (p->bOther & 8)
                {
                    GLI_g_bUnknown6152EC = 0;
                    if (p->bOther & 0x40)
                        g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 0;
                    else
                        g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 1;
                    x1.xX = p->a3_Pos[0] * (double)p_stVpt->dwWidth * 0.001f;
                    x1.xY = p->a3_Pos[1] * (double)p_stVpt->dwHeight * 0.001f;
                    TXT_g_StringExtents[2] = x1.xX;
                    TXT_g_StringExtents[0] = x1.xX;
                    TXT_g_StringExtents[3] = x1.xY;
                    TXT_g_StringExtents[1] = x1.xY;
                    TXT_vReinitStates();
                    TXT_g_GettingExtents = 1;
                    TXT_vDrawString(p_stVpt, p);
                    TXT_g_GettingExtents = 0;
                    TXT_vReinitStates();

                    x1.xX = MTH_M_xSub((double)TXT_g_StringExtents[0] * 100.0f / (double)p_stVpt->dwWidth, 1.0f);
                    x1.xY = MTH_M_xSub((double)TXT_g_StringExtents[1] * 100.0f / (double)p_stVpt->dwHeight, 1.0f);
                    x2.xX = MTH_M_xAdd((double)TXT_g_StringExtents[2] * 100.0f / (double)p_stVpt->dwWidth, 1.0f);
                    x2.xY = MTH_M_xAdd((double)TXT_g_StringExtents[3] * 100.0f / (double)p_stVpt->dwHeight, 1.0f);
                    GLI_vDisplayFrame(&x1, &x2, MTH_M_xMul(p->ucTransparency, 0.7f), p_stVpt);
                    GLI_g_bUnknown6152EC = 1;
                    g_bCanResize2DSpriteWithPercentAccordingToViewportRatio = 1;
                }
                GLI_vSetGlobalAlpha((double)p->ucTransparency);
                TXT_vDrawString(p_stVpt, p);
            }
        }
    }
    FUN_0040E8B0();
    GLI_g_bUnknown6152EC = 0;
}

/* 0x0053FA40 */
void TXT_vInit(void)
{
    int i;
    static unsigned char ucInitOnlyOnce = 1;

    for (i = 0; i < 200; i++)
    {
        g_JFFTXT[i].pString = 0;
        g_JFFTXT[i].ucTransparency = 0;
        g_JFFTXT[i].bFrozenDisplay = 0;
        g_JFFTXT[i].bOther = 0;
        g_JFFTXT[i].EffectParameter = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        if (ucInitOnlyOnce)
        {
            g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
            g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        }
    }

    TXT_g_ulDefaultColor = 0xffffffff;
    ucInitOnlyOnce = 0;
}

/* 0x0053FA90 */
void TXT_ChangeDefaultColor(float xR, float xG, float xB)
{
    TXT_g_ulDefaultColor = (int)((double)xR * 255.0f) << 16;
    TXT_g_ulDefaultColor |= (int)((double)xG * 255.0f) << 8;
    TXT_g_ulDefaultColor |= (int)((double)xB * 255.0f);
}

/* 0x0053FAE0 */
double TXT_fn_fGetKerning(unsigned char ucFont, unsigned char ucFirst, unsigned char ucSecond, _tdstDefCharacter* p_stDefC)
{
    unsigned short i;
    _tdstFont* p_stFont = &g_ListOfFonts[ucFont];

    for (i = 0; i < p_stFont->uwNbKerning; i++)
    {
        if (p_stFont->TabOfKerningPairsNotNull[i].wFirst == ucFirst && p_stFont->TabOfKerningPairsNotNull[i].wSecond == ucSecond)
        {
            if (p_stDefC->uwXBlackBox == 0)
                return 0.0f;
            {
                double fKern = (double)p_stDefC->uwW / (double)p_stDefC->uwXBlackBox;
                fKern *= p_stFont->TabOfKerningPairsNotNull[i].wKernAmount;
                return fKern;
            }
        }
    }
    return 0.0f;
}

#define TXT_M_xRand(x, y) MTH_M_xRandom(x, y)

/* 0x0053FBB0 */
double fn_fDrawAChar(float fX, float fY, unsigned char cChar)
{
    float fUorigin;
    float fVorigin;
    float fU;
    float fV;
    float fHeight;
    float fWidth;
    _tdstDefCharacter stDefC;
    float fKerning;
    float dx1;
    float dx2;
    float dy1;
    float dy2;
    float alphaval;

    stDefC = g_ListOfFonts[g_ucCurrentNumFont].TabOfCharacter[cChar];

    if (!stDefC.ucDef)
        return 16.0f;

    if (stDefC.ucRefToFontBitmap != g_ucCurrentNumTextureFont)
    {
        g_ucCurrentNumTextureFont = stDefC.ucRefToFontBitmap;
        g_p_TextData = g_TabBitmapFont[stDefC.ucRefToFontBitmap].p_TextureData;
        TEX_fn_vSetTextureCaps(g_p_TextData, TEX_fn_lGetTextureCaps(g_p_TextData) | 0x200);
        GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
        GLI_xSetMaterialTexture(g_hMaterialForText, g_p_TextData);
        g_fOOTexWidth = 1.0f / (double)TEX_fn_lGetTextureRealWidth(g_p_TextData);
        g_fOOTexHeight = 1.0f / (double)TEX_fn_lGetTextureRealHeight(g_p_TextData);
    }

    fUorigin = (double)stDefC.uwX;
    fVorigin = (double)stDefC.uwY;
    fU = (double)stDefC.uwW;
    fV = (double)stDefC.uwH;
    fUorigin *= g_fOOTexWidth;
    fVorigin *= g_fOOTexHeight;
    fU *= g_fOOTexWidth;
    fV *= g_fOOTexHeight;
    fWidth = g_fCurrentSizeFontW * (double)stDefC.uwW;
    fHeight = g_fCurrentSizeFontW * (double)stDefC.uwH;
    fWidth = TXT_g_CurrentWidthRatio * (fWidth * (0.0015625f * (double)g_p_stVpt->dwWidth));
    fHeight = TXT_g_CurrentHeightRatio * (fHeight * (0.0020833f * (double)g_p_stVpt->dwHeight));

    if (!g_ucPreviousChar)
        fKerning = 0.0f;
    else
        fKerning = TXT_fn_fGetKerning(g_ucCurrentNumFont, g_ucPreviousChar, cChar, &stDefC);
    fX += (double)g_fCurrentSizeFontW * fKerning;

    fY -= fHeight;
    fY += 0.0020833f * (g_fCurrentSizeFontW * (TXT_g_CurrentHeightRatio * ((double)g_p_stVpt->dwHeight * (double)stDefC.wYBaseLine)));

    if (!TXT_g_GettingExtents)
    {
        if (TXT_g_WeirdThing)
        {
            dx1 = MTH_M_xRandomOfValues(-0.7f * fWidth, 0.0f);
            dx2 = MTH_M_xRandomOfValues(0.0f, (double)0.7f * fWidth);
            dy1 = MTH_M_xRandomOfValues(-0.7f * fHeight, 0.0f);
            dy2 = MTH_M_xRandomOfValues(0.0f, (double)0.7f * fHeight);

            alphaval = GLI_vGetGlobalAlpha();
            GLI_vSetGlobalAlpha(TXT_M_xRand(80.0f, 200.0f));

            GLI_vDraw2DSpriteWithUVWithOptimization(g_p_stVpt, fX + dx1, (double)dx2 + fWidth + fX, fY + dy1, (double)dy2 + fHeight + fY, fUorigin + fU, fUorigin, 1.0f - ((double)fVorigin + fV), 1.0f - fVorigin, g_hMaterialForText);

            GLI_vSetGlobalAlpha(alphaval);
        }
        else
        {
            GLI_vDraw2DSpriteWithUVWithOptimization(g_p_stVpt, fX, fX + fWidth, fY, fY + fHeight, fUorigin + fU, fUorigin, 1.0f - ((double)fVorigin + fV), 1.0f - fVorigin, g_hMaterialForText);
        }
    }
    else
    {
        if (fX < TXT_g_StringExtents[0]) TXT_g_StringExtents[0] = fX;
        if (fY < TXT_g_StringExtents[1]) TXT_g_StringExtents[1] = fY;
        if ((double)fX + fWidth > TXT_g_StringExtents[2]) TXT_g_StringExtents[2] = fX + fWidth;
        if ((double)fY + fHeight > TXT_g_StringExtents[3]) TXT_g_StringExtents[3] = fY + fHeight;
    }

    if (fHeight > g_fLetterHeightMax)
        g_fLetterHeightMax = fHeight;

    g_ucPreviousChar = cChar;
    return fWidth + (double)g_fCurrentSizeFontW * fKerning;
}

/* 0x005400A0 */
void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, _JFFTXT_* p)
{
    unsigned char* szTmp;
    unsigned char* szTmp2;
    unsigned char szNum[5];
    float fCurX;
    unsigned short L;
    unsigned short i;

    fCurX = fX;

    if (p->bOther & 0x80)
        TXT_g_WeirdThing = 1;

    L = TXT_strlen((char*)szText);
    for (i = 0; i < L; i++)
    {
        switch (szText[i])
        {
        case '\\':
            i++;
            switch (szText[i])
            {
            case 'f':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];

                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_ucCurrentNumFont = TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'z':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];

                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_fCurrentSizeFontW = 0.004901961f * (double)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'c':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xR = 0.003921569f * (double)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xG = 0.003921569f * (double)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                {
                    if (TXT_bFirstAlert)
                    {
                        char Str[100];

                        TXT_bFirstAlert = 0;
                        sprintf(Str, "Num = %d, String = %s", p - g_JFFTXT, p->pString);
                        Erm_fn_iMessageBox(Str, "Bad Text", 0);
                    }
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                }
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                ((char*)szNum)[szTmp2 - szTmp] = 0;
                g_stColor.xB = 0.003921569f * (double)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                if (g_stColor.xR == 0.0f && g_stColor.xG == 0.0f && g_stColor.xB == 0.0f)
                {
                    g_stColor.xR = MTH_M_xMul((double)((p->ulColor >> 16) & 0xFF), 0.003921569f);
                    g_stColor.xG = MTH_M_xMul((double)((p->ulColor >> 8) & 0xFF), 0.003921569f);
                    g_stColor.xB = MTH_M_xMul((double)(p->ulColor & 0xFF), 0.003921569f);
                }
                GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
                break;
            default:
                fCurX += fn_fDrawAChar(fCurX, fY, szText[i - 1]);
                fCurX += fn_fDrawAChar(fCurX, fY, szText[i]);
                break;
            }
            break;
        default:
            fCurX += fn_fDrawAChar(fCurX, fY, szText[i]);
            break;
        }

        if (TXT_g_GettingExtents)
        {
            if (fCurX < TXT_g_StringExtents[0]) TXT_g_StringExtents[0] = fCurX;
            if (fCurX > TXT_g_StringExtents[2]) TXT_g_StringExtents[2] = fCurX;
        }
    }

    TXT_g_WeirdThing = 0;
}

/* 0x00540720 */
double TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW)
{
    double fWidth;

    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 16.0f;
    fWidth = (double)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwW;
    fWidth = TXT_g_CurrentWidthRatio * (fWidth * (0.0015625f * (double)g_p_stVpt->dwWidth));
    return fSizeW * fWidth;
}

/* 0x005407B0 */
double TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH)
{
    double fHeight;

    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 66.0f;
    fHeight = (double)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwH;
    fHeight = TXT_g_CurrentHeightRatio * (fHeight * (0.0020833f * (double)g_p_stVpt->dwHeight));
    fHeight += 0.0020833f * (TXT_g_CurrentHeightRatio * ((double)g_p_stVpt->dwHeight * (double)g_ListOfFonts[ucFont].TabOfCharacter[cChar].wYBaseLine));
    return fSizeH * fHeight;
}

/* 0x00540860 */
void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H)
{
    float fPixelSize = 0.0f;
    float fHeightMax = 0.0f;
    float fCurrentSizeFont = g_fCurrentSizeFontW;
    unsigned char ucCurrentNumFont = g_ucCurrentNumFont;
    unsigned char* szTmp;
    unsigned char* szTmp2;
    unsigned char szNum[5];
    unsigned short i;
    unsigned short L;

    L = TXT_strlen((char*)szText);
    for (i = 0; i < L; i++)
    {
        switch (szText[i])
        {
        case '\\':
            i++;
            switch (szText[i])
            {
            case 'f':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                szNum[szTmp2 - szTmp] = 0;
                ucCurrentNumFont = TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'z':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                TXT_memcpy((char*)szNum, (char*)szTmp, szTmp2 - szTmp);
                szNum[szTmp2 - szTmp] = 0;
                fCurrentSizeFont = 0.004901961f * (double)TXT_atoi((char*)szNum);
                i += TXT_strlen((char*)szNum) + 1;
                break;
            case 'c':
                szTmp = szText + i + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                i += szTmp2 - szTmp + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, ':');
                i += szTmp2 - szTmp + 1;
                szTmp = szTmp2 + 1;
                szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, TXT_g_EndCode[0]);
                if (!szTmp2)
                    szTmp2 = (unsigned char*)TXT_strchr((char*)szTmp, '\\');
                i += szTmp2 - szTmp + 1;
                break;
            case 'j':
                i++;
                break;
            default:
                fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i - 1], ucCurrentNumFont, fCurrentSizeFont);
                fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i], ucCurrentNumFont, fCurrentSizeFont);
                break;
            }
            break;
        default:
            {
                double fCharHeight;

                fPixelSize += TXT_fn_fGetCharPixelWidth(szText[i], ucCurrentNumFont, fCurrentSizeFont);
                fCharHeight = TXT_fn_fGetCharPixelHeight(szText[i], ucCurrentNumFont, fCurrentSizeFont);
                if (fCharHeight > fHeightMax)
                    fHeightMax = fCharHeight;
            }
            break;
        }
    }
    *W = fPixelSize;
    *H = fHeightMax;
}

/* 0x00540BB0 */
void TXT_vDrawString(GLD_tdstViewportAttributes * p_stVpt, _JFFTXT_ * p)
{
    unsigned short L;
    unsigned char* pDest;
    unsigned char* szDisplayString;
    unsigned char g_ucFormatCenter;
    double fRatioVpt;
    float fX;
    float fY;
    unsigned char* szString;

    g_p_stVpt = p_stVpt;
    g_ucCurrentNumFont = 0;
    g_fCurrentSizeFontW = 1.0f;

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
    fRatioVpt = (double)p_stVpt->dwHeight / (double)p_stVpt->dwWidth;
    if (fRatioVpt > 0.75f)
    {
        TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
    }
    else if (fRatioVpt < 0.75f)
    {
        TXT_g_CurrentWidthRatio = fRatioVpt * (float)(1.0f / 0.75f);
    }

    g_stColor.xR = MTH_M_xMul((double)((p->ulColor >> 16) & 0xFF), 0.003921569f);
    g_stColor.xG = MTH_M_xMul((double)((p->ulColor >> 8) & 0xFF), 0.003921569f);
    g_stColor.xB = MTH_M_xMul((double)(p->ulColor & 0xFF), 0.003921569f);
    g_stColor.xA = 1.0f;

    GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
    GLI_vSetGlobalAlpha((double)p->ucTransparency);

    szString = (unsigned char*)p->pString;
    if (szString)
    {
        fY = p->a3_Pos[1] * (double)p_stVpt->dwHeight * 0.001f;

        if (TXT_g_GettingExtents)
        {
            if (fY < TXT_g_StringExtents[1]) TXT_g_StringExtents[1] = fY;
            if (fY > TXT_g_StringExtents[3]) TXT_g_StringExtents[3] = fY;
        }

        g_ucCurrentNumTextureFont = 50;

        g_ucFormatCenter = 1;

        do
        {
            float H, Lp;
            g_fLetterHeightMax = 0.0f;
            pDest = (unsigned char*)strstr((char*)szString, "\\l");
            if (pDest)
            {
                L = pDest - szString;
                pDest += 2;
            }
            else
            {
                L = TXT_strlen((char*)szString);
            }
            TXT_memcpy((char*)g_szTmpStringToDisplay, (char*)szString, L);
            szDisplayString = g_szTmpStringToDisplay;
            g_szTmpStringToDisplay[L] = 0;
            szString = pDest;

            fX = p->a3_Pos[0] * (double)p_stVpt->dwWidth * 0.001f;

            if (g_szTmpStringToDisplay[0] == '\\')
            {
                switch (g_szTmpStringToDisplay[1])
                {
                case 'j':
                    switch (g_szTmpStringToDisplay[2])
                    {
                    case 'c':
                        g_ucFormatCenter = 3;
                        break;
                    case 'l':
                        g_ucFormatCenter = 1;
                        break;
                    case 'r':
                        g_ucFormatCenter = 2;
                        break;
                    }
                    szDisplayString += 3;
                    break;
                }
            }

            switch (g_ucFormatCenter)
            {
            case 3:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= (double)Lp * 0.5f;
                break;
            case 1:
                break;
            case 2:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= Lp;
                break;
            }
            TXT_vDrawAStringOnLine(fX, fY, szDisplayString, p);

            fY += (4.0 + g_fLetterHeightMax);
        } while (pDest);
    }

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
}

/* 0x00540EB0 */
void TXT_GetBoundingBox(int Index, int* x1, int* y1, int* x2, int* y2)
{
    GLD_tdstViewportAttributes* p_stVpt;
    _JFFTXT_* p;
    double fRatioVpt;
    float W;
    float H;

    *y2 = 0;
    *x2 = 0;
    *y1 = 0;
    *x1 = 0;
    p = &g_JFFTXT[Index];
    if (p->pString)
    {
        if (p->DestinationViewport != 255)
            p_stVpt = &g_stEngineStructure.a_stViewportAttr[p->DestinationViewport];
        else
            p_stVpt = &g_stEngineStructure.a_stFixViewportAttr[0];
        TXT_g_CurrentWidthRatio = 1.0f;
        TXT_g_CurrentHeightRatio = 1.0f;
        g_p_stVpt = p_stVpt;
        fRatioVpt = (double)p_stVpt->dwHeight / (double)p_stVpt->dwWidth;
        if (fRatioVpt > 0.75f)
            TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
        else if (fRatioVpt < 0.75f)
            TXT_g_CurrentWidthRatio = fRatioVpt * (float)(1.0f / 0.75f);

        ComputePixelWidthAndHeightOfString((unsigned char *)p->pString, &W, &H);
        *x1 = (int)((double)p->a3_Pos[0] * 0.1f);
        if (p->pString[0] == '\\')
        {
            switch (p->pString[1])
            {
            case 'j':
                switch (p->pString[2])
                {
                case 'c':
                    *x1 = (int)((double)p->a3_Pos[0] * 0.1f - (double)W * 50.0f / p_stVpt->dwWidth);
                    break;
                case 'l':
                    *x1 = (int)((double)p->a3_Pos[0] * 0.1f);
                    break;
                case 'r':
                    *x1 = (int)((double)p->a3_Pos[0] * 0.1f - (double)W * 100.0f / p_stVpt->dwWidth);
                    break;
                }
                break;
            }
        }
        *y2 = (int)((double)p->a3_Pos[1] * 0.1f);
        *y1 = (int)(*y2 - (double)H * 100.0f / p_stVpt->dwHeight);
        *x2 = (int)((double)W * 100.0f / p_stVpt->dwWidth + *x1);
    }
}

/* 0x005410A0 */
void TXT_vReinitStates(void)
{
    g_ucCurrentNumTextureFont = 50;
    g_fCurrentSizeFontW = 1.0f;
    g_ucCurrentNumFont = 0;
}

/* 0x005410C0 */
void FUN_005410C0(void)
{
    fn_vInitFont();
}
