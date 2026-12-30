#ifndef D_THROW_PRT

#if !defined(__MSPrtSrc_H__)
#define __MSPrtSrc_H__

#if _MSC_VER >= 1000
#pragma once
#endif

struct tdstEngineObject_;
#include "GAM/Header.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "SPO/HieHand.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PrtEnv.h"
#include "GAM/GAMHandl.h"

#include "GAM/InitEnum.h"
#undef EXTERN
#undef extern
#if !defined(D_MSPrtSrc_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

#define C_lAllEnvironments       0xFFFFFFFF
#define C_lEnvironmentWater      1
#define C_lEnvironmentAir        2

#if defined(__cplusplus)
extern "C"
{
#endif

#if defined(D_MSPrtSrc_StructureDefine)

typedef struct tdstParticleGenerator_
{
   PRT_tdstParticlesSource *        p_stPrtSrc;
   PRT_tdstParticlesSystem *        p_stPrtSys;
   PRT_tdstParticlesEnvironment *   p_stPrtEnv;
   long                             lEnvironmentMask;
   MTH3D_tdstVector                 stMinPoint;
   MTH3D_tdstVector                 stMaxPoint;
   unsigned char                    ucLinkedToEnvironment;

	unsigned long					ulLinkedPrtGenMask;
	struct tdstParticleGenerator_	*p_stLinkedPrtGen;

} tdstParticleGenerator;

struct tdstMSPrtSrc_
{
   tdstParticleGenerator *          p_stParticleGenerator;
   GAM_tdxHandleToWaterStreakEffect hWaterStreakGenerator;
   unsigned char                    ucGeneratorActivation;
   unsigned char                    ucCanGenerate;
   GAM_tdxHandleToFootPathEffect	hFootPath;

};

#endif

typedef struct tdstMSPrtSrc_ * MS_tdxHandleToMSPrtSrc;
#define C_SectionMSPrtSrcDescription            "MSPrtSrc"

#define C_EntryMSPrtSrcGeneratorActivation      "GeneratorActivation"
#define C_EntryMSPrtSrcParticleGenerator        "ParticleGenerator"
#define C_EntryMSPrtSrcWaterStreakGenerator     "WaterStreakGenerator"
#define C_EntryMSPrtSrcFootPathGenerator		"FootPathEffect"

#define C_SectionParticleGenerator              "ParticleGenerator"

#define C_EntryPrtGenLinkedToEnvironment        "LinkedToEnvironment"
#define C_EntryPrtGenEnvironmentMask			"EnvironmentMask"
#define C_EntryPrtGenLoadParticleSystem         "LoadParticleSystem"
#define C_EntryPrtGenLoadParticleEnvironment    "LoadParticleEnvironment"
#define C_EntryPrtGenLoadParticleSource		    "LoadParticleSource"
#define C_EntryPrtGenLinkedPrtGenMask			"LinkedPrtGenMask"
#define C_EntryPrtGenLinkedPrtGen				"LinkedPrtGen"

#define C_szLinkedToEnvironment					"Yes"
#define C_szNotLinkedToEnvironment				"No"
#define C_SectionParticleSource					"PrtSrc"

#define C_EntryPrtSrcGenerationMode             "GenerationMode"
#define C_EntryPrtSrcGenerationProbability      "GenerationProbability"
#define C_EntryPrtSrcCrenelGeneration           "CrenelGeneration"
#define C_EntryPrtSrcNbParticlesToGenerateMode  "NbParticlesToGenerateMode"
#define C_EntryPrtSrcNbParticlesToGenerate      "NbParticlesToGenerate"
#define C_EntryPrtSrcNbMinMax                   "NbMinMax"
#define C_EntryPrtSrcGeometryMode               "GeometryMode"
#define C_EntryPrtSrcQuad                       "Quad"
#define C_EntryPrtSrcPoint                       "Point"
#define C_EntryPrtSrcLinkMode                   "LinkMode"
#define C_EntryPrtSrcSpeedAndRange              "SpeedAndRange"
#define C_EntryPrtSrcNoLifeTime						"NoLifeTime"
#define C_EntryPrtSrcConstantLifeTime				"ConstantLifeTime"
#define C_EntryPrtSrcProbabilistLifeTime			"ProbabilistLifeTime"

#define C_szNoGeneration						"NoGeneration"
#define C_szContinuousGeneration				"ContinuousGeneration"
#define C_szProbabilistGeneration				"ProbabilistGeneration"
#define C_szCrenelGeneration					"CrenelGeneration"
#define C_szConstantNb							"ConstantNb"
#define C_szProbabilistNb						"ProbabilistNb"
#define C_szPoint								"Point"
#define C_szQuad								"Quad"
#define C_szRotationLink						"RotationLink"
#define C_szTranslationLink						"TranslationLink"
#define C_szRotationAndTranslationLink			"RotationAndTranslationLink"
#define C_SectionPrtSysDescription                 "PrtSys"

#define C_EntryPrtSysCreatePoint                   "CreatePoint"
#define C_EntryPrtSysCreateSegment                 "CreateSegment"
#define C_EntryPrtSysCreateSprite                  "CreateSprite"
#define C_SectionPrtEnvDescription                 "PrtEnv"

#define C_EntryPrtEnvType                          "Type"
#define C_EntryPrtEnvMinMaxPoint                   "MinMaxPoint"
#define C_EntryPrtEnvSphere                        "Sphere"
#define C_EntryPrtEnvAcceleration                  "Acceleration"

#define C_szAlignedBox							   "AlignedBox"
#define C_szSphere								   "Sphere"
#define C_szSectionFootPathEffectDescription        "FootPathEffect"
#define C_szEntryNumberOfAlphaLevels				"NumberOfAlphaLevels"
#define C_szEntryNumberOfPointsByAlpha				"NumberOfPointsByAlpha"
#define C_szEntryAlpha								"AlphaColor"
#define C_szEntryFootPrintOffsets					"FootPrintOffsets"
#define C_szEntryFootPrintGameMaterial				"FootPrintGameMaterial"
#define C_szEntryFootPrintDimension					"FootPrintDimension"
#define C_szEntryMaterialMask						"MaterialMask"

#if defined(ACTIVE_EDITOR)
#endif

#ifdef BIN_SaveBin
#endif

#if defined(__cplusplus)
}
#endif

#endif

#endif
