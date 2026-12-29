#ifndef RAYMAN2_GAM_CAPS_H
#define RAYMAN2_GAM_CAPS_H

struct tdstEngineObject_;

void          fn_vSetCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
unsigned long fn_ulGetCapabilities(struct tdstEngineObject_ *p_stObject);
void          fn_vAddCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
void          fn_vSubCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
void          fn_vChangeCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities, long lValue);

#endif
