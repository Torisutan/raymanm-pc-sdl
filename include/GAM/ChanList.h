#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "SPO.h"
#include "LST/LstDef2.h"
#include "GAM/GAMLst.h"
#include "PO/POHandl.h"

#ifdef __cplusplus
extern "C" {
#endif

#define C_ucUnknownChannel  ((unsigned char)0xFF)
#define C_wMaskForZoom			((unsigned short)0x8000)

typedef struct tdstAChannel_
{
    HIE_tdstSuperObject  *hSupObject;
    HIE_tdstSuperObject  *hZoomSupObject;
    struct tdstAChannel_ *p_stNextActiveChannel;
    struct tdstAChannel_ *p_stFatherChannel;
    ACP_tdxBool           bControlledChannel;
    ACP_tdxBool           bActiveChannel;
} tdstAChannel;


static __inline CHN_tdxHandleToChannel fn_hGetCSOForChannel(
    CHN_tdxHandleToChannelArray hChannelArray, unsigned short uwChannel)
{
    return &hChannelArray[uwChannel];
}

static __inline
void fn_vPutSuperObjectInChannel(CHN_tdxHandleToChannelArray hChannelArray,unsigned short uwChannelNumber,HIE_tdstSuperObject *hSO)
{
	hChannelArray[uwChannelNumber].hSupObject = hSO;
}

static __inline
HIE_tdstSuperObject *fn_hGetSuperObjectInChannel(CHN_tdxHandleToChannelArray hChannelArray, unsigned short uwChannelNumber)
{
	return (hChannelArray) ? hChannelArray[uwChannelNumber].hSupObject : NULL;
}

static __inline
HIE_tdstSuperObject *fn_hGetZoomSuperObjectInChannel(CHN_tdxHandleToChannelArray hChannelArray, unsigned short uwChannelNumber)
{
	return (hChannelArray) ? hChannelArray[uwChannelNumber].hZoomSupObject : NULL;
}

void fn_vInitCSOList(CHN_tdxHandleToChannelArray *p_hChannelArray, unsigned long ulNumberOfChannels);

void fn_vFreeCSOList(CHN_tdxHandleToChannelArray *p_hChannelArray);

void fn_vUpdateSPOFlagsOfChannelForActivation(HIE_tdstSuperObject *_hSOChannel, ACP_tdxBool _bActivate);

struct tdstEngineObject_;
void fn_vTakeControlOfChannel(struct tdstEngineObject_ *_hActor, unsigned short _uwChannel, ACP_tdxBool _bControlled);

void fn_vActivateChannel(HIE_tdstSuperObject *_hPerso, unsigned short _uwChannel, ACP_tdxBool _bActivate);

typedef struct tdstMorphChannelList_
{
    LST2_M_DynamicElementDeclaration(CHN_tdxHandleToMorphElement)
    unsigned short uwChannelNumber;
    ACP_tdxIndex   MorphListIndex;
} tdstMorphChannelList;

extern void fn_vInitMorphList(CHN_tdxHandleToMorphList *p_hMorphList);
ACP_tdxIndex fn_hMorphListIndex(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel);
void fn_vPutMorphElementInChannel(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel, ACP_tdxIndex IndexOfMorphList);
void fn_vRemoveChannelFromMorphList(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel);
void fn_vFreeMorphList(CHN_tdxHandleToMorphList *p_hMorphList);
PO_tdxHandleToPhysicalObject fn_hGetMorphedObjectInChannel (CHN_tdxHandleToMorphList hMorphList,unsigned short uwChannel);

#ifdef __cplusplus
}
#endif
