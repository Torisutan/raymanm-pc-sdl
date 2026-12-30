#ifndef IPO_IPO_RLI_H
#define IPO_IPO_RLI_H

struct IPO_tdstInstanciatedPhysicalObject_;
void IPO_fn_vComputeRadiosity(struct IPO_tdstInstanciatedPhysicalObject_ *_hIPO);
void IPO_fn_vLevelReInitRLI(void);

struct IPO_tdstInstanciatedPhysicalObject_;
unsigned char IPO_fn_ucCreateRadiosityFromRLI(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, unsigned char _ucIndex);
unsigned char IPO_fn_ucGetRLITableIndex(char* _szRLITableName);
char IPO_fn_bRLITransitionInProgress(void);
void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking);
void IPO_fn_vSetAddRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, float _fFinalRatio);
void IPO_fn_vFrameInitForRLITables(void);
void IPO_fn_vSetChangeOfRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, char _cIncrementOrJump);
void IPO_fn_vFrameEndForRLITables(void);

#endif
