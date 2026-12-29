#ifndef __ACP_BASE_H
#define __ACP_BASE_H

typedef signed short ACP_tdxIndex;


#define	INLINE		static __inline


typedef unsigned char ACP_tdxBool;
#define TRUE    1
#define FALSE   0

#define ACP_tdxAddress unsigned long

#include "HDL/HDL.h"

#ifndef __cplusplus
#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif
#endif

#endif
