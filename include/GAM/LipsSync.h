#if !defined(__LipsSync_H__)
#define __LipsSync_H__
 
#if _MSC_VER >= 1000
#pragma once
#endif
 
#ifdef D_USE_LIPSYNC
 
#include "GAM/Header.h"
 
#include "HDL/HDL.h"
 
#define MAX_NUM_CHAN_SYN	10
#define LARGE_NUMBER		30000
#define NO_LIPS				-1000
#define NO_PHONEME			12
 
typedef struct tdstLipsSynchroEvent_
{
	unsigned char ucPhoneme;
	unsigned char ucIntensity;
	unsigned char ucExpression;
} tdstLipsSynchroEvent;
 
typedef struct tdstDialText_
{
	int lFrameNumber;
	MTH_tdxReal xPosX,xPosY;
} tdstDialText;
 
typedef struct tdstActing_
{
	int lFrameNumber;
	tdxHandleToState hNewState;
} tdstActing;
 
typedef struct tdstLipsSynchroTable_
{
	int lNumberOfFrames;
	int lSpeed;
	struct tdstLipsSynchroEvent_ *p_stTable;
	SND_tdxHandleToSoundEvent p_stSndEvent;
	SND_tdxHandleToSoundEvent p_stSndEventStop;
	int lSoundHandle;
	unsigned char ucChannelAffected[MAX_NUM_CHAN_SYN];
	unsigned char ucNumberOfChannelAffected;
	int iIndex;
	int lNumberOfTexts;
	struct tdstDialText_ *p_stDialTexts;
	int lNumberOfActings;
	struct tdstActing_ *p_stActing;
} tdstLipsSynchroTable;
 
typedef struct tdstLipsSynchroBinTable_
{
	char szSectionName[255];
	tdstLipsSynchroTable *p_stLSTable;
} tdstLipsSynchroBinTable;

extern int fn_lLSGetSpeed(tdxHandleOfLipsSynchroTable hLSTable);
extern int fn_lLSGetNumberOfFrame(tdxHandleOfLipsSynchroTable hLSTable);
extern void fn_vSetSoundHandle(tdxHandleOfLipsSynchroTable hLSTable,int handle);
extern int fn_lGetSoundHandle(tdxHandleOfLipsSynchroTable hLSTable);
 
extern short fn_vGetLipsSynchObject(HIE_tdxHandleToSuperObject hSOM,short);

extern void fn_vStartLipsSynchro(HIE_tdxHandleToSuperObject hSOM,tdxHandleOfLipsSynchroTable hLipsTable);
extern void fn_vStopLipsSynchro(HIE_tdxHandleToSuperObject hSOM);
extern int fn_bIsDiscussionOver(HIE_tdxHandleToSuperObject hSOM);
 
#endif

#endif
