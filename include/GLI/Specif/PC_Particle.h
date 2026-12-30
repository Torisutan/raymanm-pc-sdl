/* GLI/Specif/PC_Particle.h -- functions of GLI/Specif/PC_Particle.c for other files. */
#ifndef GLI_SPECIF_PC_PARTICLE_H
#define GLI_SPECIF_PC_PARTICLE_H
#include "MTH/MTH3D.h"
#include "GAM/STRUCTUR/Objects.h"
#include "HDL/HDL.h"

typedef struct GLI_tdstParticle_
{
    MTH3D_tdstVector stPosition;
    long             lNotUsed0C;
    GEO_tdstColor    stColor;
    unsigned char    ucState;
    unsigned char    bNewStrip;
    MTH3D_tdstVector stNormal;
    long             lNotUsed30;
} GLI_tdstParticle;

typedef struct GLI_tdstClipTriangle_
{
    float a3_a4_xPoint[3][4];
    float a3_a4_xColor[3][4];
    struct
    {
        float xU;
        float xV;
    } a3_stUV[3];
} GLI_tdstClipTriangle;

typedef struct GLI_tdstNoiseVertex_
{
    float a4_xPoint[4];
    float a4_xColor[4];
    unsigned char ucState;
    unsigned char bNewStrip;
    MTH3D_tdstVector stNormal;
    long lNotUsed30;
} GLI_tdstNoiseVertex;

struct GEO_tdstElementIndexedTriangles_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;
void GLI_fn_vResetAGOLights(void);
void TestAddAGOLight(void *p_stObject, struct MTH3D_tdstVector_ *p_stPosition, float *p_fColor, float xRadius);
void GLI_fn_vAddAGOLightsToElement(ACP_tdxHandleOfObject hObject, struct GEO_tdstElementIndexedTriangles_ *p_stElement, void *hRLI, float **d_p_xLightMap, short xNbVertex);
void GLI_fn_vMarkDoubleParticles(GLI_tdstParticle *d_stParticle, unsigned long ulNbParticles);
unsigned long GLI_fn_ulFillTriangleWithParticles(GLI_tdstNoiseVertex *d_stOut, unsigned long ulMaxNb, GLI_tdstClipTriangle *p_stTri, float xStepU, float xStepV, float xNoise);
void GLI_vPrepareDisplayingAGOs(struct GLD_tdstViewportAttributes_ *_p_stViewport);

#endif
