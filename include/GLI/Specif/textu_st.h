#ifndef GLI_TEXTURE_ST_H
#define GLI_TEXTURE_ST_H


#ifdef __cplusplus
extern "C" {
#endif

typedef struct GLI_tdstTexture_
{
    int            bIsAvailable;
    unsigned char  ucIsLoaded;
    unsigned char  ucLoadPriority;
    unsigned char  ucIsLightMap;

    void          *p_vBitMap;
    void          *p_vColorTable;

    void          *p_stSpecParam;

    unsigned int   ulTextureCaps;

    unsigned short uwHeight;
    unsigned short uwWidth;

    unsigned short uwRealHeight;
    unsigned short uwRealWidth;

    MTH_tdxReal    xAddU;
    MTH_tdxReal    xAddV;
    int            lIncrementIsEnable;

    unsigned int   ulChromakeyColorRGBA;
    unsigned int   ulBlendColorRGBA;

    int            lNumberOfLod;
    unsigned int   ulCompressionCounter;
    unsigned int   ulTypeOfCompression;
    unsigned int   ulTypeOfMipMapping;
    struct GLI_tdstTexture_ *p_TextureOfSubstitution;

    unsigned char  ucBilinearMode;
    unsigned char  ucCyclingMode;

    char           szFileName[128];
} GLI_tdstTexture;

#ifdef __cplusplus
};
#endif

#endif
