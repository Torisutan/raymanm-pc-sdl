/* AI/Specif/ConvEdit.h -- the numbers of the script commands in the files of an edition, turned into the engine's own. */
#ifndef AI_CONVEDIT_H
#define AI_CONVEDIT_H

#include "AI/EnumCond.h"
#include "AI/EnumFunc.h"
#include "AI/EnumProc.h"

tdeCondId fn_eGetConditionOfEdition(unsigned int _ulNumber);
tdeFuncId fn_eGetFunctionOfEdition(unsigned int _ulNumber);
tdeProcedureId fn_eGetProcedureOfEdition(unsigned int _ulNumber);

#endif
