#ifndef GAM_MULTIVP_H
#define GAM_MULTIVP_H

void GAM_MultiVP_fn_vInitMultiPlayerMode(void);

struct HIE_tdstSuperObject_;
unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void);
unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void);
void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, struct HIE_tdstSuperObject_* hCameraTargetSO);
unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(struct HIE_tdstSuperObject_* hCameraTargetSO);
void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio);
void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2);
void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void);
void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos);

#endif
