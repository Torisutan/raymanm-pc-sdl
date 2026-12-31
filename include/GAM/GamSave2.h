#ifndef __GAMSAVE2_H__
#define __GAMSAVE2_H__

#include "MTH/MTH3D.h"
#include "AI/VarType.h"

typedef union SAV2_tduData_
{
	unsigned char u8Data;
	unsigned short u16Data;
	unsigned int u32Data;
	float fFloat;
	struct MTH3D_tdstVector_ * p_stVector;
	char * p_szString;
	void * p_vArray;
} SAV2_tduData;

typedef enum SAV2_tdeDataType_
{
	SAV2_eU8 = 1,
	SAV2_eU16,
	SAV2_eU32,
	SAV2_eFloat,
	SAV2_eVector,
	SAV2_eString,
	SAV2_eNbType
} SAV2_tdeDataType;

typedef struct SAV2_tdstElement_
{
	struct SAV2_tdstElement_ * hNextBrotherDyn;
	struct SAV2_tdstElement_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn * hFatherDyn;
	char * p_szElementName;
	unsigned char ucDataInformation;
	unsigned char ucNumberOfData;
	union SAV2_tduData_ uData;
} SAV2_tdstElement;

typedef struct SAV2_MenuOptionHeader_
{
	float fCenteringX;
	float fCenteringY;
	char bWideScreen;
	char bVibration;
	char bInversionHor;
	char bInversionVert;
} SAV2_MenuOptionHeader;

typedef struct SAV2_tdstHeader_
{
	char szSaveName[12];
	unsigned int ulDate;
	unsigned int ulTime;
} SAV2_tdstHeader;

typedef struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn
{
	struct SAV2_tdstElement_ * hFirstElementDyn;
	struct SAV2_tdstElement_ * hLastElementDyn;
	int lNumberOfElementsDyn;
} LST2_tdstAnchorToSAV2_tdxHandleToElementDyn;

typedef struct SAV2_tdstList_
{
	struct SAV2_tdstHeader_ stListHeader;
	struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn SAV2_ListAnchor;
} SAV2_tdstList;

int SAV2_LastError(void);

void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
SAV2_tdeDataType SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType);
void SAV2_fn_vDeletePipelineElement(char* p_szElementName);
void SAV2_fn_vFirstInit(void);
void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, SAV2_tdeDataType* p_ucType, unsigned char* p_bStatic, unsigned char* p_bSave);
unsigned char SAV2_fn_bIsExist(char* p_szElementName);
void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave);
void SAV2_fn_vDeleteAField(char* p_szElementName);
void SAV2_fn_vDeleteAllPipeline(void);
void SAV2_fn_vDeleteAllList(void);
void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam);
void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam);
void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam);
void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam);
unsigned char SAV2_fn_ucGetNumberOfExistingSave(void);
unsigned char SAV2_fn_bSaveAllOnDisk(char* p_szSaveName);
unsigned char SAV2_fn_bReadHeader(char* p_szSaveName, SAV2_tdstHeader* p_stHeader);
unsigned char SAV2_fn_bReadAllFromDisk(char* p_szSaveName);
unsigned char SAV2_fn_bRemoveSaveFromDisk(char* p_szSaveName);
void SAV2_fn_vCloseSearchOfSaves(void);
unsigned char SAV2_fn_bActualizeExistingSave(void);
char*SAV2_fn_p_szGetSaveNameOfSaveNumber(unsigned char ucNumber);
void FON_fn_vFirstInit(void);
void GAM_fn_vInitLoadingLevelProperties(void);

#endif
