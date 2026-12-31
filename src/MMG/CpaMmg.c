#define __DeclareGlobalVariableErrMmg_h__
#include "MMG/ErrMmg.h"
#undef __DeclareGlobalVariableErrMmg_h__

#define __DeclareGlobalVariableInCpaMmg_h__
#include "MMG/CpaMmg.h"
#undef __DeclareGlobalVariableInCpaMmg_h__

#include "MMG/PrivMmg.h"
#include <string.h>

#include <stdlib.h>
#define CPA_MALLOC(size)	malloc(size)
#define CPA_FREE(ptr)		free(ptr)

void * fn_p_vDynAlloc			(unsigned int ulSize, unsigned char ucChannel);
void fn_vDynFree				(void *p_vMemBlock, unsigned char ucChannel);
void * fn_p_vStaAlloc			(unsigned int ulSize, unsigned char ucChannel);
void fn_vStaFree				(void *p_vMemBlock, unsigned char ucChannel);

unsigned char TMP_g_ucMemoryBlock;
unsigned char Mmg_g_bAllocationError = 1;

/* 0x00407940 */
void Mmg_fn_vWriteOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned int ulOverflowCheckKey = C_ulOverflowCheckKey;
		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			*p_cScan = *p_cSource;
		}
}

/* 0x00407970 */
char Mmg_fn_b_cIsItEqualToOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned int ulOverflowCheckKey = C_ulOverflowCheckKey;
		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			if (*p_cScan != *p_cSource) break;
		}
		return ((char) (p_cScan == p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)));
}

#ifndef M_CheckPointer
#define M_CheckPointer(a)
#endif

/* 0x004079B0 */
void Mmg_fn_vInitSpecificBlock (unsigned char _ucBlockId, unsigned char _ucModuleId,
                                struct tdstBlockInfoPriv_ *_p_stMyBlocksInfo, unsigned int _ulSize,
                                unsigned int _ulMaxNbStaticMalloc, unsigned char _ucAlignment,
                                unsigned char _ucMode)
{

        char * p_cBegin;
        size_t ulI;
        unitAlloc * p_uaPtr;
		struct tdstBlockInfoPriv_ *p_stMyBlockInfo = _p_stMyBlocksInfo+_ucBlockId;
		unsigned char ucAlignment;
#ifdef __FATAL_ERR_MMG__
#ifdef __ERROR_STRINGS__
		char szErrTxt[C_ucSizeOfErrTxt];
#else
		char * szErrTxt = NULL;
#endif
#endif

		_ulSize *= C_uwAllocSize / 4;	/* the sizes asked for are those with pointers of 4 bytes */

		if (!(_ucMode & C_BlockWithoutFreeFlag)){
			ucAlignment = C_uwAllocSize;
		}
		else {
			ucAlignment = _ucAlignment;
#ifdef D_CheckSystemForBlockWithoutFree
			Mmg_M_BigBoundSize (_ulSize, ucAlignment);
			_ulSize+=sizeof(tdstInformationHeaderOfBolckWithoutFree);
#endif
		}

		Mmg_M_BigBoundSize (_ulSize, ucAlignment);

        p_cBegin = (char *)CPA_MALLOC(_ulSize);

#ifdef __FATAL_ERR_MMG__
        ulI = (size_t) p_cBegin;

        Mmg_M_BigBoundSize (ulI, ucAlignment);

        if (p_cBegin != (char *) ulI){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "Because 0X%X it's not multiple of %d", p_cBegin, ucAlignment);
#endif
			Mmg_M_UpdateLastError (E_uwMmgPbAlignmentBlock, szErrTxt);
        }
#endif

#ifdef __WARNING3_ERR_MMG__
        if (p_cBegin  == NULL){
				Mmg_M_UpdateLastError (E_uwMmgPbAllocateBlock, NULL);

        }
		else{
#endif

			p_stMyBlockInfo->p_cBeginBlock = p_cBegin;
			p_stMyBlockInfo->p_cEndBlock = p_cBegin + _ulSize - 1;
			if (!(_ucMode & C_BlockWithoutFreeFlag)){
				p_stMyBlockInfo->p_cFirstFree = p_cBegin;
				p_stMyBlockInfo->p_cMaxMem = p_cBegin;

				p_uaPtr = (unitAlloc *) p_cBegin ;
				*p_uaPtr = (unitAlloc) (_ulSize >> C_uwShiftAllocSize );
				*(p_uaPtr+1) = (unitAlloc) 0;

				if (_ucMode & C_FillTheBlockWithCleanKeyFlag){
					for (p_uaPtr = ((unitAlloc*) (p_cBegin)) +C_ucFreeHeaderSize , _ulSize -= (ucAlignment<<1); _ulSize > 0; _ulSize= _ulSize - ucAlignment,p_uaPtr++) {
							*p_uaPtr = C_uaCleanKey;
					}
				}

			}

			else{
#ifdef D_CheckSystemForBlockWithoutFree
				size_t lTemporaryValue;
				tdstInformationHeaderOfBolckWithoutFree *p_stInfoBlockHeader;
				p_stMyBlockInfo->p_cMaxMem = p_cBegin+sizeof(tdstInformationHeaderOfBolckWithoutFree);
				lTemporaryValue = (size_t)p_stMyBlockInfo->p_cMaxMem;
				Mmg_M_BigBoundSize (lTemporaryValue, ucAlignment);
				p_stMyBlockInfo->p_cMaxMem = (char*)lTemporaryValue;

				p_stMyBlockInfo->p_cMaxMem-=1;
#else
				p_stMyBlockInfo->p_cMaxMem = p_cBegin-1;
#endif

				p_stMyBlockInfo->p_cFirstFree = C_FirstFreeValueForBlockWithoutFree;

				if (_ucMode & C_FillTheBlockWithCleanKeyFlag){
					for (p_cBegin = p_stMyBlockInfo->p_cMaxMem+1; p_cBegin <= p_stMyBlockInfo->p_cEndBlock; p_cBegin++){
							*p_cBegin = (char)C_uaCleanKeyForBlockWithoutFree;
					}
				}

#ifdef D_CheckSystemForBlockWithoutFree
				p_stInfoBlockHeader = (tdstInformationHeaderOfBolckWithoutFree*) p_stMyBlockInfo->p_cBeginBlock;

				ulI = sizeof(tdstInformationHeaderOfBolckWithoutFree);
				Mmg_M_BigBoundSize (ulI, ucAlignment);
				p_stInfoBlockHeader->ucBoundededHeaderSize = (unsigned char) ulI;

				p_stInfoBlockHeader->ucAlignment = ucAlignment;
				p_stInfoBlockHeader->ucMode = _ucMode;

				if ((p_stMyBlockInfo->p_cEndBlock - p_stMyBlockInfo->p_cMaxMem)>= sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)){
					Mmg_fn_vWriteOverflowCheckKey(p_stMyBlockInfo->p_cMaxMem+1);
				}

#endif
			}

#ifdef __WARNING3_ERR_MMG__
		}
#endif

}

/* 0x00407B60 */
void Mmg_fn_vDeleteBlock (unsigned char ucBlockId, unsigned char ucModuleId, struct tdstBlockInfoPriv_ *p_stMyBlocksInfo){

		struct tdstBlockInfoPriv_ *p_stMyBlockInfo = p_stMyBlocksInfo+ucBlockId;

		CPA_FREE (p_stMyBlockInfo->p_cBeginBlock);

		p_stMyBlockInfo->p_cBeginBlock = C_p_cBlockNotValidKey;

}

/* 0x00407B90 */
void * fn_p_vDynAlloc (unsigned int ulSize, unsigned char ucChannel){

#ifdef __DYNAMIC_MALLOC_ALLOWED__
        unitAlloc *p_uaMalloc;

#if (defined(__FATAL_ERR_MMG__)||defined (__DEBUG_MALLOC_MODE__)) && (defined(__ERROR_STRINGS__))
		char szErrTxt[C_ucSizeOfErrTxt];
#endif

        size_t ulMalloc;

        if (ulSize == 0){
                return NULL;
        }

		Mmg_fn_vEnterCriticalSection();

        Mmg_M_BigBoundSize (ulSize, C_uwAllocSize);
        ulSize >>= C_uwShiftAllocSize;
        ulSize += (C_ucMallocHeaderSize + C_ucMallocFooterSize);

        p_uaMalloc = (unitAlloc *) CPA_MALLOC (ulSize<<C_uwShiftAllocSize);
        ulMalloc = (size_t) p_uaMalloc;

        Mmg_M_BigBoundSize (ulMalloc, C_uwAllocSize);
#ifdef __FATAL_ERR_MMG__
        if (p_uaMalloc != (unitAlloc *) ulMalloc){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "Because 0X%X it's not multiple of %d", p_uaMalloc, C_uwAllocSize);
			Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbDynAllacationAlignment, szErrTxt, ucChannel);
#else
			Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbDynAllacationAlignment, NULL, ucChannel);
#endif
        }
#endif

        if (p_uaMalloc == NULL){
#ifdef __WARNING3_ERR_MMG__
			Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbDynAllacateMemory, NULL, ucChannel);
#endif
				Mmg_fn_vLeaveCriticalSection();
                return (NULL);
        }

        *p_uaMalloc = (unitAlloc)ulSize;

		Mmg_fn_vLeaveCriticalSection();
        return ( (void *) (p_uaMalloc + C_ucMallocHeaderSize) );
#endif

}

/* 0x00407C50 */
void fn_vDynFree (void *p_vMemBlock, unsigned char ucChannel){

#ifdef __DYNAMIC_MALLOC_ALLOWED__

		Mmg_fn_vEnterCriticalSection();

		{

			if (p_vMemBlock != NULL) /* retail also freed what lies before NULL */
				CPA_FREE (((unitAlloc *)p_vMemBlock) - C_ucMallocHeaderSize);

		}
		Mmg_fn_vLeaveCriticalSection();
#endif

}

/* 0x00407C80 */
void *fn_p_vStaAlloc (unsigned int ulSize, unsigned char ucChannel){

		tdstBlockInfoPriv * p_stMyBlockInfo = (tdstBlockInfoPriv *) g_d_stCurrentModeInfo[ucChannel].p_vTdstBlockInfoOrTdstDynInfo;

#ifdef __ERROR_STRINGS__
#if defined(__WARNING3_ERR_MMG__) || defined (__DEBUG_MALLOC_MODE__)
			char szErrTxt[C_ucSizeOfErrTxt];
#endif
#endif

        if (ulSize == 0){
                return NULL;
        }

		Mmg_fn_vEnterCriticalSection();

		M_CheckPointer(p_stMyBlockInfo);

		if (p_stMyBlockInfo->p_cFirstFree != C_FirstFreeValueForBlockWithoutFree){
			unitAlloc *p_uaMyFreeSpace;
			unitAlloc *p_uaBeforeMyFreeSpace;
			unsigned char b_ucFound = C_ucFalse;

			Mmg_M_BigBoundSize (ulSize, C_uwAllocSize);
			ulSize >>= C_uwShiftAllocSize;
			ulSize += (C_ucMallocHeaderSize + C_ucMallocFooterSize);

			p_uaMyFreeSpace = (unitAlloc *) p_stMyBlockInfo->p_cFirstFree;
			p_uaBeforeMyFreeSpace = p_uaMyFreeSpace;

			while ((p_uaMyFreeSpace != (unitAlloc *) 0 ) && !b_ucFound){
					  if ((*p_uaMyFreeSpace)>=(unitAlloc) ulSize){
							  b_ucFound = C_ucTrue;
					  }
					  else {
							p_uaBeforeMyFreeSpace = p_uaMyFreeSpace;
							p_uaMyFreeSpace = (unitAlloc *) *(p_uaMyFreeSpace+1);
					  }
			}
			if (b_ucFound){

				*p_uaMyFreeSpace -= ((unitAlloc) ulSize);

				if (*p_uaMyFreeSpace < (unitAlloc) C_ucFreeHeaderSize)
				{
					ulSize += (*p_uaMyFreeSpace);

					if (p_uaMyFreeSpace == p_uaBeforeMyFreeSpace){
						p_stMyBlockInfo->p_cFirstFree = (char *) *(p_uaMyFreeSpace + 1);
					}
					else {
						*(p_uaBeforeMyFreeSpace + 1) = *(p_uaMyFreeSpace + 1);
					}
				}
				else {
					*(p_uaMyFreeSpace+ulSize)= *p_uaMyFreeSpace;
					*(p_uaMyFreeSpace+ulSize+1)= *(p_uaMyFreeSpace+1);

					if (p_uaMyFreeSpace == (unitAlloc *) p_stMyBlockInfo->p_cFirstFree)
					{
						p_stMyBlockInfo->p_cFirstFree = (char *) (p_uaMyFreeSpace+ulSize);
					}
					else {
						*(p_uaBeforeMyFreeSpace + 1) = (unitAlloc) (p_uaMyFreeSpace + ulSize);
					}
				}

				*p_uaMyFreeSpace = (unitAlloc)ulSize;

				if ((char *)(p_uaMyFreeSpace+ *p_uaMyFreeSpace) -1 >=p_stMyBlockInfo->p_cMaxMem)
				{
					p_stMyBlockInfo->p_cMaxMem=(char *)(p_uaMyFreeSpace+ *p_uaMyFreeSpace)-1;

				}

				Mmg_fn_vLeaveCriticalSection();
				return ( (void *) (p_uaMyFreeSpace + C_ucMallocHeaderSize) );
			}
			else{
#ifdef __WARNING3_ERR_MMG__

#ifdef __ERROR_STRINGS__
				sprintf (szErrTxt, "there is no free space enougth big (i.e. %db)\n,even with the 'added debug information' memory\n",
					ulSize<<C_uwShiftAllocSize);
				if (Mmg_g_bAllocationError) Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbBLockFull, szErrTxt, ucChannel);
#else
				if (Mmg_g_bAllocationError) Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbBLockFull, NULL, ucChannel);
#endif

#endif
				Mmg_fn_vLeaveCriticalSection();
				return (NULL);
			}

		}
		else{
			size_t ulI;
#ifdef D_CheckSystemForBlockWithoutFree
			tdstInformationHeaderOfBolckWithoutFree *p_stInfoHeaderBolck =
				(tdstInformationHeaderOfBolckWithoutFree *) p_stMyBlockInfo->p_cBeginBlock;

			Mmg_M_BigBoundSize (ulSize, p_stInfoHeaderBolck->ucAlignment);
#endif

			ulI = p_stMyBlockInfo->p_cEndBlock-p_stMyBlockInfo->p_cMaxMem;
			if (ulSize > ulI) {
#ifdef __WARNING3_ERR_MMG__
#ifdef __ERROR_STRINGS__
				sprintf(szErrTxt, "the is not enought memory(%db) for the allocation size requested (%d)\n", (int)ulI, ulSize);
				if (Mmg_g_bAllocationError) Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbBLockFull, szErrTxt, ucChannel);
#else
				if (Mmg_g_bAllocationError) Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbBLockFull, NULL, ucChannel);
#endif
#endif
				Mmg_fn_vLeaveCriticalSection();
				return (NULL);
			}

#ifdef D_CheckSystemForBlockWithoutFree

			if ((p_stInfoHeaderBolck->ucMode & C_Check_OverflowFlag) &&
				(ulI >= sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)) &&
				(!Mmg_fn_b_cIsItEqualToOverflowCheckKey(p_stMyBlockInfo->p_cMaxMem+1)) ) {
#ifdef __ERROR_STRINGS__
				sprintf(szErrTxt, "The key expexted should be 0X%X, but we have 0X%X\n",C_ulOverflowCheckKey, (*(C_TypeOfOverflowCheckKeyForBlockWithoutFree *)(p_stMyBlockInfo->p_cMaxMem+1)));
				Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbOverFlowBeforeOnTheRemainTag, szErrTxt, ucChannel);
#else
				Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbOverFlowBeforeOnTheRemainTag, NULL, ucChannel);
#endif
			}

			if (p_stInfoHeaderBolck->ucMode & C_FillTheBlockWithCleanKeyFlag){
				char * p_cTmp;
				for (p_cTmp = p_stMyBlockInfo->p_cMaxMem+1;
						(p_cTmp <= p_stMyBlockInfo->p_cMaxMem+sizeof(C_TypeOfOverflowCheckKeyForBlockWithoutFree)) &&
							(p_cTmp <= p_stMyBlockInfo->p_cEndBlock);
						p_cTmp++){
						*p_cTmp = (char)C_uaCleanKeyForBlockWithoutFree;
				}
			}

			if (p_stInfoHeaderBolck->ucMode & C_Check_AlignementFlag){
				ulI = ulSize;
				Mmg_M_BigBoundSize (ulSize, p_stInfoHeaderBolck->ucAlignment);

				if (ulI != ulSize) {
#ifdef __ERROR_STRINGS__
					sprintf(szErrTxt, "the size requested (%d) is not a multiple of the alignment(%d)\n", (int)ulI, p_stInfoHeaderBolck->ucAlignment);
					Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbAlignmentAllocationRequested, szErrTxt, ucChannel);
#else
					Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbAlignmentAllocationRequested, NULL, ucChannel);
#endif
				}
			}
#endif

			ulI = (size_t) p_stMyBlockInfo->p_cMaxMem + 1;

			p_stMyBlockInfo->p_cMaxMem += ulSize;

#ifdef D_CheckSystemForBlockWithoutFree
			if ((p_stMyBlockInfo->p_cEndBlock - p_stMyBlockInfo->p_cMaxMem) >= sizeof(C_TypeOfOverflowCheckKeyForBlockWithoutFree)){
				Mmg_fn_vWriteOverflowCheckKey(p_stMyBlockInfo->p_cMaxMem+1);
			}
#endif
			Mmg_fn_vLeaveCriticalSection();
			return ((void*) ulI);

		}

}

/* 0x00407EB0 */
void fn_vStaFree (void *p_vMemBlock, unsigned char ucChannel){
        tdstBlockInfoPriv * p_stMyBlockInfo = (tdstBlockInfoPriv *) g_d_stCurrentModeInfo[ucChannel].p_vTdstBlockInfoOrTdstDynInfo;
        unitAlloc * p_uaNextFree;
        unitAlloc * p_uaSizeMalloc;
        unitAlloc *p_uaAfterFreeSpace;
        unitAlloc *p_uaBeforeFreeSpace;

#ifdef D_CheckSystemForBlockWithoutFree
		if (p_stMyBlockInfo->p_cFirstFree == C_FirstFreeValueForBlockWithoutFree){
			Mmg_M_UpdateLastError(E_uwMmgPbNoAvailableFunctionForBlockWithoutFree, NULL);
		}
#endif

		Mmg_fn_vEnterCriticalSection();

				p_uaBeforeFreeSpace = p_uaAfterFreeSpace = (unitAlloc *) p_stMyBlockInfo->p_cFirstFree;
				while ((p_uaAfterFreeSpace != (unitAlloc *) 0 ) && (p_uaAfterFreeSpace < (unitAlloc *) p_vMemBlock) ){
						p_uaBeforeFreeSpace = p_uaAfterFreeSpace;
						if (p_uaAfterFreeSpace == (unitAlloc *) *(p_uaAfterFreeSpace+1)) return;
						if (p_uaAfterFreeSpace == ((unitAlloc *) p_vMemBlock) - C_ucMallocHeaderSize) return;
						p_uaAfterFreeSpace = (unitAlloc *) *(p_uaAfterFreeSpace+1);
				}

				p_uaNextFree = ((unitAlloc *) p_vMemBlock) - C_ucMallocHeaderSize + 1;
				p_uaSizeMalloc = ((unitAlloc *) p_vMemBlock) - C_ucMallocHeaderSize;

				if (p_uaBeforeFreeSpace == p_uaAfterFreeSpace) {
						if ( (p_uaSizeMalloc + *p_uaSizeMalloc) == p_uaAfterFreeSpace ){
								*(p_uaNextFree-1) = *(p_uaNextFree-1) + *p_uaAfterFreeSpace;
								*p_uaNextFree = *(p_uaAfterFreeSpace + 1);
						}
						else{
								*p_uaNextFree = (unitAlloc) p_uaAfterFreeSpace;
						}

						p_stMyBlockInfo->p_cFirstFree = (char *) (((unitAlloc *) p_vMemBlock) - C_ucMallocHeaderSize);
				}

				else {
						if ( (p_uaSizeMalloc + *p_uaSizeMalloc) == p_uaAfterFreeSpace ){
								*(p_uaNextFree-1) = *(p_uaNextFree-1) + *p_uaAfterFreeSpace;
								*p_uaNextFree = *(p_uaAfterFreeSpace + 1);
						}
						else {
								*p_uaNextFree = *(p_uaBeforeFreeSpace +1);
						}

						if ( (p_uaBeforeFreeSpace  + *p_uaBeforeFreeSpace) == p_uaSizeMalloc ){
								*(p_uaBeforeFreeSpace) =*(p_uaBeforeFreeSpace) + *(p_uaNextFree-1);
								*(p_uaBeforeFreeSpace +1) = *p_uaNextFree;
						}
						else{
								*(p_uaBeforeFreeSpace +1) = (unitAlloc)(((unitAlloc*) p_vMemBlock) - C_ucMallocHeaderSize);
						}
				}

		Mmg_fn_vLeaveCriticalSection();
}

/* 0x00407FB0 */
void * fn_p_vGenAlloc (unsigned int ulSize, unsigned char ucChannel){

        if (Mmg_M_ucIsStaticMode(ucChannel))
				{

					return (fn_p_vStaAlloc (ulSize, ucChannel));
				}
        else
				{

				return (fn_p_vDynAlloc (ulSize, ucChannel));
				}

}

/* 0x00407FE0 */
void fn_vGenFree (void *p_vMemBlock, unsigned char ucChannel){
        if (Mmg_M_ucIsStaticMode(ucChannel))
                fn_vStaFree (p_vMemBlock, ucChannel);
        else
                fn_vDynFree (p_vMemBlock, ucChannel);
}

/* 0x00408010 */
void Mmg_fn_vWhereIs (void * p_vPtr, unsigned short *p_uwModuleBlockId, void ** pp_vBeginAdr){
	unsigned char ucModuleId, ucBlockId;
    tdstBlockInfoPriv *a_stMyBlockInfo;

	*p_uwModuleBlockId = 0xFFFF;
	for (ucModuleId=0; (ucModuleId<g_ucErmNbOfModule) && (*p_uwModuleBlockId == 0xFFFF); ucModuleId++){
        a_stMyBlockInfo = g_a_p_stMmgModuleBlocksInfo[ucModuleId];
		if (a_stMyBlockInfo != NULL){
			for (ucBlockId=0; (ucBlockId<g_a_ucBlocksNbInModule[ucModuleId]) && (*p_uwModuleBlockId == 0xFFFF); ucBlockId++, a_stMyBlockInfo++){
				if ( (a_stMyBlockInfo != NULL) && (a_stMyBlockInfo->p_cBeginBlock != C_p_cBlockNotValidKey)){
					if ((p_vPtr >= (void *)a_stMyBlockInfo->p_cBeginBlock) && (p_vPtr <= (void *)a_stMyBlockInfo->p_cEndBlock)){
						*p_uwModuleBlockId = (unsigned short)((ucModuleId<<8) | ucBlockId);
						*pp_vBeginAdr = (void *)a_stMyBlockInfo->p_cBeginBlock;
					}
				}
			}
		}
	}
}

/* 0x004080B0 */
void *Mmg_fn_p_vGiveTheBeginingAddress(unsigned short uwModuleBlockId)
{
	unsigned char ucModuleId = uwModuleBlockId>>8;
	unsigned char ucBlockId = uwModuleBlockId & 0xFF;

	return (((tdstBlockInfo *)g_a_p_stMmgModuleBlocksInfo[ucModuleId])[ucBlockId].p_cBeginBlock);
}

/* 0x004080E0 */
unsigned char Mmg_fn_ucGiveChannelId(unsigned int ulThreadId,
                                             unsigned char ucGroupId)
{
    unsigned char    ucI = 1;
    unsigned char    bFound = 0;
    tdstChannelInfo *p_stChannelInfo = g_stGeneralChannelInfo.d_stTabChannelInfo + 1;

    Mmg_fn_vEnterCriticalSection();

    while (ucI < g_stGeneralChannelInfo.ucNbchannelUsed &&
           !bFound &&
           p_stChannelInfo->ucGroupId == C_ucMmgDefaultGroup)
    {
        if ((p_stChannelInfo->ulThreadId == ulThreadId) &&
            (p_stChannelInfo->ucGroupId == ucGroupId)) {
            bFound = 0xFF;
        } else {
            ucI++;
            p_stChannelInfo++;
        }
    }

    if (!bFound) {
        p_stChannelInfo->ulThreadId = ulThreadId;
        p_stChannelInfo->ucGroupId  = ucGroupId;
        if (ucI == g_stGeneralChannelInfo.ucNbchannelUsed) {
            g_stGeneralChannelInfo.ucNbchannelUsed++;
        }
    }

    Mmg_fn_vLeaveCriticalSection();
    return ucI;
}

/* 0x00408170 */
void Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId,
                              unsigned char ucNewMode,
                              unsigned char ucChannel)
{
    (g_d_stCurrentModeInfo[ucChannel]).ucMode = (ucNewMode);
    (g_d_stCurrentModeInfo[ucChannel]).ucModuleId = ucModuleId;
    if ((ucNewMode) != E_ucDynamic){
        (g_d_stCurrentModeInfo[ucChannel]).p_vTdstBlockInfoOrTdstDynInfo = (void *) (g_a_p_stMmgModuleBlocksInfo[ucModuleId]+ucNewMode);
    }
}

/* 0x004081C0 */
void Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel)
{
    unsigned char ucI;

    g_d_stCurrentModeInfo = (struct tdstCurrentModeInfo_ *) CPA_MALLOC (ucMaxNbChannel * sizeof (struct tdstCurrentModeInfo_));

    g_stGeneralChannelInfo.d_stTabChannelInfo =
        (struct tdstChannelInfo_ *)CPA_MALLOC(ucMaxNbChannel * sizeof (struct tdstChannelInfo_ ));

    for (ucI = 0; ucI < C_ucNbOfMaxModule; ucI++) {
        g_a_p_stMmgModuleBlocksInfo[ucI] = NULL;
    }

    g_stGeneralChannelInfo.ucMAxNbChannel = ucMaxNbChannel;
    g_stGeneralChannelInfo.ucNbchannelUsed = 1;

    Mmg_fn_vCreateCriticalSection();
}

void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb, unsigned int ulMaxNbDynamicMalloc)
{
	unsigned char ucI;
	tdstBlockInfoPriv *p_stMyBlockInfo;

		if (ucMaxBlocksNb > 0){
			g_a_p_stMmgModuleBlocksInfo[ucModuleId] = (tdstBlockInfoPriv *) CPA_MALLOC (sizeof (tdstBlockInfoPriv) * ucMaxBlocksNb);

			for (ucI=0, p_stMyBlockInfo = g_a_p_stMmgModuleBlocksInfo[ucModuleId];ucI<ucMaxBlocksNb; ucI++, p_stMyBlockInfo++){
				p_stMyBlockInfo->p_cBeginBlock = C_p_cBlockNotValidKey;
			}
			g_a_ucBlocksNbInModule[ucModuleId] = ucMaxBlocksNb;
		}
}

/* 0x00408270 */
void Mmg_fn_vDisableAllocationError(void)
{
    Mmg_g_bAllocationError = 0;
}

/* 0x00408280 */
void Mmg_fn_vEnableAllocationError(void)
{
    Mmg_g_bAllocationError = 1;
}

void Mmg_fn_cCheckAlignmentValidity(void)
{
}
