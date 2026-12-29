#ifndef GAM_DEMOS_H
#define GAM_DEMOS_H

void DEMO_fn_vAskToLoadDemo(char *szDemoName);
void DEMO_fn_vDesInitGame(void);
void DEMO_fn_vPrepareForRead(int _iNbFramesToWait);
void DEMO_fn_vSetMapToLoadWhenDemoFinished(char *_szMapName);
void DEMO_fn_vSetTestInputDuringDemo(int _bTestInput);

#endif
