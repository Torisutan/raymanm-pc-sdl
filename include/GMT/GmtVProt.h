#ifndef GMT_GMTVPROT_H
#define GMT_GMTVPROT_H

GMT_tdxHandleToGameMaterial    GMT_fn_hCreateFor3DOS(void);

void                           GMT_fn_vDestroyFor3DOS(GMT_tdxHandleToGameMaterial _hOld);

void                           GMT_fn_vCopyFor3DOS(GMT_tdxHandleToGameMaterial _hDst,
                                                            GMT_tdxHandleToGameMaterial _hSrc);

#endif
