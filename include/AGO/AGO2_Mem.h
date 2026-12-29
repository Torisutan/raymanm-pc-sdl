#ifndef __AGO2_MEM_H__
#define __AGO2_MEM_H__

#include "MTH/MTH3D.h"

typedef struct AGO2_MEM_HandleDescriptors_
{
	unsigned long Handle;
	unsigned long Size;
	long Pointer;
	unsigned long Shrinked;
} AGO2_MEM_HandleDescriptors;

void AGO2_MEM_FreeFromHandle(unsigned int Handle);

void AGO2_MEM_Shrink(void);
char*AGO2_MEM_GetPointerFromHandle(unsigned int Handle);
void AGO2_MEM_Init(void);

#endif
