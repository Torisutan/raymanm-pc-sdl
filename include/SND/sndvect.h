#ifndef SND_SNDVECT_H
#define SND_SNDVECT_H

SndReal SND_fn_rNormeVectorSnd(SndVector *v);
SndReal SND_fn_rPseudoNormeVectorSnd(SndVector *v);
SndReal SND_fn_rScalaireVectorSnd(SndVector *v1,SndVector *v2);
SndReal SND_fn_rPseudoScalaireNormeVectorSnd(SndVector *v1,SndVector *v2);
void SND_fn_vProduitVectorSnd(SndVector *v1,SndVector *v2,SndVector *v);

#endif
