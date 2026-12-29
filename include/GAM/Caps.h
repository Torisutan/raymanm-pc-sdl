#ifndef RAYMAN2_GAM_CAPS_H
#define RAYMAN2_GAM_CAPS_H

struct tdstEngineObject_;

void          __cdecl fn_vSetCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
unsigned long __cdecl fn_ulGetCapabilities(struct tdstEngineObject_ *p_stObject);
void          __cdecl fn_vAddCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
void          __cdecl fn_vSubCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
void          __cdecl fn_vChangeCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities, long lValue);

#endif
