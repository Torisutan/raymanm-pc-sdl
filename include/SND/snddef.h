#ifndef _SNDDEF_H_
#define _SNDDEF_H_

#include <stdio.h>
#include <string.h>
#include <memory.h>
#include <stdint.h>

#define SUPERVISATER
#define NB_MICRO_MAX 2

#if !defined(SND_SCRIPT_VERSION) && !defined(SND_HYBRID_VERSION) && !defined(SND_BINARY_VERSION)
#define SND_HYBRID_VERSION
#endif

#ifdef SND_HYBRID_VERSION
#endif

#define M_SET_ALIGNMENT 4

#define SND_C_RES_FANTOME_PTR NULL
#define SND_C_RES_FANTOME_ID -1

typedef struct _SND_tdstInitStruct
{
        void *hProcessInstance;
        void *hMainWindow;
        void *hMutexDX;

} SND_tdstInitStruct;

typedef unsigned int tdxId;

/* what makes a sound: a super-object of the game, the number of a music, -1 for no object; the same for its channel */
typedef intptr_t SND_tdxObjectId;

typedef void (*SND_td_pfn_vSoundCallback)(int par);

#define UNINITIALIZED_VALUE 0x12345678

#define SndBool_field_decl(x) SndBool x

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef int SndBool;

#define SND_ENUM_ALIGNEMENT (int)0x13245678

#endif
